#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
带图形界面的USB相位数据实时监测程序
适用于Cypress USB2.0 (CY7C68013A) FPGA相位测量系统
功能：实时显示相位值、绘制曲线、保存数据
"""

import usb.core
import usb.util
import struct
import time
import sys
from collections import deque
import threading

try:
    import tkinter as tk
    from tkinter import ttk, scrolledtext, filedialog, messagebox
    import matplotlib.pyplot as plt
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
    from matplotlib.figure import Figure
    import matplotlib.animation as animation
except ImportError as e:
    print(f"缺少必要的库: {e}")
    print("\n请安装以下依赖：")
    print("pip install pyusb matplotlib")
    sys.exit(1)

# USB设备配置
VENDOR_ID = 0x04B4
PRODUCT_ID = 0x1004
ENDPOINT_IN = 0x82
TRANSFER_SIZE = 512
BYTES_PER_SAMPLE = 4

class PhaseReaderGUI:
    """USB相位读取器图形界面"""
    
    def __init__(self, root):
        self.root = root
        self.root.title("USB相位数据实时监测系统")
        self.root.geometry("1000x700")
        
        # 数据存储
        self.phase_data = deque(maxlen=500)  # 最多保存500个数据点
        self.time_data = deque(maxlen=500)
        self.all_data_log = []  # 保存所有数据用于导出
        
        # USB设备
        self.device = None
        self.is_reading = False
        self.read_thread = None
        self.start_time = time.time()
        
        # 统计信息
        self.sample_count = 0
        self.error_count = 0
        
        # 创建界面
        self.create_widgets()
        
    def create_widgets(self):
        """创建GUI组件"""
        
        # ========== 顶部控制面板 ==========
        control_frame = ttk.LabelFrame(self.root, text="控制面板", padding=10)
        control_frame.pack(fill='x', padx=10, pady=5)
        
        # USB设备信息
        ttk.Label(control_frame, text="USB设备:").grid(row=0, column=0, sticky='w', padx=5)
        self.device_label = ttk.Label(control_frame, text="未连接", foreground="red")
        self.device_label.grid(row=0, column=1, sticky='w', padx=5)
        
        # 控制按钮
        self.connect_btn = ttk.Button(control_frame, text="连接设备", command=self.connect_device)
        self.connect_btn.grid(row=0, column=2, padx=5)
        
        self.start_btn = ttk.Button(control_frame, text="开始读取", command=self.start_reading, state='disabled')
        self.start_btn.grid(row=0, column=3, padx=5)
        
        self.stop_btn = ttk.Button(control_frame, text="停止读取", command=self.stop_reading, state='disabled')
        self.stop_btn.grid(row=0, column=4, padx=5)
        
        self.clear_btn = ttk.Button(control_frame, text="清除数据", command=self.clear_data)
        self.clear_btn.grid(row=0, column=5, padx=5)
        
        self.save_btn = ttk.Button(control_frame, text="保存数据", command=self.save_data)
        self.save_btn.grid(row=0, column=6, padx=5)
        
        # ========== 状态显示区 ==========
        status_frame = ttk.LabelFrame(self.root, text="实时数据", padding=10)
        status_frame.pack(fill='x', padx=10, pady=5)
        
        # 当前相位值（大字体显示）
        ttk.Label(status_frame, text="当前相位:").grid(row=0, column=0, sticky='w', padx=5)
        self.current_phase_label = ttk.Label(status_frame, text="0°", font=('Arial', 24, 'bold'), foreground='blue')
        self.current_phase_label.grid(row=0, column=1, sticky='w', padx=5)
        
        # 统计信息
        ttk.Label(status_frame, text="样本数:").grid(row=0, column=2, sticky='w', padx=10)
        self.sample_count_label = ttk.Label(status_frame, text="0")
        self.sample_count_label.grid(row=0, column=3, sticky='w', padx=5)
        
        ttk.Label(status_frame, text="错误:").grid(row=0, column=4, sticky='w', padx=10)
        self.error_count_label = ttk.Label(status_frame, text="0")
        self.error_count_label.grid(row=0, column=5, sticky='w', padx=5)
        
        # ========== 图表区 ==========
        plot_frame = ttk.LabelFrame(self.root, text="相位曲线", padding=5)
        plot_frame.pack(fill='both', expand=True, padx=10, pady=5)
        
        # 创建matplotlib图表
        self.fig = Figure(figsize=(8, 4), dpi=100)
        self.ax = self.fig.add_subplot(111)
        self.ax.set_xlabel('时间 (秒)')
        self.ax.set_ylabel('相位 (度)')
        self.ax.set_title('相位变化曲线')
        self.ax.grid(True)
        
        self.canvas = FigureCanvasTkAgg(self.fig, plot_frame)
        self.canvas.get_tk_widget().pack(fill='both', expand=True)
        
        # ========== 日志区 ==========
        log_frame = ttk.LabelFrame(self.root, text="运行日志", padding=5)
        log_frame.pack(fill='x', padx=10, pady=5)
        
        self.log_text = scrolledtext.ScrolledText(log_frame, height=8, state='disabled')
        self.log_text.pack(fill='x')
        
        # 启动图表更新
        self.ani = animation.FuncAnimation(self.fig, self.update_plot, interval=100, blit=False)
        
    def log_message(self, message):
        """添加日志消息"""
        self.log_text.config(state='normal')
        timestamp = time.strftime("%H:%M:%S")
        self.log_text.insert('end', f"[{timestamp}] {message}\n")
        self.log_text.see('end')
        self.log_text.config(state='disabled')
        
    def connect_device(self):
        """连接USB设备"""
        self.log_message("正在搜索USB设备...")
        
        try:
            self.device = usb.core.find(idVendor=VENDOR_ID, idProduct=PRODUCT_ID)
            
            if self.device is None:
                messagebox.showerror("错误", "未找到USB设备！\n请检查连接和固件。")
                self.log_message("❌ 未找到USB设备")
                return
            
            # 配置设备
            try:
                if self.device.is_kernel_driver_active(0):
                    self.device.detach_kernel_driver(0)
                self.device.set_configuration()
            except:
                pass
            
            # 更新界面
            device_info = f"已连接 (VID:0x{VENDOR_ID:04X} PID:0x{PRODUCT_ID:04X})"
            self.device_label.config(text=device_info, foreground="green")
            self.connect_btn.config(state='disabled')
            self.start_btn.config(state='normal')
            self.log_message(f"✅ {device_info}")
            
        except Exception as e:
            messagebox.showerror("错误", f"连接设备失败:\n{e}")
            self.log_message(f"❌ 连接失败: {e}")
    
    def start_reading(self):
        """开始读取数据"""
        if self.device is None:
            messagebox.showwarning("警告", "请先连接USB设备")
            return
        
        self.is_reading = True
        self.start_btn.config(state='disabled')
        self.stop_btn.config(state='normal')
        self.start_time = time.time()
        self.log_message("▶ 开始读取数据...")
        
        # 启动读取线程
        self.read_thread = threading.Thread(target=self.read_usb_data, daemon=True)
        self.read_thread.start()
    
    def stop_reading(self):
        """停止读取数据"""
        self.is_reading = False
        self.start_btn.config(state='normal')
        self.stop_btn.config(state='disabled')
        self.log_message("⏸ 停止读取")
    
    def read_usb_data(self):
        """USB数据读取线程"""
        while self.is_reading:
            try:
                data = self.device.read(ENDPOINT_IN, TRANSFER_SIZE, timeout=1000)
                
                # 解析数据
                for i in range(0, len(data), BYTES_PER_SAMPLE):
                    if i + BYTES_PER_SAMPLE <= len(data):
                        phase_bytes = data[i:i+BYTES_PER_SAMPLE]
                        phase = struct.unpack('<i', bytes(phase_bytes))[0]
                        
                        # 记录时间和相位
                        current_time = time.time() - self.start_time
                        self.phase_data.append(phase)
                        self.time_data.append(current_time)
                        self.all_data_log.append((current_time, phase))
                        
                        self.sample_count += 1
                        
                        # 更新界面（降低更新频率）
                        if self.sample_count % 5 == 0:
                            self.root.after(0, self.update_display, phase)
                
            except usb.core.USBError as e:
                if e.errno != 110:  # 忽略timeout
                    self.error_count += 1
                    self.log_message(f"⚠ USB错误: {e}")
            except Exception as e:
                self.error_count += 1
                self.log_message(f"⚠ 错误: {e}")
            
            time.sleep(0.01)
    
    def update_display(self, phase):
        """更新显示的当前值"""
        self.current_phase_label.config(text=f"{phase}°")
        self.sample_count_label.config(text=str(self.sample_count))
        self.error_count_label.config(text=str(self.error_count))
    
    def update_plot(self, frame):
        """更新图表"""
        if len(self.phase_data) > 0:
            self.ax.clear()
            self.ax.plot(list(self.time_data), list(self.phase_data), 'b-', linewidth=1)
            self.ax.set_xlabel('时间 (秒)')
            self.ax.set_ylabel('相位 (度)')
            self.ax.set_title(f'相位变化曲线 (样本数: {self.sample_count})')
            self.ax.grid(True, alpha=0.3)
            
            # 自动调整Y轴范围
            if len(self.phase_data) > 1:
                y_min = min(self.phase_data)
                y_max = max(self.phase_data)
                margin = (y_max - y_min) * 0.1 if y_max != y_min else 10
                self.ax.set_ylim(y_min - margin, y_max + margin)
    
    def clear_data(self):
        """清除数据"""
        self.phase_data.clear()
        self.time_data.clear()
        self.sample_count = 0
        self.error_count = 0
        self.start_time = time.time()
        self.update_display(0)
        self.log_message("🗑 数据已清除")
    
    def save_data(self):
        """保存数据到CSV文件"""
        if len(self.all_data_log) == 0:
            messagebox.showwarning("警告", "没有数据可保存")
            return
        
        filename = filedialog.asksaveasfilename(
            defaultextension=".csv",
            filetypes=[("CSV文件", "*.csv"), ("所有文件", "*.*")],
            initialfile=f"phase_data_{time.strftime('%Y%m%d_%H%M%S')}.csv"
        )
        
        if filename:
            try:
                with open(filename, 'w', encoding='utf-8') as f:
                    f.write("时间(秒),相位(度)\n")
                    for t, phase in self.all_data_log:
                        f.write(f"{t:.3f},{phase}\n")
                
                self.log_message(f"💾 数据已保存: {filename}")
                messagebox.showinfo("成功", f"数据已保存到:\n{filename}")
            except Exception as e:
                messagebox.showerror("错误", f"保存失败:\n{e}")

def main():
    """主程序"""
    root = tk.Tk()
    app = PhaseReaderGUI(root)
    root.mainloop()

if __name__ == '__main__':
    main()

