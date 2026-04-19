`timescale 1ns / 1ps

module averager_10k (
    input  wire clk,                // 120MHz 时钟
    input  wire rst_n,              // 复位信号
    input  wire valid_in,           // 前端计算完成的脉冲
    input  wire signed [31:0] phase_in, // 瞬时小数相位 (0 ~ 359,999)
    input  wire signed [31:0] cycle_in, // 瞬时整圈数

    output reg  signed [31:0] avg_phase_out, // 10kHz 平均后重组的小数相位
    output reg  signed [31:0] cycle_out,     // 10kHz 对应的最新圈数补偿
    output reg  valid_out                    // 10kHz 输出有效脉冲
);

    // ==========================================
    // 1. 10kHz (100us) 严格定时器
    // ==========================================
    reg [13:0] timer_10k;
    reg timer_tick;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            timer_10k <= 0;
            timer_tick <= 0;
        end else begin
            // 120,000,000 / 10,000 = 12,000
            if (timer_10k == 14'd11999) begin
                timer_10k <= 0;
                timer_tick <= 1'b1;
            end else begin
                timer_10k <= timer_10k + 1'b1;
                timer_tick <= 1'b0;
            end
        end
    end

    // ==========================================
    // 2. "永远为正" 的绝对相位累加逻辑
    // ==========================================
    reg signed [31:0] cycle_offset_base; 
    reg [47:0] sum_unwrapped;  // 严格无符号的正数累加器
    reg [15:0] count;          // 有效点计数器
    
    // 传递给除法器的影子寄存器 (防止除法运算时漏掉新进来的数据)
    reg [47:0] sum_shadow;
    reg [15:0] count_shadow;
    reg signed [31:0] cycle_offset_shadow;
    reg start_div;

    // 核心算法：圈数差值截取低16位当无符号数。
    // 由于我们基准减了 2000，目标速度又不可能在 100us 内倒退超过 2000 圈，所以差值绝对是正数！
    wire [15:0] diff_cycle_16 = (cycle_in - cycle_offset_base);
    // 乘法器综合优化：16bit * 19bit，只消耗极少数乘法器资源
    wire [35:0] phase_unwrapped = diff_cycle_16 * 19'd360000 + phase_in[31:0];

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            cycle_offset_base <= 0;
            sum_unwrapped <= 0;
            count <= 0;
            sum_shadow <= 0;
            count_shadow <= 0;
            cycle_offset_shadow <= 0;
            start_div <= 0;
        end else begin
            start_div <= 0; // 默认拉低

            if (timer_tick) begin
                if (count > 0 || valid_in) begin
                    // 边界保护：精确处理正好在 timer_tick 这一拍收到的数据
                    if (valid_in && count == 0) begin
                        sum_shadow <= 48'd720000000 + phase_in[31:0];
                        count_shadow <= 1;
                        cycle_offset_shadow <= cycle_in - 32'sd2000;
                    end else if (valid_in && count > 0) begin
                        sum_shadow <= sum_unwrapped + phase_unwrapped;
                        count_shadow <= count + 1'b1;
                        cycle_offset_shadow <= cycle_offset_base;
                    end else begin
                        sum_shadow <= sum_unwrapped;
                        count_shadow <= count;
                        cycle_offset_shadow <= cycle_offset_base;
                    end
                    start_div <= 1'b1; // 触发串行除法器
                end
                
                // 累加器清零，开始新的窗口
                count <= 0;
                sum_unwrapped <= 0;

            end else if (valid_in) begin
                if (count == 0) begin
                    // 窗口首个数据：基准圈数后退2000圈，强制后续所有相差为正！
                    cycle_offset_base <= cycle_in - 32'sd2000;
                    // 补偿的基数是 2000 * 360000 = 720000000
                    sum_unwrapped <= 48'd720000000 + phase_in[31:0];
                end else begin
                    sum_unwrapped <= sum_unwrapped + phase_unwrapped;
                end
                count <= count + 1'b1;
            end
        end
    end

    // ==========================================
    // 3. 极简纯硬件无符号双级串行除法器状态机
    // 完全抛弃 Quartus IP 核，节省约 2800 LEs 资源！
    // ==========================================
    reg [2:0] div_state;
    localparam S_IDLE = 0, S_DIV1 = 1, S_DIV2 = 2, S_DONE = 3;

    // 第一级：求平均相位的除法寄存器
    reg [47:0] A1;
    reg [15:0] B1;
    reg [47:0] Q1;
    reg [16:0] R1; // 必须比 B1 宽 1 位
    reg [5:0]  i;

    // 第二级：提取圈数与剩余相位的除法寄存器
    reg [31:0] A2;
    reg [31:0] B2;
    reg [31:0] Q2;
    reg [32:0] R2; // 必须比 B2 宽 1 位
    reg [5:0]  j;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            div_state <= S_IDLE;
            valid_out <= 0;
            avg_phase_out <= 0;
            cycle_out <= 0;
            A1<=0; B1<=0; Q1<=0; R1<=0; i<=0;
            A2<=0; B2<=0; Q2<=0; R2<=0; j<=0;
        end else begin
            valid_out <= 0; 

            case (div_state)
                S_IDLE: begin
                    if (start_div) begin
                        A1 <= sum_shadow;
                        B1 <= count_shadow;
                        Q1 <= 0; R1 <= 0; i <= 48;
                        div_state <= S_DIV1;
                    end
                end

                // 第一步：计算 48bit / 16bit 求得无符号的绝对平均相位
                S_DIV1: begin
                    if (i > 0) begin
                        // 移位减法
                        if ({R1[15:0], A1[i-1]} >= {1'b0, B1}) begin
                            R1 <= {R1[15:0], A1[i-1]} - {1'b0, B1};
                            Q1[i-1] <= 1'b1;
                        end else begin
                            R1 <= {R1[15:0], A1[i-1]};
                            Q1[i-1] <= 1'b0;
                        end
                        i <= i - 1'b1;
                    end else begin
                        // 准备第二步的参数：分离圈数与相位
                        A2 <= Q1[31:0];      // 绝对平均相位的极值绝对落于32位内
                        B2 <= 32'd360000;    // 除以 360000
                        Q2 <= 0; R2 <= 0; j <= 32;
                        div_state <= S_DIV2;
                    end
                end

                // 第二步：计算 32bit / 32bit 恢复成圈数和 0~359999 相位
                S_DIV2: begin
                    if (j > 0) begin
                        if ({R2[31:0], A2[j-1]} >= {1'b0, B2}) begin
                            R2 <= {R2[31:0], A2[j-1]} - {1'b0, B2};
                            Q2[j-1] <= 1'b1;
                        end else begin
                            R2 <= {R2[31:0], A2[j-1]};
                            Q2[j-1] <= 1'b0;
                        end
                        j <= j - 1'b1;
                    end else begin
                        div_state <= S_DONE;
                    end
                end

                // 第三步：数据装载输出
                S_DONE: begin
                    // 将虚拟的负偏移补偿回去：基准偏移量 + 除出来的平均整圈跨度
                    cycle_out <= cycle_offset_shadow + Q2;
                    // R2 绝对是正数且落在 0~359999
                    avg_phase_out <= R2[31:0];
                    valid_out <= 1'b1;
                    div_state <= S_IDLE;
                end
            endcase
        end
    end

endmodule