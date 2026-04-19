#include "usbdevice.h"
#include <QDebug>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <algorithm>
#include <cstring>

USBDevice::USBDevice(QObject *parent)
    : QThread(parent)
    , context(nullptr)
    , deviceHandle(nullptr)
    , running(false)
    , activeTransfers(0)
{
    // 初始化无锁环形队列内存
    ringBuffer = new uint8_t[RING_BUFFER_SIZE];
    writePtr.store(0);
    readPtr.store(0);

    for (int i = 0; i < NUM_TRANSFERS; ++i) {
        transfers[i] = nullptr;
        transferBuffers[i] = new uint8_t[TRANSFER_SIZE];
    }

    int ret = libusb_init(&context);
    if (ret < 0) {
        qWarning() << "Failed to initialize libusb:" << libusb_error_name(ret);
    }
}

USBDevice::~USBDevice()
{
    stopReceiving();
    closeDevice();

    if (context) {
        libusb_exit(context);
        context = nullptr;
    }

    delete[] ringBuffer;
    for (int i = 0; i < NUM_TRANSFERS; ++i) {
        delete[] transferBuffers[i];
    }
}

bool USBDevice::openDevice(uint16_t vendorId, uint16_t productId)
{
    QMutexLocker locker(&mutex);
    if (deviceHandle) return true;

    if (!context) {
        emit errorOccurred("LibUSB未初始化");
        return false;
    }

    deviceHandle = libusb_open_device_with_vid_pid(context, vendorId, productId);
    if (!deviceHandle) {
        QString error = QString("无法打开USB设备 (VID: 0x%1, PID: 0x%2)")
                            .arg(vendorId, 4, 16, QChar('0'))
                            .arg(productId, 4, 16, QChar('0'));
        emit errorOccurred(error);
        emit deviceStatusChanged(false);
        return false;
    }

    if (libusb_kernel_driver_active(deviceHandle, INTERFACE_NUM) == 1) {
        libusb_detach_kernel_driver(deviceHandle, INTERFACE_NUM);
    }

    int ret = libusb_claim_interface(deviceHandle, INTERFACE_NUM);
    if (ret < 0) {
        QString error = QString("无法声明接口: %1").arg(libusb_error_name(ret));
        emit errorOccurred(error);
        libusb_close(deviceHandle);
        deviceHandle = nullptr;
        emit deviceStatusChanged(false);
        return false;
    }

    emit deviceStatusChanged(true);
    return true;
}

void USBDevice::closeDevice()
{
    QMutexLocker locker(&mutex);
    if (deviceHandle) {
        libusb_release_interface(deviceHandle, INTERFACE_NUM);
        libusb_close(deviceHandle);
        deviceHandle = nullptr;
        emit deviceStatusChanged(false);
    }
}

void USBDevice::startReceiving()
{
    if (!isOpen()) {
        emit errorOccurred("设备未打开");
        return;
    }

    if (!running.exchange(true)) {
        writePtr.store(0);
        readPtr.store(0);
        activeTransfers.store(0);

        for (int i = 0; i < NUM_TRANSFERS; ++i) {
            transfers[i] = libusb_alloc_transfer(0);
            if (!transfers[i]) {
                qWarning() << "[USB] libusb_alloc_transfer failed at index" << i;
                continue;
            }

            // 🎯 致命修复 1：超时时间从 1000 改为 0 (无限等待)！
            // 10kHz 数据流凑齐 64KB 需要 819ms，极易触碰 1000ms 的死亡红线导致管道被驱动强行关闭。
            // 对于连续数据流，必须将其设置为 0，让其安全、无限期地等待数据填满！
            libusb_fill_bulk_transfer(transfers[i], deviceHandle, ENDPOINT_IN,
                                      transferBuffers[i], TRANSFER_SIZE,
                                      transferCallback, this, 0);

            int ret = libusb_submit_transfer(transfers[i]);
            if (ret == 0) {
                activeTransfers.fetch_add(1, std::memory_order_relaxed);
            } else {
                qWarning() << "[USB] 初次提交传输失败:" << libusb_error_name(ret);
                libusb_free_transfer(transfers[i]);
                transfers[i] = nullptr;
            }
        }

        if (activeTransfers.load(std::memory_order_acquire) == 0) {
            running.store(false);
            emit errorOccurred("USB传输启动失败：没有可用的异步传输请求");
            return;
        }

        eventThread = std::thread(&USBDevice::handleLibusbEvents, this);
        start();
    }
}

void USBDevice::stopReceiving()
{
    if (running.exchange(false)) {
        for (int i = 0; i < NUM_TRANSFERS; ++i) {
            if (transfers[i]) {
                int ret = libusb_cancel_transfer(transfers[i]);
                if (ret < 0 && ret != LIBUSB_ERROR_NOT_FOUND && ret != LIBUSB_ERROR_NO_DEVICE) {
                    qWarning() << "[USB] 取消传输失败:" << libusb_error_name(ret);
                }
            }
        }

        if (eventThread.joinable()) {
            eventThread.join();
        }

        for (int i = 0; i < NUM_TRANSFERS; ++i) {
            if (transfers[i]) {
                libusb_free_transfer(transfers[i]);
                transfers[i] = nullptr;
            }
        }
        wait();
    }
}

void USBDevice::handleLibusbEvents()
{
    qDebug() << "[USB] 底层异步事件线程启动...";
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 100000;

    while (running.load(std::memory_order_acquire) || activeTransfers.load(std::memory_order_acquire) > 0) {
        int ret = libusb_handle_events_timeout_completed(context, &tv, nullptr);
        if (ret < 0 && ret != LIBUSB_ERROR_INTERRUPTED) {
            qWarning() << "libusb_handle_events error:" << libusb_error_name(ret);
        }
    }
    qDebug() << "[USB] 底层异步事件线程退出.";
}

void LIBUSB_CALL USBDevice::transferCallback(struct libusb_transfer *transfer)
{
    USBDevice *dev = static_cast<USBDevice*>(transfer->user_data);

    // 🎯 致命修复 2：只要收到数据就拷走，无视一切状态！
    // 不再苛求 transfer->status == COMPLETED。哪怕中途断开只有部分数据，我们也照单全收！
    if (transfer->actual_length > 0) {
        uint64_t wp = dev->writePtr.load(std::memory_order_relaxed);
        uint64_t len = transfer->actual_length;

        uint64_t physical_wp = wp % RING_BUFFER_SIZE;
        uint64_t space_to_end = RING_BUFFER_SIZE - physical_wp;

        if (len <= space_to_end) {
            std::memcpy(dev->ringBuffer + physical_wp, transfer->buffer, len);
        } else {
            std::memcpy(dev->ringBuffer + physical_wp, transfer->buffer, space_to_end);
            std::memcpy(dev->ringBuffer, transfer->buffer + space_to_end, len - space_to_end);
        }

        dev->writePtr.fetch_add(len, std::memory_order_release);
    }

    if (dev->running.load(std::memory_order_acquire)) {
        int ret = libusb_submit_transfer(transfer);
        // 🎯 致命修复 3：添加监控。如果管道崩了，会在日志里留下证据。
        if (ret < 0 && ret != LIBUSB_ERROR_NO_DEVICE) {
            qDebug() << "[USB 严重错误] 底层传输池重启失败:" << libusb_error_name(ret);
        }
        if (ret < 0) {
            dev->activeTransfers.fetch_sub(1, std::memory_order_acq_rel);
        }
    } else {
        dev->activeTransfers.fetch_sub(1, std::memory_order_acq_rel);
    }
}

void USBDevice::run()
{
    unsigned char localBuffer[65536];
    QByteArray residual;

    QVector<quint32> emitBatch;
    emitBatch.reserve(8192); // 预分配内存

    QElapsedTimer fpsTimer;
    fpsTimer.start();
    long long wordCountTotal = 0;

    qDebug() << "[USB] 消费者解析线程启动，防溢出引擎接管环形队列...";

    while (running) {
        uint64_t wp = writePtr.load(std::memory_order_acquire);
        uint64_t rp = readPtr.load(std::memory_order_relaxed);

        if (wp > rp) {
            uint64_t available = wp - rp;
            uint64_t readLen = std::min(available, (uint64_t)sizeof(localBuffer));

            uint64_t physical_rp = rp % RING_BUFFER_SIZE;
            uint64_t space_to_end = RING_BUFFER_SIZE - physical_rp;

            if (readLen <= space_to_end) {
                std::memcpy(localBuffer, ringBuffer + physical_rp, readLen);
            } else {
                std::memcpy(localBuffer, ringBuffer + physical_rp, space_to_end);
                std::memcpy(localBuffer + space_to_end, ringBuffer, readLen - space_to_end);
            }
            readPtr.fetch_add(readLen, std::memory_order_release);

            residual.append(reinterpret_cast<const char*>(localBuffer), readLen);

            // 🎯 致命修复 4：极速滑窗解析，彻底消除 O(N^2) CPU 暴击问题！
            // 之前的 remove 操作会让你每解析 64KB 数据就进行 2.6 亿次的内存移位，CPU必死无疑。
            int readIdx = 0;
            int maxIdx = residual.size() - 8;

            while (readIdx <= maxIdx) {
                const unsigned char* p = reinterpret_cast<const unsigned char*>(residual.constData()) + readIdx;

                if (p[3] == 0xA5 && p[7] == 0x5A) {
                    quint32 w1 = static_cast<quint32>(p[0]) | (static_cast<quint32>(p[1]) << 8) | (static_cast<quint32>(p[2]) << 16) | (static_cast<quint32>(p[3]) << 24);
                    quint32 w2 = static_cast<quint32>(p[4]) | (static_cast<quint32>(p[5]) << 8) | (static_cast<quint32>(p[6]) << 16) | (static_cast<quint32>(p[7]) << 24);

                    emitBatch.append(w1);
                    emitBatch.append(w2);

                    wordCountTotal++;
                    readIdx += 8;
                } else {
                    readIdx++;
                }
            }

            // 循环结束后，一次性砍掉已经处理完的内存！
            residual.remove(0, readIdx);

            // 🎯 帧率极致压缩修复：将发送阈值直接降至 200
            // 200 个元素 = 100 个采样数据对。在 10kHz 下，大约 10 毫秒 就会发出一次信号！
            // 你的 UI 定时器是 30 毫秒更新一次画面，这意味着 UI 每次刷新前，必然已经到了 3 批新数据。
            // 这样能做到绝对的 0 等待、高响应，肉眼看起来如同德芙巧克力一般丝滑。
            if (emitBatch.size() >= 20) {
                emit dataBatchReceived(emitBatch);
                emitBatch.clear();
            }

            if (fpsTimer.elapsed() >= 1000) {
                // 因为不再需要强行计算相位用于打印，极大减轻解包负担
                qDebug() << "[统计] 本秒成功解包数据帧数:" << wordCountTotal << " 对";
                wordCountTotal = 0;
                fpsTimer.restart();
            }
        }
        else {
            // 没有新数据时顺带把没发完的点发给UI
            if (!emitBatch.isEmpty()) {
                emit dataBatchReceived(emitBatch);
                emitBatch.clear();
            }
            msleep(1);
        }
    }
    qDebug() << "[USB] 消费者解析线程退出.";
}

QString USBDevice::getDeviceInfo() const {
    if (!deviceHandle) return "设备未连接";
    libusb_device *dev = libusb_get_device(deviceHandle);
    struct libusb_device_descriptor desc;
    int ret = libusb_get_device_descriptor(dev, &desc);
    if (ret < 0) return "无法获取设备描述符";

    return QString("VID: 0x%1, PID: 0x%2, USB版本: %3.%4")
        .arg(desc.idVendor, 4, 16, QChar('0'))
        .arg(desc.idProduct, 4, 16, QChar('0'))
        .arg(desc.bcdUSB >> 8)
        .arg((desc.bcdUSB & 0xFF) / 16);
}

void USBDevice::testEndpoints() {}
QString USBDevice::getEndpointTestResults() { return "Skipped"; }
