#ifndef USB_DIAGNOSTIC_H
#define USB_DIAGNOSTIC_H

#include <QObject>
#include <QString>
#include <libusb-1.0/libusb.h>

class USBDiagnostic : public QObject
{
    Q_OBJECT

public:
    explicit USBDiagnostic(QObject *parent = nullptr);
    
    // 执行完整的USB设备诊断
    QString performDiagnostic(uint16_t vendorId = 0x04B4, uint16_t productId = 0x1004);

private:
    // 获取设备详细信息
    QString getDeviceDetails(libusb_device *dev);
    
    // 根据错误代码提供解决建议
    QString getOpenErrorSuggestion(int error);
    
    // 检查接口配置
    QString checkInterface(libusb_device_handle *handle);
};

#endif // USB_DIAGNOSTIC_H
