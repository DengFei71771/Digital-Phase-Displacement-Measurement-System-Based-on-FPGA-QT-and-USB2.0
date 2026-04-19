#ifndef USBDEVICE_H
#define USBDEVICE_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QVector>
#include <libusb-1.0/libusb.h>
#include <atomic>   // 新增：用于无锁编程
#include <thread>   // 新增：用于底层事件监听线程

// CY7C68013A USB设备类 - 高性能异步版
class USBDevice : public QThread
{
    Q_OBJECT

public:
    explicit USBDevice(QObject *parent = nullptr);
    ~USBDevice();

    // 打开USB设备
    bool openDevice(uint16_t vendorId = 0x04B4, uint16_t productId = 0x1004);

    // 关闭USB设备
    void closeDevice();

    // 检查设备是否已打开
    bool isOpen() const { return deviceHandle != nullptr; }

    // 检查libusb是否初始化成功
    bool isInitialized() const { return context != nullptr; }

    // 启动数据接收
    void startReceiving();

    // 停止数据接收
    void stopReceiving();

    // 获取设备信息
    QString getDeviceInfo() const;

    // 测试端点功能
    void testEndpoints();

    // 获取端点测试结果（用于UI显示）
    QString getEndpointTestResults();

signals:
    // 发送一批数据到UI线程
    void dataBatchReceived(const QVector<quint32> &dataBatch);
    void errorOccurred(const QString &error);
    void deviceStatusChanged(bool connected);

protected:
    void run() override; // 消费者解析线程

private:
    libusb_context *context;
    libusb_device_handle *deviceHandle;

    std::atomic<bool> running; // 改为原子操作，保证跨线程启停的安全
    QMutex mutex;

    // USB端点配置
    static const int ENDPOINT_IN = 0x82;  // 【关键修复】恢复为原先能跑通的 EP2 IN (0x82)
    static const int INTERFACE_NUM = 0;

    // ==========================================
    // 高性能异步框架专属成员
    // ==========================================
    static const int NUM_TRANSFERS = 64;         // 并发请求池大小提高，防止小包掉速
    static const int TRANSFER_SIZE = 2048;       // 每个请求改为 2KB (正好是4个512字节微帧)
    libusb_transfer *transfers[NUM_TRANSFERS];
    uint8_t *transferBuffers[NUM_TRANSFERS];

    std::thread eventThread;                     // 处理 libusb 底层事件的独立线程
    void handleLibusbEvents();                   // 事件线程主函数

    static void LIBUSB_CALL transferCallback(struct libusb_transfer *transfer); // 硬件完成回调

    // 无锁环形队列 (64MB，足以缓冲几秒钟的 1MHz 突发数据)
    static const uint64_t RING_BUFFER_SIZE = 64 * 1024 * 1024;
    uint8_t *ringBuffer;
    std::atomic<uint64_t> writePtr; // 写指针 (生产者/硬件回调使用)
    std::atomic<uint64_t> readPtr;  // 读指针 (消费者/解析线程使用)
    std::atomic<int> activeTransfers; // 当前仍在 libusb 队列中的传输数
};

#endif // USBDEVICE_H
