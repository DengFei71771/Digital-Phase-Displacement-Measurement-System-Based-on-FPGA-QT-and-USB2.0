`timescale 1ns / 1ps

module signal_debounce #(
    parameter DEBOUNCE_TIME = 2400  // 防抖时间（时钟周期数）
)(
    input  wire clk,
    input  wire rst_n,
    input  wire signal_in,
    output reg  signal_out
);

    reg [15:0] counter;
    reg signal_sync;
    reg signal_prev;

    // 输入信号同步
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            signal_sync <= 1'b0;
        end else begin
            signal_sync <= signal_in;
        end
    end

    // 防抖逻辑
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            counter <= 0;
            signal_out <= 1'b0;
            signal_prev <= 1'b0;
        end else begin
            signal_prev <= signal_sync;
            
            // 检测信号变化
            if (signal_sync != signal_prev) begin
                counter <= 0;
            end else if (counter < DEBOUNCE_TIME) begin
                counter <= counter + 1'b1;
            end else begin
                // 稳定时间达到防抖要求
                signal_out <= signal_sync;
            end
        end
    end

endmodule

