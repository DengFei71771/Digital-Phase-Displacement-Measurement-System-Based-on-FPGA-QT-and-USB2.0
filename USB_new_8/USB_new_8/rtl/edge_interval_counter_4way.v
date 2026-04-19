`timescale 1ns / 1ps

// =========================================================================
// 四路边沿间隔计数器 (等效 480MHz )
// =========================================================================
module edge_interval_counter_4way(
    input  wire clk_120m, clk_120m_90, clk_120m_180, clk_120m_270, 
    input  wire rst_n,
    input  wire ref_signal, 
    input  wire meas_signal,
    input  wire sample_gate,
    output reg [15:0] N_plus, N_minus, Np_prime, Nm_prime,
    output wire signed [22:0] Cycle_count, 
    output reg valid
);

    // =========================================================
    // 1. 异相过采样物理层捕获
    // =========================================================
    reg r_0, r_90, r_180, r_270;
    reg m_0, m_90, m_180, m_270;

    always @(posedge clk_120m)     r_0 <= ref_signal;
    always @(posedge clk_120m_90)  r_90 <= ref_signal;
    always @(posedge clk_120m_180) r_180 <= ref_signal;
    always @(posedge clk_120m_270) r_270 <= ref_signal;

    always @(posedge clk_120m)     m_0 <= meas_signal;
    always @(posedge clk_120m_90)  m_90 <= meas_signal;
    always @(posedge clk_120m_180) m_180 <= meas_signal;
    always @(posedge clk_120m_270) m_270 <= meas_signal;

    // =========================================================
    // 2. 跨时钟域同步与四相位快照拼接
    // =========================================================
    reg [3:0] r_sync, m_sync, r_sync_d, m_sync_d;

    always @(posedge clk_120m or negedge rst_n) begin
        if (!rst_n) begin
            r_sync <= 4'd0; m_sync <= 4'd0;
            r_sync_d <= 4'd0; m_sync_d <= 4'd0;
        end else begin
            // 拼接顺序：{270°, 180°, 90°, 0°}
            r_sync   <= {r_270, r_180, r_90, r_0};
            m_sync   <= {m_270, m_180, m_90, m_0};
            r_sync_d <= r_sync; 
            m_sync_d <= m_sync;
        end
    end

    // =========================================================
    // 3. 边沿检测与偏移量 (Offset) 计算逻辑 
    // =========================================================
    reg r_pos_flag, r_neg_flag, m_pos_flag, m_neg_flag;
    reg [2:0] r_pos_offset, r_neg_offset, m_pos_offset, m_neg_offset; 

    // 严谨的时间顺序:
    always @(*) begin
        // 默认不触发
        r_pos_flag = 0; r_pos_offset = 0; r_neg_flag = 0; r_neg_offset = 0;
        m_pos_flag = 0; m_pos_offset = 0; m_neg_flag = 0; m_neg_offset = 0;
        
        // --- 参考信号 (R) 边沿分析 ---
        if (!r_sync_d[3] && r_sync[0])      begin r_pos_flag = 1; r_pos_offset = 3'd0; end 
        else if (!r_sync[0] && r_sync[1])   begin r_pos_flag = 1; r_pos_offset = 3'd1; end 
        else if (!r_sync[1] && r_sync[2])   begin r_pos_flag = 1; r_pos_offset = 3'd2; end 
        else if (!r_sync[2] && r_sync[3])   begin r_pos_flag = 1; r_pos_offset = 3'd3; end

        if (r_sync_d[3] && !r_sync[0])      begin r_neg_flag = 1; r_neg_offset = 3'd0; end 
        else if (r_sync[0] && !r_sync[1])   begin r_neg_flag = 1; r_neg_offset = 3'd1; end 
        else if (r_sync[1] && !r_sync[2])   begin r_neg_flag = 1; r_neg_offset = 3'd2; end 
        else if (r_sync[2] && !r_sync[3])   begin r_neg_flag = 1; r_neg_offset = 3'd3; end
        
        // --- 测量信号 (M) 边沿分析 ---
        if (!m_sync_d[3] && m_sync[0])      begin m_pos_flag = 1; m_pos_offset = 3'd0; end 
        else if (!m_sync[0] && m_sync[1])   begin m_pos_flag = 1; m_pos_offset = 3'd1; end 
        else if (!m_sync[1] && m_sync[2])   begin m_pos_flag = 1; m_pos_offset = 3'd2; end 
        else if (!m_sync[2] && m_sync[3])   begin m_pos_flag = 1; m_pos_offset = 3'd3; end

        if (m_sync_d[3] && !m_sync[0])      begin m_neg_flag = 1; m_neg_offset = 3'd0; end 
        else if (m_sync[0] && !m_sync[1])   begin m_neg_flag = 1; m_neg_offset = 3'd1; end 
        else if (m_sync[1] && !m_sync[2])   begin m_neg_flag = 1; m_neg_offset = 3'd2; end 
        else if (m_sync[2] && !m_sync[3])   begin m_neg_flag = 1; m_neg_offset = 3'd3; end
    end

    // =========================================================
    // 4. 全局净周期计数器
    // =========================================================
    reg signed [22:0] global_net_cycle;
    assign Cycle_count = global_net_cycle;

    always @(posedge clk_120m or negedge rst_n) begin
        if (!rst_n) global_net_cycle <= 0;
        else begin
            case ({m_pos_flag, r_pos_flag})
                2'b10: global_net_cycle <= global_net_cycle + 23'sd1;
                2'b01: global_net_cycle <= global_net_cycle - 23'sd1;
                default: ; // 若同周期发生，净变动为0
            endcase
        end
    end

    // =========================================================
    // 5. 🎯 无缝乒乓核心：全连续时间戳 TDC 引擎
    // =========================================================
    reg [15:0] free_cnt;
    
    // 四个关键边沿的历史绝对时间戳
    reg [15:0] r_pos_ts, m_pos_ts, r_neg_ts, m_neg_ts;

    // 组合逻辑旁路：用于完美计算发生在同一个 120MHz 周期内的边缘
    wire [15:0] cur_r_p_ts = free_cnt + r_pos_offset;
    wire [15:0] cur_m_p_ts = free_cnt + m_pos_offset;
    wire [15:0] cur_r_n_ts = free_cnt + r_neg_offset;
    wire [15:0] cur_m_n_ts = free_cnt + m_neg_offset;

    always @(posedge clk_120m or negedge rst_n) begin
        if (!rst_n) begin
            free_cnt <= 0;
            r_pos_ts <= 0; m_pos_ts <= 0; r_neg_ts <= 0; m_neg_ts <= 0;
            N_plus <= 0; N_minus <= 0; Np_prime <= 0; Nm_prime <= 0;
            valid <= 0;
        end else begin
            // 自由计数器，每个时钟周期恒定步进 4 (等效 480MHz 刻度)
            free_cnt <= free_cnt + 16'd4;

            // --- 更新历史时间戳 ---
            if (r_pos_flag) r_pos_ts <= cur_r_p_ts;
            if (m_pos_flag) m_pos_ts <= cur_m_p_ts;
            if (r_neg_flag) r_neg_ts <= cur_r_n_ts;
            if (m_neg_flag) m_neg_ts <= cur_m_n_ts;

            // --- 🎯 正脉冲差值计算 (无溢出风险) ---
            if (m_pos_flag) begin
                // 如果 R 和 M 挤在同一个周期，且 R 先发生，用当前的 R
                if (r_pos_flag && (r_pos_offset <= m_pos_offset))
                    N_plus <= cur_m_p_ts - cur_r_p_ts;
                else
                    N_plus <= cur_m_p_ts - r_pos_ts;
            end

            if (r_pos_flag) begin
                // 如果 M 和 R 挤在同一个周期，且 M 先发生，用当前的 M
                if (m_pos_flag && (m_pos_offset < r_pos_offset))
                    N_minus <= cur_r_p_ts - cur_m_p_ts;
                else
                    N_minus <= cur_r_p_ts - m_pos_ts;
            end

            // --- 🎯 负脉冲差值计算 ---
            if (m_neg_flag) begin
                if (r_neg_flag && (r_neg_offset <= m_neg_offset))
                    Np_prime <= cur_m_n_ts - cur_r_n_ts;
                else
                    Np_prime <= cur_m_n_ts - r_neg_ts;
            end

            if (r_neg_flag) begin
                if (m_neg_flag && (m_neg_offset < r_neg_offset))
                    Nm_prime <= cur_r_n_ts - cur_m_n_ts;
                else
                    Nm_prime <= cur_r_n_ts - m_neg_ts;
            end

            // --- 🎯 有效标志输出 ---
            // 参考信号的每一个上升沿，意味着必定有一轮完整的正负脉冲差值已被更新完毕！
            // 直接触发下一级计算
            valid <= r_pos_flag;
        end
    end

endmodule