`timescale 1ns / 1ps

module phase_accumulator(
    input  wire clk,                    
    input  wire rst_n,                  
    input  wire signed [15:0] calc_result,  
    input  wire calc_valid,             
    
    output reg signed [31:0] accumulated_result, 
    output reg phase_valid              
);

    // 内部寄存器
    reg signed [15:0] A_prev;           
    reg first_sample;                   
    
    // 流水线寄存器
    reg signed [15:0] inc_val; // 存储解卷绕后的增量值
    reg v1;                    // 第一拍有效标志

    // --- 【修正：将计算变量移出 always 块】 ---
    // 计算当前值与上一点的差值
    wire signed [16:0] diff = calc_result - A_prev;

    // 累加与流水线逻辑
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            A_prev <= 0;
            inc_val <= 0;
            v1 <= 0;
            accumulated_result <= 0;
            first_sample <= 1'b1;
            phase_valid <= 1'b0;
        end else begin
            // 默认输出
            v1 <= 1'b0;
            phase_valid <= 1'b0;

            // --- 阶段 1：计算增量与解卷绕 (Pipeline Stage 1) ---
            if (calc_valid) begin
                if (first_sample) begin
                    A_prev <= calc_result;
                    first_sample <= 1'b0;
                end else begin
                    // 使用外部定义的 diff 进行判断并存入寄存器
                    if (diff > 180)       inc_val <= diff[15:0] - 16'd360;
                    else if (diff < -180) inc_val <= diff[15:0] + 16'd360;
                    else                  inc_val <= diff[15:0];
                    
                    A_prev <= calc_result;
                    v1 <= 1'b1; 
                end
            end

            // --- 阶段 2：执行 32 位累加 (Pipeline Stage 2) ---
            if (v1) begin
                accumulated_result <= accumulated_result + inc_val;
                phase_valid <= 1'b1; 
            end
        end
    end

endmodule
