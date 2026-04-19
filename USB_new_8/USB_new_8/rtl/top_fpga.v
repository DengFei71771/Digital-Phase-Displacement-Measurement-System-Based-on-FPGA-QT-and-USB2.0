`timescale 1ns / 1ps

module top_fpga(
    input  wire clk, rst_n, ref_signal, meas_signal,
    output wire usb_pclk, usb_wr, usb_rd, 
    output wire [7:0] usb_dq,
    output wire usb_pa7, usb_pa6, usb_pa5, usb_pa4, usb_pa2, usb_pa1, usb_pa0,
    input  wire usb_pd7, usb_pd6, usb_pd5, usb_pd4, usb_pd3, usb_pd2, usb_pd1, usb_pd0, 	
    input  wire usb_flaga, usb_flagb, usb_flagc,
    output wire led
);
    
    assign led = 1;
    wire locked, clk_count, rstn;
    wire clk_120m, clk_120m_90, clk_120m_180, clk_120m_270;
    assign rstn = rst_n & locked;
    
    wire [15:0] w_N_p, w_N_m, w_Np_p, w_Nm_p;
    wire signed [22:0] w_cycle_count;
    wire w_counter_valid, w_calc_valid;
    
    wire signed [31:0] w_calc_result;
    wire signed [31:0] w_delayed_cycle; // 用于接收 38 拍延迟对齐后的整圈数
    
    wire [7:0] fifo_data_out;

    // PLL 实例化 (4个等效相位时钟)
    alt_pll alt_pll_inst(
        .inclk0(clk), 
        .c0(clk_120m), 
        .c1(clk_120m_90), 
        .c2(clk_120m_180), 
        .c3(clk_120m_270), 
        .locked(locked)
    );

    // 信号同步打拍
    reg [2:0] r_s, m_s;
    always @(posedge clk_120m or negedge rstn) begin
        if (!rstn) {r_s, m_s} <= 6'b0;
        else begin
            r_s <= {ref_signal, r_s[2:1]};
            m_s <= {meas_signal, m_s[2:1]};
        end
    end
    

    // 计数器模块 (4 相位等效 480MHz 采样)
    edge_interval_counter_4way u_counter (
        .clk_120m(clk_120m), 
        .clk_120m_90(clk_120m_90), 
        .clk_120m_180(clk_120m_180), 
        .clk_120m_270(clk_120m_270), 
        .rst_n(rstn), 
        .ref_signal(r_s[0]), 
        .meas_signal(m_s[0]),
        .sample_gate(1'b1),
        .N_plus(w_N_p), 
        .N_minus(w_N_m), 
        .Np_prime(w_Np_p), 
        .Nm_prime(w_Nm_p),
        .Cycle_count(w_cycle_count), 
        .valid(w_counter_valid)
    );

    // 计算模块 (蒋宏公式放大1000倍)
    edge_counter_calculator u_calculator (
        .clk(clk_120m), 
        .rst_n(rstn), 
        .valid_in(w_counter_valid),
        .N_plus(w_N_p), 
        .N_minus(w_N_m), 
        .Np_prime(w_Np_p), 
        .Nm_prime(w_Nm_p),
        .Cycle_count(w_cycle_count), 
        .calculation_result(w_calc_result),
        .delayed_cycle_out(w_delayed_cycle), 
        .valid_out(w_calc_valid)
    );

	 //100us时间平均
    wire signed [31:0] w_avg_phase;
    wire signed [31:0] w_avg_cycle;
    wire w_avg_valid;

    averager_10k u_averager (
        .clk(clk_120m),
        .rst_n(rstn),
        .valid_in(w_calc_valid),
        .phase_in(w_calc_result),
        .cycle_in(w_delayed_cycle),
        .avg_phase_out(w_avg_phase),
        .cycle_out(w_avg_cycle),
        .valid_out(w_avg_valid)
    );
	 

    // 帧同步与 FIFO 写入 （8位ID + 24位数据)
    reg [31:0] fifo_wr_data;
    reg        fifo_wr_en;
    
    reg [31:0] buffer_angle;
    reg        tx_state; // 仅需要 0 和 1 两个状态

    always @(posedge clk_120m or negedge rstn) begin
        if (!rstn) begin 
            fifo_wr_en <= 0; 
            tx_state <= 1'b0;
            buffer_angle <= 0;
            fifo_wr_data <= 0;
        end else begin
            fifo_wr_en <= 1'b0; // 默认不写 FIFO
            
            case (tx_state)
                1'b0: begin
                    if (w_avg_valid) begin
                        // 锁存放大了 1000 倍的瞬时角度结果，高8位打上 8'h5A 标识码
                        buffer_angle <= {8'h5A, w_avg_phase[23:0]};
                        
                        // 立即发送圈数：高8位打上 8'hA5，低24位截取圈数
                        fifo_wr_data <= {8'hA5, w_avg_cycle[23:0]}; 
                        fifo_wr_en <= 1'b1;
                        tx_state <= 1'b1;   // 下一拍发送角度
                    end
                end
                
                1'b1: begin 
                    // 发送缓存的角度数据，然后回到空闲状态等待下一次 valid
                    fifo_wr_data <= buffer_angle;
                    fifo_wr_en <= 1'b1;
                    tx_state <= 1'b0;
                end
            endcase
        end
    end

    wire fifo_empty, fifo_rd_en;
    
    // 异步 FIFO 实例化
    fifo_generator_0 u_fifo_generator_0 (
        .aclr(!rstn),
        .data(fifo_wr_data), 
        .wrclk(clk_120m), 
        .wrreq(fifo_wr_en),
        .rdclk(clk), 
        .rdreq(fifo_rd_en), 
        .q(fifo_data_out), 
        .rdempty(fifo_empty)
    );
    
    // USB 控制器实例化
    usb_ctrl usb_ctrl_inst (
        .rst_n     (rstn), 
        .ext_pclk  (clk), 
        .fifo_data (fifo_data_out),
        .fifo_empty(fifo_empty), 
        .fifo_rd_en(fifo_rd_en), 
        .usb_dq    (usb_dq),
        .usb_pclk  (usb_pclk),
        .usb_cs    (usb_pa7), 
        .usb_wr    (usb_wr), 
        .usb_rd    (usb_rd), 
        .usb_oe    (usb_pa2),
        .usb_a0    (usb_pa4), 
        .usb_a1    (usb_pa5), 
        .usb_pkt   (usb_pa6), 
        .usb_pa0   (usb_pa0),
        .usb_pd2   (usb_pd2), 
        .usb_flaga (usb_flaga), 
        .usb_flagb (usb_flagb), 
        .usb_flagc (usb_flagc)
    );

endmodule