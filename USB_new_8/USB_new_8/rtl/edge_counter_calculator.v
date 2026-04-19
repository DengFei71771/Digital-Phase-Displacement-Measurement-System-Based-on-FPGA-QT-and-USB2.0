`timescale 1ns / 1ps

module edge_counter_calculator(
    input  wire clk,               // 120MHz 主时钟
    input  wire rst_n,             // 复位信号
    input  wire valid_in,          // 数据有效标志输入
    input  wire [15:0] N_plus,     // N+ 计数值
    input  wire [15:0] N_minus,    // N- 计数值
    input  wire [15:0] Np_prime,   // N'+ 计数值
    input  wire [15:0] Nm_prime,   // N'- 计数值
    input  wire [22:0] Cycle_count,// 当前时刻的粗计数（整圈数）
    
    output reg  signed [31:0] calculation_result, // 输出放大了 1000 倍的小数角度 (0 ~ 359,999)
    output reg  signed [31:0] delayed_cycle_out,  // 输出经过流水线延迟对齐后的整圈数
    output reg  valid_out                         // 计算完成有效标志
);

    // SCALE = 10，代表除法器输出自带 1024 倍放大
    localparam integer SCALE = 10;         

    // --- 1. 预处理算术与除法器输入准备 ---
    wire signed [31:0] diff1 = $signed({1'b0, N_plus}) - $signed({1'b0, N_minus});
    wire signed [31:0] diff2 = $signed({1'b0, Np_prime}) - $signed({1'b0, Nm_prime});
    wire [15:0] sum1 = N_plus + N_minus;
    wire [15:0] sum2 = Np_prime + Nm_prime;

    wire pos_ok = (sum1 >= 2); 
    wire neg_ok = (sum2 >= 2);

    wire signed [31:0] ip_numer_1 = diff1 <<< SCALE;
    wire signed [17:0] ip_denom_1 = pos_ok ? $signed({1'b0, sum1}) : 18'sd1;
    wire signed [31:0] ip_numer_2 = diff2 <<< SCALE;
    wire signed [17:0] ip_denom_2 = neg_ok ? $signed({1'b0, sum2}) : 18'sd1;

    // --- 2. 同步流水线 (对齐 41 拍总延迟) ---
    reg [22:0] cycle_pipe [0:41]; 
    reg [41:0] pos_ok_pipe, neg_ok_pipe, valid_in_pipe;
    
    integer j;
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            pos_ok_pipe <= 0; neg_ok_pipe <= 0; valid_in_pipe <= 0;
            for(j=0; j<42; j=j+1) cycle_pipe[j] <= 23'd0;
        end else begin
            pos_ok_pipe   <= {pos_ok_pipe[40:0], pos_ok};
            neg_ok_pipe   <= {neg_ok_pipe[40:0], neg_ok};
            valid_in_pipe <= {valid_in_pipe[40:0], valid_in};
            cycle_pipe[0] <= Cycle_count;
            for(j=1; j<42; j=j+1) cycle_pipe[j] <= cycle_pipe[j-1];
        end
    end

    // --- 3. 计算寄存器 ---
    reg [7:0] p_valid, p_pos_ok, p_neg_ok;
    reg signed [31:0] p0_f1, p0_f2;
    reg signed [31:0] p1_diff, p1_sum;
    reg signed [31:0] p2_sum_corrected;
    
    // 用于拆解 125倍 乘法和四舍五入的流水线寄存器
    reg signed [47:0] p5_step1, p5_step2;        
    reg signed [47:0] p5_comp_scaled;
    reg signed [47:0] p5_rounded;
    reg signed [31:0] p6_res;
    
    // --- 4. IP 实例化 ---
    wire signed [31:0] q1, q2;
    wire signed [39:0] ip_mult_res;
    
    div_gen_0 div_u1 (.clock(clk), .numer(ip_numer_1), .denom(ip_denom_1), .quotient(q1));
    div_gen_0 div_u2 (.clock(clk), .numer(ip_numer_2), .denom(ip_denom_2), .quotient(q2));
    mult_32 mult_inst (.clock(clk), .dataa(p2_sum_corrected), .result(ip_mult_res));

    // --- 5. 核心计算流水线 ---
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            p_valid <= 0; p_pos_ok <= 0; p_neg_ok <= 0;
            p0_f1 <= 0; p0_f2 <= 0; p1_diff <= 0; p1_sum <= 0;
            p2_sum_corrected <= 0; p6_res <= 0;
            p5_step1 <= 0; p5_step2 <= 0; p5_comp_scaled <= 0; p5_rounded <= 0;
            calculation_result <= 0; delayed_cycle_out <= 0; valid_out <= 0;
        end else begin
            // Step 0: 锁存除法器输出 (第 32 拍)
            p_valid[0]  <= valid_in_pipe[31];
            p_pos_ok[0] <= pos_ok_pipe[31];
            p_neg_ok[0] <= neg_ok_pipe[31];
            if (valid_in_pipe[31]) begin p0_f1 <= q1; p0_f2 <= q2; end

            // Step 1: 互补切换逻辑
            if (p_valid[0]) begin
                p1_diff <= p0_f1 - p0_f2;
                if (p_pos_ok[0] && p_neg_ok[0]) p1_sum <= p0_f1 + p0_f2;
                else if (p_neg_ok[0])           p1_sum <= p0_f2 <<< 1;
                else if (p_pos_ok[0])           p1_sum <= p0_f1 <<< 1;
                else                            p1_sum <= 32'sd0;
            end

            // Step 2: 180度修正
            if (valid_in_pipe[33]) begin
                if (p_pos_ok[0] && p_neg_ok[0]) begin 
                    if (p1_diff > 1024)       p2_sum_corrected <= p1_sum + 2048;
                    else if (p1_diff < -1024) p2_sum_corrected <= p1_sum - 2048;
                    else                       p2_sum_corrected <= p1_sum;
                end else                       p2_sum_corrected <= p1_sum; 
            end
            
            // Step 5: 标度变换 (分解 125倍 乘法) - 第 36 拍
            // 利用 125 * X = 128*X - 2*X - X。通过纯移位（连线，0延迟）建立两个操作数
            if (valid_in_pipe[36]) begin
                p5_step1 <= ($signed(ip_mult_res) <<< 7) - ($signed(ip_mult_res) <<< 1); // 128x - 2x
                p5_step2 <= $signed(ip_mult_res);                                        // 1x
            end

            // 第 37 拍：完成无压力的高速减法
            if (valid_in_pipe[37]) begin
                p5_comp_scaled <= p5_step1 - p5_step2; // 得到 125 倍放大结果
            end

            // Step 6: 四舍五入与角度映射 - 第 38 拍
            // 原先这里有一个三输入加法树，现在剥离出四舍五入部分，单开一拍
            if (valid_in_pipe[38]) begin
                p5_rounded <= p5_comp_scaled + (p5_comp_scaled[47] ? -7'sd64 : 7'sd64);
            end

            // 第 39 拍：完成除以 128 (右移 7 位) 加上 180000 基准
            if (valid_in_pipe[39]) begin
                p6_res <= 32'sd180000 + (p5_rounded >>> 7);
            end

            // ======= Step 7: 最终数据输出与拼接 - 第 40 拍
            // 数据延后到了第 40 拍输出
            if (valid_in_pipe[40]) begin
                valid_out <= 1'b1;
                
                // 边界保护处理
                if (p6_res >= 32'sd360000)      calculation_result <= p6_res - 32'sd360000;
                else if (p6_res < 0)            calculation_result <= p6_res + 32'sd360000;
                else                            calculation_result <= p6_res;
                
                // 抽取第 40 拍对应的历史准确圈数
                delayed_cycle_out <= {{9{cycle_pipe[40][22]}}, cycle_pipe[40]};
                    
            end else begin
                valid_out <= 1'b0;
            end
        end
    end
endmodule