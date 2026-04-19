transcript on
if {[file exists rtl_work]} {
	vdel -lib rtl_work -all
}
vlib rtl_work
vmap work rtl_work

vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl/edge_interval_counter_4way.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl/edge_counter_calculator.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl/alt_pll.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl/top_fpga.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/rtl/usb_ctrl.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8 {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/fifo_generator_0.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8 {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/div_gen_0.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8 {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/mult_32.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8 {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/averager_10k.v}
vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/db {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/db/alt_pll_altpll.v}

vlog -vlog01compat -work work +incdir+C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8 {C:/Users/Administrator/Desktop/bishe/verilog1/USB_new_8/USB_new_8/tb_top_fpga.v}

vsim -t 1ps -L altera_ver -L lpm_ver -L sgate_ver -L altera_mf_ver -L altera_lnsim_ver -L cycloneive_ver -L rtl_work -L work -voptargs="+acc"  tb_top_fpga

add wave *
view structure
view signals
run -all
