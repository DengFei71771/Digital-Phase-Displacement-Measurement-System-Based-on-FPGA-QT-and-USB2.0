`timescale 1ns / 1ps

module usb_ctrl(
    input  wire rst_n,
    input  wire ext_pclk,
    input  wire [7:0] fifo_data,    
    input  wire       fifo_empty,   
    output wire       fifo_rd_en,   // 改为 wire
    output wire [7:0] usb_dq,       // 改为 wire
    output wire       usb_pclk, 
    output wire       usb_cs, 
    output wire       usb_wr,       
    output wire       usb_rd,       
    output wire       usb_oe,       
    output wire       usb_a0,       
    output wire       usb_a1, 
    output wire       usb_pkt,	
    output wire       usb_pa0,
    input  wire       usb_pd2,
    input  wire       usb_flaga,
    input  wire       usb_flagb, 
    input  wire       usb_flagc
);

    // --- 核心逻辑：只要 FIFO 不空且 USB 允许写，就开启读写使能 ---
    wire can_xfer = (!fifo_empty && usb_flagb);

    assign fifo_rd_en = can_xfer;
    assign usb_wr     = !can_xfer; // wr 低有效
    assign usb_dq     = fifo_data;

    // --- 时钟与固定配置 ---
    assign usb_pclk = ~ext_pclk; 
    assign usb_cs   = 1'b0;
    assign usb_rd   = 1'b1;
    assign usb_oe   = 1'b1;
    assign usb_a0   = 1'b0;
    assign usb_a1   = 1'b0;
    assign usb_pkt  = 1'b1;
    assign usb_pa0  = 1'b1;

endmodule
