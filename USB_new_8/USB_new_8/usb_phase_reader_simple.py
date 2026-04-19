#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
简单命令行版USB相位数据读取程序
适用于Cypress USB2.0 (CY7C68013A) FPGA相位测量系统
"""

import usb.core
import usb.util
import struct
import time
import sys

# USB设备配置
VENDOR_ID = 0x04B4   # Cypress默认VID
PRODUCT_ID = 0x1004  # Cypress默认PID (可能需要根据固件调整)
ENDPOINT_IN = 0x82   # Bulk IN端点

# 数据传输配置
TRANSFER_SIZE = 512  # 每次传输字节数（与CyControl.exe一致）
BYTES_PER_SAMPLE = 4 # 每个相位值占4字节

def find_usb_device():
    """查找USB设备"""
    print("正在搜索USB设备...")
    print(f"VID: 0x{VENDOR_ID:04X}, PID: 0x{PRODUCT_ID:04X}")
    
    dev = usb.core.find(idVendor=VENDOR_ID, idProduct=PRODUCT_ID)
    
    if dev is None:
        print("\n❌ 未找到USB设备！")
        print("\n请检查：")
        print("1. USB线缆是否连接")
        print("2. 固件是否已下载到USB芯片")
        print("3. FPGA配置是否已加载")
        print("4. VID/PID是否正确（可能需要修改脚本中的VID/PID）")
        return None
    
    print(f"✅ 找到设备: {dev.manufacturer} {dev.product}")
    return dev

def configure_device(dev):
    """配置USB设备"""
    try:
        # 如果设备被内核驱动占用，先分离
        if dev.is_kernel_driver_active(0):
            print("正在分离内核驱动...")
            dev.detach_kernel_driver(0)
        
        # 设置配置
        dev.set_configuration()
        print("✅ USB设备配置完成")
        return True
    except Exception as e:
        print(f"⚠️  配置设备时出现警告: {e}")
        print("尝试继续运行...")
        return True

def parse_phase_data(data):
    """
    解析相位数据（小端序32位有符号整数）
    
    参数:
        data: 4字节数组 [byte0, byte1, byte2, byte3]
    
    返回:
        相位值（度）
    """
    # 小端序，有符号32位整数
    phase_value = struct.unpack('<i', bytes(data))[0]
    return phase_value

def read_and_display_continuous(dev):
    """连续读取并显示相位数据"""
    print("\n" + "="*60)
    print("开始实时读取相位数据...")
    print("按 Ctrl+C 停止")
    print("="*60 + "\n")
    
    sample_count = 0
    error_count = 0
    
    try:
        while True:
            try:
                # 从USB端点读取数据
                data = dev.read(ENDPOINT_IN, TRANSFER_SIZE, timeout=1000)
                
                # 解析数据（每4个字节一组）
                for i in range(0, len(data), BYTES_PER_SAMPLE):
                    if i + BYTES_PER_SAMPLE <= len(data):
                        # 提取4个字节
                        phase_bytes = data[i:i+BYTES_PER_SAMPLE]
                        
                        # 解析为相位值
                        phase = parse_phase_data(phase_bytes)
                        
                        # 显示（每10个样本显示一次，避免刷屏）
                        if sample_count % 10 == 0:
                            # 格式化显示
                            hex_str = ' '.join(f'{b:02X}' for b in phase_bytes)
                            print(f"[{sample_count:06d}] 原始数据: {hex_str} → 相位: {phase:8d}° ", end='')
                            
                            # 简单的状态指示
                            if phase == 0:
                                print("(无信号)")
                            elif abs(phase) < 360:
                                print(f"(约{phase/360:.2f}圈)")
                            else:
                                print(f"({phase//360}圈 + {phase%360}°)")
                        
                        sample_count += 1
                
                # 短暂延时，避免CPU占用过高
                time.sleep(0.01)
                
            except usb.core.USBError as e:
                if e.errno == 110:  # Timeout
                    print(".", end='', flush=True)
                else:
                    error_count += 1
                    print(f"\n⚠️  USB读取错误 ({error_count}): {e}")
                    if error_count > 10:
                        print("错误次数过多，退出程序")
                        break
                    time.sleep(0.1)
    
    except KeyboardInterrupt:
        print("\n\n" + "="*60)
        print(f"已停止。共读取 {sample_count} 个样本")
        print("="*60)

def read_single_transfer(dev):
    """单次读取数据（调试用）"""
    print("\n执行单次数据传输测试...")
    
    try:
        data = dev.read(ENDPOINT_IN, TRANSFER_SIZE, timeout=1000)
        print(f"✅ 读取成功：{len(data)} 字节\n")
        
        # 显示前64字节的十六进制格式（类似CyControl.exe）
        print("前64字节数据（十六进制）：")
        for i in range(0, min(64, len(data)), 16):
            addr = f"{i:04X}"
            hex_data = ' '.join(f'{data[j]:02X}' for j in range(i, min(i+16, len(data))))
            print(f"{addr}  {hex_data}")
        
        # 解析前几个相位值
        print("\n解析的相位值（前10个）：")
        for i in range(0, min(40, len(data)), BYTES_PER_SAMPLE):
            if i + BYTES_PER_SAMPLE <= len(data):
                phase_bytes = data[i:i+BYTES_PER_SAMPLE]
                phase = parse_phase_data(phase_bytes)
                hex_str = ' '.join(f'{b:02X}' for b in phase_bytes)
                print(f"  偏移{i:04d}: [{hex_str}] = {phase:8d}°")
        
        return True
        
    except usb.core.USBError as e:
        print(f"❌ 读取失败: {e}")
        return False

def main():
    """主程序"""
    print("="*60)
    print("   USB相位数据读取程序 v1.0")
    print("   FPGA Phase Measurement USB Reader")
    print("="*60)
    
    # 查找并配置设备
    dev = find_usb_device()
    if dev is None:
        print("\n提示：如果使用的是自定义固件，请修改脚本中的VID和PID")
        sys.exit(1)
    
    if not configure_device(dev):
        sys.exit(1)
    
    # 选择模式
    print("\n请选择模式：")
    print("1. 单次读取（测试）")
    print("2. 连续实时读取")
    
    try:
        choice = input("\n请输入选择 (1/2，默认2): ").strip()
        if choice == '1':
            read_single_transfer(dev)
        else:
            read_and_display_continuous(dev)
    except KeyboardInterrupt:
        print("\n\n程序已退出")
    
    # 释放设备
    usb.util.dispose_resources(dev)
    print("\n再见！")

if __name__ == '__main__':
    main()

