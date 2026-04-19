# 1. 约束 24MHz 外部晶振输入引脚
create_clock -name clk_24m -period 41.666 [get_ports clk]

# 2. 约束 USB 芯片传来的 24MHz 接口时钟
create_clock -name usb_ifclk -period 41.666 [get_ports usb_ifclk]

# 修改：对于调试观察引脚，我们不再进行严苛的时序检查
# 因为这些信号只是送去 ModelSim 或示波器，不是接高速设备，不影响测量逻辑
set_false_path -to [get_ports {debug_* led}]


# 3. 核心：让 Quartus 自动推导 PLL 产生的 120MHz 时钟
# 只有加了这一行，你的乘法器、加法器路径才会被正式纳入时序检查
derive_pll_clocks
derive_clock_uncertainty

# 4. 解决“未约束输入端口” (7个)
# 对于 Ref/Meas 这种异步信号，我们告诉 Quartus 它们是异步的，不检查第一级，
# 但一定要检查它们之后的计算路径
set_false_path -from [get_ports {ref_signal meas_signal rst_n}]

# 5. 解决“未约束输出端口” (126个)
# 约束所有的调试引脚，让 Quartus 知道它们必须在 120M 下变稳
set_output_delay -clock [get_clocks {clk_24m}] -max 5 [get_ports {debug_* led}]
set_output_delay -clock [get_clocks {usb_ifclk}] -max 5 [get_ports {usb_dq[*] usb_wr usb_rd usb_pa*}]

# 6. 异步时钟组（重要！）
# 告诉 Quartus 测量逻辑(120M)和USB逻辑(24M)是异步的，通过FIFO隔离，不要互相检查
set_clock_groups -asynchronous \
    -group [get_clocks {clk_24m *alt_pll_inst*|clk[0]}] \
    -group [get_clocks {usb_ifclk}]
