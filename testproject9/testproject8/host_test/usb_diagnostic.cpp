#include "usb_diagnostic.h"
#include <QDebug>
#include <QStringList>

USBDiagnostic::USBDiagnostic(QObject *parent) : QObject(parent)
{
}

QString USBDiagnostic::performDiagnostic(uint16_t vendorId, uint16_t productId)
{
    QStringList results;
    results << "=== USB设备诊断报告 ===\n";
    
    // 1. 检查libusb初始化
    libusb_context *ctx = nullptr;
    int ret = libusb_init(&ctx);
    if (ret < 0) {
        results << QString("❌ libusb初始化失败: %1").arg(libusb_error_name(ret));
        return results.join("\n");
    }
    results << "✅ libusb初始化成功";
    
    // 2. 列出所有USB设备
    libusb_device **devs;
    ssize_t cnt = libusb_get_device_list(ctx, &devs);
    if (cnt < 0) {
        results << QString("❌ 无法获取USB设备列表: %1").arg(libusb_error_name(cnt));
        libusb_exit(ctx);
        return results.join("\n");
    }
    
    results << QString("📋 发现 %1 个USB设备").arg(cnt);
    
    // 3. 查找目标设备
    bool deviceFound = false;
    libusb_device *targetDevice = nullptr;
    
    for (ssize_t i = 0; i < cnt; i++) {
        libusb_device *dev = devs[i];
        struct libusb_device_descriptor desc;
        
        ret = libusb_get_device_descriptor(dev, &desc);
        if (ret < 0) continue;
        
        results << QString("🔍 设备 %1: VID=0x%2, PID=0x%3")
                   .arg(i+1)
                   .arg(desc.idVendor, 4, 16, QChar('0'))
                   .arg(desc.idProduct, 4, 16, QChar('0'));
        
        if (desc.idVendor == vendorId && desc.idProduct == productId) {
            deviceFound = true;
            targetDevice = dev;
            results << "  ✅ 找到目标设备！";
            
            // 获取详细信息
            results << getDeviceDetails(dev);
        }
    }
    
    if (!deviceFound) {
        results << QString("❌ 未找到目标设备 (VID: 0x%1, PID: 0x%2)")
                   .arg(vendorId, 4, 16, QChar('0'))
                   .arg(productId, 4, 16, QChar('0'));
        results << "\n💡 建议检查：";
        results << "  1. 设备是否正确连接";
        results << "  2. VID/PID是否正确";
        results << "  3. 设备是否被其他程序占用";
    } else {
        // 4. 尝试打开设备
        results << "\n🔧 尝试打开设备...";
        libusb_device_handle *handle;
        ret = libusb_open(targetDevice, &handle);
        if (ret < 0) {
            results << QString("❌ 无法打开设备: %1").arg(libusb_error_name(ret));
            results << getOpenErrorSuggestion(ret);
        } else {
            results << "✅ 设备打开成功";
            
            // 检查接口
            results << checkInterface(handle);
            
            libusb_close(handle);
        }
    }
    
    libusb_free_device_list(devs, 1);
    libusb_exit(ctx);
    
    return results.join("\n");
}

QString USBDiagnostic::getDeviceDetails(libusb_device *dev)
{
    QStringList details;
    struct libusb_device_descriptor desc;
    
    int ret = libusb_get_device_descriptor(dev, &desc);
    if (ret < 0) {
        return "  ❌ 无法获取设备描述符";
    }
    
    details << QString("  📊 设备类: 0x%1").arg(desc.bDeviceClass, 2, 16, QChar('0'));
    details << QString("  📊 USB版本: %1.%2")
               .arg(desc.bcdUSB >> 8)
               .arg((desc.bcdUSB & 0xFF) / 16);
    details << QString("  📊 最大包大小: %1").arg(desc.bMaxPacketSize0);
    
    // 尝试获取字符串描述符
    libusb_device_handle *handle;
    ret = libusb_open(dev, &handle);
    if (ret == 0) {
        unsigned char string_desc[256];
        
        // 制造商
        if (desc.iManufacturer > 0) {
            ret = libusb_get_string_descriptor_ascii(handle, desc.iManufacturer, 
                                                   string_desc, sizeof(string_desc));
            if (ret > 0) {
                details << QString("  🏭 制造商: %1").arg(QString::fromLatin1((char*)string_desc));
            }
        }
        
        // 产品名
        if (desc.iProduct > 0) {
            ret = libusb_get_string_descriptor_ascii(handle, desc.iProduct, 
                                                   string_desc, sizeof(string_desc));
            if (ret > 0) {
                details << QString("  📦 产品: %1").arg(QString::fromLatin1((char*)string_desc));
            }
        }
        
        libusb_close(handle);
    }
    
    return details.join("\n");
}

QString USBDiagnostic::getOpenErrorSuggestion(int error)
{
    QStringList suggestions;
    suggestions << "\n💡 解决建议：";
    
    switch (error) {
    case LIBUSB_ERROR_ACCESS:
        suggestions << "  1. 以管理员身份运行程序";
        suggestions << "  2. 检查设备驱动是否正确安装";
        suggestions << "  3. 使用Zadig工具安装WinUSB驱动";
        break;
    case LIBUSB_ERROR_NO_DEVICE:
        suggestions << "  1. 重新插拔USB设备";
        suggestions << "  2. 尝试不同的USB端口";
        suggestions << "  3. 检查USB线缆";
        break;
    case LIBUSB_ERROR_BUSY:
        suggestions << "  1. 关闭其他可能使用该设备的程序";
        suggestions << "  2. 重启计算机";
        break;
    case LIBUSB_ERROR_NOT_SUPPORTED:
        suggestions << "  ⚠️  设备驱动不兼容libusb！";
        suggestions << "  1. 【关键】使用Zadig工具安装WinUSB驱动：";
        suggestions << "     - 下载Zadig: https://zadig.akeo.ie/";
        suggestions << "     - 以管理员身份运行Zadig";
        suggestions << "     - 选择 Options → List All Devices";
        suggestions << "     - 找到您的CY7C68013A设备";
        suggestions << "     - 选择 WinUSB 驱动";
        suggestions << "     - 点击 Replace Driver";
        suggestions << "  2. 确保设备当前使用的不是Windows默认驱动";
        suggestions << "  3. 安装驱动后重新插拔设备";
        break;
    default:
        suggestions << "  1. 检查设备驱动安装";
        suggestions << "  2. 重新插拔设备";
        suggestions << "  3. 以管理员身份运行";
        break;
    }
    
    return suggestions.join("\n");
}

QString USBDiagnostic::checkInterface(libusb_device_handle *handle)
{
    QStringList results;
    results << "\n🔌 检查接口配置...";
    
    libusb_device *dev = libusb_get_device(handle);
    struct libusb_config_descriptor *config;
    
    int ret = libusb_get_active_config_descriptor(dev, &config);
    if (ret < 0) {
        results << QString("❌ 无法获取配置描述符: %1").arg(libusb_error_name(ret));
        return results.join("\n");
    }
    
    results << QString("✅ 配置描述符获取成功，接口数: %1").arg(config->bNumInterfaces);
    
    // 检查接口0（程序使用的接口）
    if (config->bNumInterfaces > 0) {
        const struct libusb_interface *interface = &config->interface[0];
        const struct libusb_interface_descriptor *altsetting = &interface->altsetting[0];
        
        results << QString("📋 接口0信息:");
        results << QString("  - 端点数: %1").arg(altsetting->bNumEndpoints);
        results << QString("  - 接口类: 0x%1").arg(altsetting->bInterfaceClass, 2, 16, QChar('0'));
        
        // 列出所有端点
        for (int i = 0; i < altsetting->bNumEndpoints; i++) {
            const struct libusb_endpoint_descriptor *endpoint = &altsetting->endpoint[i];
            QString direction = (endpoint->bEndpointAddress & LIBUSB_ENDPOINT_IN) ? "IN" : "OUT";
            results << QString("  - 端点%1: 0x%2 (%3)")
                       .arg(i+1)
                       .arg(endpoint->bEndpointAddress, 2, 16, QChar('0'))
                       .arg(direction);
        }
        
        // 尝试声明接口
        ret = libusb_claim_interface(handle, 0);
        if (ret < 0) {
            results << QString("❌ 无法声明接口0: %1").arg(libusb_error_name(ret));
            if (ret == LIBUSB_ERROR_BUSY) {
                results << "  💡 接口被其他程序占用，请关闭相关程序";
            }
        } else {
            results << "✅ 接口0声明成功";
            libusb_release_interface(handle, 0);
        }
    }
    
    libusb_free_config_descriptor(config);
    return results.join("\n");
}
