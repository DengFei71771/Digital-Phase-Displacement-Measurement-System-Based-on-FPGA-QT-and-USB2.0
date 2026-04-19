onerror {resume}
quietly WaveActivateNextPane {} 0
add wave -noupdate /tb_top_fpga/clk
add wave -noupdate /tb_top_fpga/rst_n
add wave -noupdate /tb_top_fpga/ref_signal
add wave -noupdate /tb_top_fpga/meas_signal
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/N_plus
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/N_minus
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/Np_prime
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/Nm_prime
add wave -noupdate /tb_top_fpga/uut/u_counter/r_pos
add wave -noupdate /tb_top_fpga/uut/u_counter/r_neg
add wave -noupdate /tb_top_fpga/uut/u_counter/m_pos
add wave -noupdate /tb_top_fpga/uut/u_counter/m_neg
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/sample_cnt
add wave -noupdate /tb_top_fpga/uut/u_counter/sample_gate
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/state
add wave -noupdate /tb_top_fpga/uut/u_counter/global_net_cycle
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/cnt_p
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/cnt_m
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/cnt_pp
add wave -noupdate -radix unsigned /tb_top_fpga/uut/u_counter/cnt_mm
add wave -noupdate /tb_top_fpga/uut/u_counter/valid
add wave -noupdate /tb_top_fpga/uut/u_calculator/theta_final
add wave -noupdate /tb_top_fpga/uut/u_calculator/valid_out
TreeUpdate [SetDefaultTree]
WaveRestoreCursors {{Cursor 1} {654156 ps} 0}
quietly wave cursor active 1
configure wave -namecolwidth 285
configure wave -valuecolwidth 100
configure wave -justifyvalue left
configure wave -signalnamewidth 0
configure wave -snapdistance 10
configure wave -datasetprefix 0
configure wave -rowmargin 4
configure wave -childrowmargin 2
configure wave -gridoffset 0
configure wave -gridperiod 1
configure wave -griddelta 40
configure wave -timeline 0
configure wave -timelineunits ns
update
WaveRestoreZoom {432732 ps} {1298204 ps}
