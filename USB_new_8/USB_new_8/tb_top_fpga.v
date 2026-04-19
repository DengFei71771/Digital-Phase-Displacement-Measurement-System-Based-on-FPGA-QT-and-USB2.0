`timescale 1ns / 1ps

module tb_top_fpga();

    // 输入信号寄存器
    reg clk;
    reg rst_n;
    reg ref_signal;
    reg meas_signal;
    reg [7:0] usb_pd;
    reg usb_flaga, usb_flagb, usb_flagc;

    // 输出信号连线
    wire usb_pclk, usb_wr, usb_rd;
    wire [7:0] usb_dq;
    wire usb_pa7, usb_pa6, usb_pa5, usb_pa4, usb_pa2, usb_pa1, usb_pa0;
    wire led;

    // ======================================================
    // 🎯 仿真探针：直接跨模块抓取底层状态机信号 (无需修改底层代码)
    // ======================================================
    
    
    // 观察最终计算结果
    wire [15:0] probe_N_plus   = uut.u_counter.N_plus;
    wire [15:0] probe_N_minus  = uut.u_counter.N_minus;
    wire [15:0] probe_Np_prime = uut.u_counter.Np_prime;
    wire [15:0] probe_Nm_prime = uut.u_counter.Nm_prime;
    wire signed [31:0] probe_calc_res = uut.u_calculator.calculation_result;

    // 实例化被测顶层模块
    top_fpga uut (
        .clk(clk), 
        .rst_n(rst_n), 
        .ref_signal(ref_signal), 
        .meas_signal(meas_signal),
        .usb_pclk(usb_pclk), 
        .usb_wr(usb_wr), 
        .usb_rd(usb_rd), 
        .usb_dq(usb_dq),
        .usb_pa7(usb_pa7), .usb_pa6(usb_pa6), .usb_pa5(usb_pa5), 
        .usb_pa4(usb_pa4), .usb_pa2(usb_pa2), .usb_pa1(usb_pa1), .usb_pa0(usb_pa0),
        .usb_pd7(usb_pd[7]), .usb_pd6(usb_pd[6]), .usb_pd5(usb_pd[5]), .usb_pd4(usb_pd[4]), 
        .usb_pd3(usb_pd[3]), .usb_pd2(usb_pd[2]), .usb_pd1(usb_pd[1]), .usb_pd0(usb_pd[0]),
        .usb_flaga(usb_flaga), .usb_flagb(usb_flagb), .usb_flagc(usb_flagc),
        .led(led)
    );

    // ======================================================
    // 120MHz 主时钟生成 (周期 = 1 / 120MHz ≈ 8.333ns)
    // ======================================================
    initial begin
        clk = 0;
        forever #4.166 clk = ~clk;
    end

    // ======================================================
    // 测试流程与激励信号生成
    // ======================================================
    initial begin
        // 1. 初始化信号
        rst_n = 0;
        ref_signal = 0;
        meas_signal = 0;
        usb_flaga = 1; usb_flagb = 1; usb_flagc = 1; // 假装 USB FIFO 允许写入
        usb_pd = 8'h00;

        // 2. 复位 100ns 后释放
        #100;
        rst_n = 1;

        // 3. 🎯 开启 1MHz 信号，并精准设置 45 度相位差
        fork
            // 线程A：生成参考信号 1MHz (周期 1000ns，高低电平各翻转 500ns)
            forever #500 ref_signal = ~ref_signal;

            // 线程B：生成测量信号 1MHz，并强制延迟 45 度
            begin
                // 1MHz周期为1000ns。
                // 360度 = 1000ns  =>  45度 = 1000 * (45/360) = 125ns
                #125; 
                // 延迟过后，以同样的 1MHz 频率开始翻转
                forever #500 meas_signal = ~meas_signal;
            end
        join
    end

endmodule