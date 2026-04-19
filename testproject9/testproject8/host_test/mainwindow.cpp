#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QTextCodec>
#include <QDateTime>
#include <QLabel>
#include <QStandardPaths>
#include <QSplitter>
#include <QSizePolicy>
#include <algorithm>
#include <cmath>

static QList<QPointF> g_plotBuffer;  // 用于在接收和绘图之间传递数据的轻量级缓存
static QQueue<double> s_playbackQueue; // 🎯 终极修复：平滑回放缓冲队列，彻底抹平 USB 的块状抖动
static int s_latestCycle = 0;
static double s_latestAngle = 0.0;
static double s_latestTotalPhase = 0.0;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , usbDevice(nullptr)
    , chart(nullptr)
    , chartView(nullptr)
    , series(nullptr)
    , axisX(nullptr)
    , axisY(nullptr)
    , chartScrollBar(nullptr)
    , dataCount(0)
    , sampledDataCount(0)
    , delayedSampleCount(0)
    , scrollPosition(0)
    , isReceiving(false)
    , isDelayPhase(false)
    , lastSampleTime(0)
    , autoScaleEnabled(false)
    , lastTransferTime(0)
    , lastDataCountForRate(0)
    , currentTransferRate(0.0)
    , averageTransferRate(0.0)
    , maxTransferRate(0.0)
    , totalTransferBytes(0)
    , updateTimer(nullptr)
{
    ui->setupUi(this);

    m_currentUsbValue = 0;
    m_plotIndex = 0;
    m_receiveActionTimer.start();

    initUI();
    initChart();

    usbDevice = new USBDevice(this);
    usbDiagnostic = new USBDiagnostic(this);

    initConnections();
    initTransferRate();

    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &MainWindow::updateChart);

    QTimer *displayUpdateTimer = new QTimer(this);
    connect(displayUpdateTimer, &QTimer::timeout, this, &MainWindow::updateDataDisplay);
    displayUpdateTimer->start(500);

    enableControls(false, false);
    updateStatusBar("就绪");
}

MainWindow::~MainWindow()
{
    if (usbDevice) {
        usbDevice->stopReceiving();
        usbDevice->closeDevice();
    }
    delete ui;
}

void MainWindow::initUI()
{
    setWindowTitle("CY7C68013A USB数据采集系统 - 高性能版");
    resize(1400, 900);
    setStyleSheet(
        "QGroupBox { "
        "   font-weight: bold; "
        "   border: 2px solid #3498db; "
        "   border-radius: 5px; "
        "   margin-top: 10px; "
        "   padding-top: 10px; "
        "} "
        "QGroupBox::title { "
        "   subcontrol-origin: margin; "
        "   subcontrol-position: top left; "
        "   padding: 0 5px; "
        "   color: #2c3e50; "
        "} "
        "QPushButton { "
        "   background-color: #3498db; "
        "   color: white; "
        "   border: none; "
        "   padding: 6px 12px; "
        "   border-radius: 3px; "
        "   font-weight: bold; "
        "} "
        "QPushButton:hover { "
        "   background-color: #2980b9; "
        "} "
        "QPushButton:pressed { "
        "   background-color: #21618c; "
        "} "
        "QPushButton:disabled { "
        "   background-color: #bdc3c7; "
        "} "
        );

    // 右侧信息区允许随窗口和分割条拉伸，避免固定窄列导致文字显示不全。
    if (ui->splitter) {
        ui->splitter->setStretchFactor(0, 3);
        ui->splitter->setStretchFactor(1, 2);
        ui->splitter->setCollapsible(0, false);
        ui->splitter->setCollapsible(1, false);
    }

    if (ui->groupBoxInfo) {
        ui->groupBoxInfo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    }
    if (ui->groupBoxTransferRate) {
        ui->groupBoxTransferRate->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    }
    if (ui->groupBoxLog) {
        ui->groupBoxLog->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }
    if (ui->textEditLog) {
        ui->textEditLog->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    // 右侧三个分组纵向占比：数据信息 : 传输速率 : 日志 = 2 : 2 : 6
    if (ui->verticalLayout_2) {
        ui->verticalLayout_2->setStretch(0, 2);
        ui->verticalLayout_2->setStretch(1, 2);
        ui->verticalLayout_2->setStretch(2, 6);
    }

    // 速率和统计文本宽度不足时自动换行，防止长文本被截断。
    if (ui->labelDataCount) ui->labelDataCount->setWordWrap(true);
    if (ui->labelCurrentValue) ui->labelCurrentValue->setWordWrap(true);
    if (ui->labelCurrentRate) ui->labelCurrentRate->setWordWrap(true);
    if (ui->labelAverageRate) ui->labelAverageRate->setWordWrap(true);
    if (ui->labelMaxRate) ui->labelMaxRate->setWordWrap(true);
    if (ui->labelTotalBytes) ui->labelTotalBytes->setWordWrap(true);
}

void MainWindow::initChart()
{
    chart = new QChart();
    // 🎯 恢复绝对值标题
    chart->setTitle("实时数据显示 (32位绝对总相位)");
    chart->setAnimationOptions(QChart::NoAnimation);

    series = new QLineSeries();
    series->setName("数据值");
    chart->addSeries(series);

    axisX = new QValueAxis();
    axisX->setTitleText("采样次数");
    axisX->setLabelFormat("%d");
    axisX->setRange(0, MAX_DISPLAY_POINTS);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    axisY = new QValueAxis();
    axisY->setTitleText("总相位累加值 (度)");
    axisY->setLabelFormat("%.2e"); // 大数值使用科学计数法

    // 🎯 直接初始化固定范围，与上版本一致
    axisY->setRange(-1600000000.0, 1600000000.0);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    series->setPointsVisible(false);
    chart->setAcceptHoverEvents(true);

    connect(series, &QLineSeries::clicked, this, &MainWindow::onChartPointClicked);

    chartScrollBar = new QScrollBar(Qt::Horizontal);
    chartScrollBar->setMinimum(0);
    chartScrollBar->setMaximum(0);
    chartScrollBar->setValue(0);
    chartScrollBar->setEnabled(false);

    chartScrollBar->setStyleSheet(
        "QScrollBar:horizontal { "
        "   height: 20px; "
        "   background: #ecf0f1; "
        "   border: 1px solid #bdc3c7; "
        "   border-radius: 5px; "
        "   margin: 0px; "
        "} "
        "QScrollBar::handle:horizontal { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #3498db, stop:1 #2980b9); "
        "   min-width: 40px; "
        "   border-radius: 4px; "
        "} "
        "QScrollBar::handle:horizontal:hover { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #5dade2, stop:1 #3498db); "
        "} "
        "QScrollBar::handle:horizontal:disabled { "
        "   background: #95a5a6; "
        "} "
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { "
        "   width: 0px; "
        "} "
        "QScrollBar:horizontal:disabled { "
        "   background: #d5dbdb; "
        "} "
        );

    connect(chartScrollBar, &QScrollBar::valueChanged, this, &MainWindow::onScrollBarValueChanged);

    QLabel *scrollLabel = new QLabel("图表滚动:");
    scrollLabel->setStyleSheet("font-weight: bold; color: #2c3e50;");

    QHBoxLayout *scrollLayout = new QHBoxLayout();
    scrollLayout->addWidget(scrollLabel);
    scrollLayout->addWidget(chartScrollBar);
    scrollLayout->setContentsMargins(5, 0, 5, 5);

    if (ui->chartContainer) {
        QVBoxLayout *layout = new QVBoxLayout(ui->chartContainer);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(5);
        layout->addWidget(chartView);
        layout->addLayout(scrollLayout);
    } else {
        qWarning() << "chartContainer 不存在！";
    }
}

void MainWindow::initConnections()
{
    connect(usbDevice, &USBDevice::dataBatchReceived, this, &MainWindow::onDataBatchReceived);
    connect(usbDevice, &USBDevice::errorOccurred, this, &MainWindow::onDeviceError);
    connect(usbDevice, &USBDevice::deviceStatusChanged, this, &MainWindow::onDeviceStatusChanged);
}

void MainWindow::on_btnConnect_clicked()
{
    uint16_t vid = 0x04B4;
    uint16_t pid = 0x1004;

    if (ui->lineEditVID && !ui->lineEditVID->text().isEmpty()) {
        bool ok;
        vid = ui->lineEditVID->text().toUInt(&ok, 16);
    }

    if (ui->lineEditPID && !ui->lineEditPID->text().isEmpty()) {
        bool ok;
        pid = ui->lineEditPID->text().toUInt(&ok, 16);
    }

    updateStatusBar("正在连接设备...");

    if (usbDevice->openDevice(vid, pid)) {
        QString info = usbDevice->getDeviceInfo();
        updateStatusBar("设备已连接: " + info);

        if (ui->textEditLog) {
            ui->textEditLog->append("✓ 设备连接成功");
            ui->textEditLog->append("  " + info);
            ui->textEditLog->append("正在测试端点配置...");
        }

        usbDevice->testEndpoints();
        QString testResults = usbDevice->getEndpointTestResults();
        if (ui->textEditLog) {
            ui->textEditLog->append(testResults);
        }

        enableControls(true, false);
    } else {
        updateStatusBar("设备连接失败");

        if (ui->textEditLog) {
            ui->textEditLog->append("✗ 设备连接失败");
            ui->textEditLog->append("  请检查设备是否已插入，驱动是否正确安装");
        }

        QMessageBox::warning(this, "连接失败",
                             "无法连接到USB设备。\n\n"
                             "请确认：\n"
                             "1. 设备已正确连接到电脑\n"
                             "2. 驱动程序已正确安装\n"
                             "3. VID和PID设置正确");
    }
}

void MainWindow::on_btnDisconnect_clicked()
{
    if (usbDevice->isOpen()) {
        usbDevice->stopReceiving();
        usbDevice->closeDevice();

        updateStatusBar("设备已断开");

        if (ui->textEditLog) {
            ui->textEditLog->append("设备已断开连接");
        }

        enableControls(false, false);
    }
}

void MainWindow::on_btnStartReceive_clicked()
{
    if (m_receiveActionInProgress || isReceiving) return;
    qint64 nowMs = m_receiveActionTimer.elapsed();
    if (nowMs - m_lastReceiveActionMs < RECEIVE_ACTION_DEBOUNCE_MS) {
        updateStatusBar("操作过快，请稍后再试");
        return;
    }

    if (!usbDevice->isOpen()) return;

    m_receiveActionInProgress = true;
    m_lastReceiveActionMs = nowMs;

    dataQueue.clear();
    allDataPoints.clear();
    allDataPoints.reserve(MAX_DATA_LIMIT);

    g_plotBuffer.clear();
    s_playbackQueue.clear(); // 🎯 清空回放队列

    // 🎯 重要复位：保证每次画图都从坐标系最左边重新开始
    m_plotIndex = 0;

    s_latestCycle = 0;
    s_latestAngle = 0.0;
    s_latestTotalPhase = 0.0;

    dataCount = 0;
    sampledDataCount = 0;
    delayedSampleCount = 0;
    series->clear();
    isReceiving = true;
    isDelayPhase = true;

    if (chartScrollBar) {
        chartScrollBar->setEnabled(false);
    }

    resetTransferRateStats();

    usbDevice->startReceiving();

    // 🎯 画笔刷新率水龙头 (16ms = 60 FPS 极速电竞级刷新率！)
    updateTimer->start(16);

    updateStatusBar("正在接收数据...");
    enableControls(true, true);
    m_receiveActionInProgress = false;
}

void MainWindow::on_btnStopReceive_clicked()
{
    if (m_receiveActionInProgress || !isReceiving) return;
    qint64 nowMs = m_receiveActionTimer.elapsed();
    if (nowMs - m_lastReceiveActionMs < RECEIVE_ACTION_DEBOUNCE_MS) {
        updateStatusBar("操作过快，请稍后再试");
        return;
    }

    m_receiveActionInProgress = true;
    m_lastReceiveActionMs = nowMs;

    usbDevice->stopReceiving();
    updateTimer->stop();
    isReceiving = false;

    // 🎯 修复1：停止时不更新滚动条，避免触发历史 raw 数据错误重绘导致的“蓝砖屏”
    if (chartScrollBar) {
        chartScrollBar->setEnabled(false);
    }

    updateStatusBar(QString("接收停止"));

    analyzeTrendAndLog();
    enableControls(true, false);
    m_receiveActionInProgress = false;
}

void MainWindow::on_btnClearData_clicked()
{
    dataQueue.clear();
    allDataPoints.clear();
    g_plotBuffer.clear();
    s_playbackQueue.clear(); // 🎯 清空回放队列

    m_plotIndex = 0; // 重置画笔位置
    dataCount = 0;
    sampledDataCount = 0;
    series->clear();

    resetTransferRateStats();

    if (ui->textEditLog) ui->textEditLog->clear();

    if (ui->labelDataCount) {
        ui->labelDataCount->setText("接收: 0 | 保存: 0 / " + QString::number(MAX_DATA_LIMIT));
    }

    m_resetPositionPhase = 0.0;
    m_hasResetReference = false;
    if (ui->labelResetPositionValue) {
        ui->labelResetPositionValue->setText("0.000°");
    }
    if (ui->labelDisplacementValue) {
        ui->labelDisplacementValue->setText("0.00mm");
    }
}

void MainWindow::on_btnDiagnostic_clicked()
{
    uint16_t vid = 0x04B4;
    uint16_t pid = 0x1004;

    if (ui->lineEditVID && !ui->lineEditVID->text().isEmpty()) {
        bool ok;
        vid = ui->lineEditVID->text().toUInt(&ok, 16);
    }

    if (ui->lineEditPID && !ui->lineEditPID->text().isEmpty()) {
        bool ok;
        pid = ui->lineEditPID->text().toUInt(&ok, 16);
    }

    updateStatusBar("正在执行USB设备诊断...");

    QString diagnosticResult = usbDiagnostic->performDiagnostic(vid, pid);

    if (ui->textEditLog) {
        ui->textEditLog->clear();
        ui->textEditLog->append("=== USB设备诊断报告 ===");
        ui->textEditLog->append(diagnosticResult);
        ui->textEditLog->append("\n=== 诊断完成 ===");
    }

    updateStatusBar("USB设备诊断完成");

    QMessageBox msgBox;
    msgBox.setWindowTitle("USB设备诊断结果");
    msgBox.setText("诊断完成，详细信息请查看日志区域。");
    msgBox.setDetailedText(diagnosticResult);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.exec();
}

void MainWindow::onDataBatchReceived(const QVector<quint32> &dataBatch)
{
    if (!isReceiving || dataBatch.isEmpty()) return;

    static int printCount = 0;

    for (int i = 0; i < dataBatch.size() - 1; i += 2) {
        quint32 w1 = dataBatch[i];
        quint32 w2 = dataBatch[i+1];

        // 依然保存所有物理数据，不丢任何一帧用于 CSV
        if (allDataPoints.size() < MAX_DATA_LIMIT) {
            allDataPoints.append(w1);
            allDataPoints.append(w2);
        }

        uint8_t h1 = (w1 >> 24) & 0xFF;
        uint8_t h2 = (w2 >> 24) & 0xFF;

        if (h1 == 0xA5 && h2 == 0x5A) {
            dataCount++;

            int32_t payload_cycle = w1 & 0x00FFFFFF;
            if (payload_cycle & 0x00800000) payload_cycle |= 0xFF000000;
            s_latestCycle = payload_cycle;

            int32_t angle_raw = w2 & 0x00FFFFFF;
            s_latestAngle = angle_raw / 1000.0;

            s_latestTotalPhase = s_latestCycle * 360.0 + s_latestAngle;

            // 🎯 将每一帧解算出的真实相位，压入平滑回放池排队
            s_playbackQueue.enqueue(s_latestTotalPhase);

            if (printCount < 50) {
                QString logMsg = QString("[数据解包 %1] 原始角度码: %2 | 圈数: %3 | 角度: %4° | 总相位: %5°")
                                     .arg(printCount)
                                     .arg(angle_raw)
                                     .arg(s_latestCycle)
                                     .arg(s_latestAngle, 0, 'f', 3)
                                     .arg(s_latestTotalPhase, 0, 'f', 3);

                qDebug() << logMsg;
                if (ui->textEditLog) ui->textEditLog->append(logMsg);
                printCount++;
            }
        }
    }

    // 更新界面上的保存数显示 (两个 32 位数为一对完整数据)
    sampledDataCount = allDataPoints.size() / 2;
}

void MainWindow::onDeviceError(const QString &error)
{
    updateStatusBar("错误: " + error);
    if (ui->textEditLog) ui->textEditLog->append("✗ 错误: " + error);
}

void MainWindow::onDeviceStatusChanged(bool connected)
{
    if (!connected) {
        enableControls(false, false);
        updateStatusBar("设备已断开");
        if (ui->textEditLog) ui->textEditLog->append("设备连接已断开");
    }
}

void MainWindow::updateChart()
{
    if (!isReceiving || !series) return;

    // 🎯 修复 3：已经移除了此处高频重写 ui->labelCurrentValue 的代码！
    // 专注于纯粹的高频画图逻辑，降低 UI 线程负担

    // 🎯🎯🎯 终极丝滑奥义：连续平滑回放机制 🎯🎯🎯
    // 10kHz 频率下，16ms 内会物理产生约 160 个数据点。
    int pointsToProcess = 166;

    // 防拥堵自适应加速：如果 UI 卡顿导致缓冲池积压，稍微加快消费速度补上进度
    if (s_playbackQueue.size() > 2000) {
        pointsToProcess = s_playbackQueue.size() / 4;
    }
    pointsToProcess = qMin(pointsToProcess, (int)s_playbackQueue.size());

    if (pointsToProcess > 0) {
        // 降采样控制：这就是你所说的“每 10 个数据绘一次点”
        const int DECIMATION_FACTOR = 100;
        static int decimationCounter = 0;

        for (int i = 0; i < pointsToProcess; ++i) {
            double phase = s_playbackQueue.dequeue();
            decimationCounter++;

            // 每次攒够了 10 个点，就往画布上推入 1 个像素！
            if (decimationCounter >= DECIMATION_FACTOR) {
                decimationCounter = 0;
                g_plotBuffer.append(QPointF(m_plotIndex, phase));
                m_plotIndex++; // 画笔坚实地向右推进 1 步
            }
        }
    }

    if (g_plotBuffer.isEmpty()) return;

    const int VIEW_WINDOW_SIZE = 2000;

    // 保持轻量级缓存的大小
    while (g_plotBuffer.size() > VIEW_WINDOW_SIZE) {
        g_plotBuffer.removeFirst();
    }

    // 用处理完毕的连续序列替换图表
    series->replace(g_plotBuffer);

    // --- 坐标轴更新逻辑 ---
    qreal maxX = g_plotBuffer.last().x();

    // 实现完美的心电图固定画布平滑推移效果
    if (maxX <= VIEW_WINDOW_SIZE) {
        axisX->setRange(0, VIEW_WINDOW_SIZE);
    } else {
        axisX->setRange(maxX - VIEW_WINDOW_SIZE, maxX);
    }

    // 🎯 修复2：坚决不自适应，恢复为和老版本一样的固定巨幅量程！
    axisY->setRange(-1600000000.0, 1600000000.0);
    axisY->setLabelFormat("%.2e");

    if (chartView) {
        chartView->viewport()->update();
    }
}

void MainWindow::updateStatusBar(const QString &message)
{
    if (ui->statusbar) ui->statusbar->showMessage(message);
}

void MainWindow::enableControls(bool connected, bool receiving)
{
    if (ui->btnConnect) ui->btnConnect->setEnabled(!connected);
    if (ui->btnDisconnect) ui->btnDisconnect->setEnabled(connected);
    if (ui->btnStartReceive) ui->btnStartReceive->setEnabled(connected && !receiving);
    if (ui->btnStopReceive) ui->btnStopReceive->setEnabled(connected && receiving);
    if (ui->btnClearData) ui->btnClearData->setEnabled(!receiving);
    if (ui->lineEditVID) ui->lineEditVID->setEnabled(!connected);
    if (ui->lineEditPID) ui->lineEditPID->setEnabled(!connected);
    if (ui->btnSaveData) ui->btnSaveData->setEnabled(!receiving && dataCount > 0);
}

void MainWindow::on_btnSaveData_clicked()
{
    if (allDataPoints.isEmpty()) {
        QMessageBox::warning(this, "警告", "没有数据可保存");
        return;
    }

    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString defaultFileName = defaultPath + "/usb_data_" + timestamp + ".csv";

    QString fileName = QFileDialog::getSaveFileName(
        this,
        "保存数据",
        defaultFileName,
        "CSV文件 (*.csv);;所有文件 (*.*)"
        );

    if (fileName.isEmpty()) return;

    saveDataToCSV(fileName);
}

void MainWindow::on_btnResetPosition_clicked()
{
    // 锁存复位时刻的总相位
    m_resetPositionPhase = s_latestTotalPhase;
    m_hasResetReference = true;

    if (ui->labelResetPositionValue) {
        ui->labelResetPositionValue->setText(QString("%1°").arg(m_resetPositionPhase, 0, 'f', 3));
    }
    if (ui->labelDisplacementValue) {
        ui->labelDisplacementValue->setText("0.000000mm");
    }

    if (ui->textEditLog) {
        ui->textEditLog->append(QString("复位位置已设置为: %1°")
                                    .arg(m_resetPositionPhase, 0, 'f', 3));
    }
}

void MainWindow::saveDataToCSV(const QString &filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "错误", "无法创建文件: " + filename);
        return;
    }

    QTextCodec *codec = QTextCodec::codecForName("GBK");
    if (!codec) codec = QTextCodec::codecForName("System");

    QString csvContent;
    csvContent += "序号,十六进制值,十进制值,时间戳\n";

    QDateTime startTime = QDateTime::currentDateTime().addSecs(-allDataPoints.size());
    for (int i = 0; i < allDataPoints.size(); ++i) {
        quint32 value = allDataPoints[i];
        QString hexValue = QString("0x%1").arg(value, 8, 16, QChar('0')).toUpper();
        QString timestamp = startTime.addSecs(i).toString("yyyy-MM-dd HH:mm:ss");

        csvContent += QString("%1,%2,%3,%4\n")
                          .arg(i + 1)
                          .arg(hexValue)
                          .arg(value)
                          .arg(timestamp);
    }

    QByteArray encodedData = codec->fromUnicode(csvContent);
    file.write(encodedData);
    file.close();

    updateStatusBar(QString("数据已保存: %1 (%2个数据点)").arg(filename).arg(allDataPoints.size()));

    if (ui->textEditLog) {
        ui->textEditLog->append("✓ 数据已保存到文件:");
        ui->textEditLog->append("  " + filename);
        ui->textEditLog->append("  共保存 " + QString::number(allDataPoints.size()) + " 个数据点");
        ui->textEditLog->append("  编码: GBK（Excel直接打开）");
    }

    QMessageBox::information(this, "保存成功",
                             QString("数据已成功保存!\n\n文件: %1\n数据点: %2\n编码: GBK\n\n提示: 直接双击用Excel打开即可")
                                 .arg(filename)
                                 .arg(allDataPoints.size()));
}

void MainWindow::saveDataToExcel(const QString &filename) { saveDataToCSV(filename); }

void MainWindow::updateScrollBar()
{
    // 历史数据滚动功能已禁用，确保停止时画面完美定格
    if (chartScrollBar) {
        chartScrollBar->setEnabled(false);
    }
}

void MainWindow::onScrollBarValueChanged(int value)
{
    Q_UNUSED(value);

    // 🎯 历史回放绘图逻辑已完全废弃
    // 当前 allDataPoints 存储的是未经解算的原始二进制双字(w1, w2)以供保存CSV
    // 强行把这些几十亿的原始二进制画上图表会导致Y轴暴走变成“蓝色实心砖块”
}

void MainWindow::updateDataDisplay()
{
    if (!ui) return;

    if (ui->labelDataCount) {
        // 🎯 修复 2：修改用词，将“保存”改为“缓存”，消除“自动保存到硬盘”的误解
        ui->labelDataCount->setText(QString("接收(帧): %1 | 缓存(帧): %2 | 内存点数: %3")
                                        .arg(dataCount)
                                        .arg(sampledDataCount)
                                        .arg(allDataPoints.size()));
    }

    if (ui->labelCurrentValue) {
        // 🎯 核心修复点：将 N/θ/总相位的刷新逻辑移至此处！
        // 保证文本更新完全跟从 500ms 的稳重节奏，不再闪瞎眼！
        ui->labelCurrentValue->setText(QString("N: %1 | θ: %2° | 总相位: %3°")
                                           .arg(s_latestCycle)
                                           .arg(s_latestAngle, 0, 'f', 3)
                                           .arg(s_latestTotalPhase, 0, 'f', 3));
    }

    if (!m_hasResetReference) {
        if (ui->labelResetPositionValue) {
            ui->labelResetPositionValue->setText("0.000°");
        }
        if (ui->labelDisplacementValue) {
            ui->labelDisplacementValue->setText("0.00mm");
        }
    } else {
        // 位移(mm) = (总相位 - 复位位置) * 633 / 720 * 10^-6
        const double displacementMm = (s_latestTotalPhase - m_resetPositionPhase) * 633.0 / 720.0 * 1e-6;
        if (ui->labelResetPositionValue) {
            ui->labelResetPositionValue->setText(QString("%1°").arg(m_resetPositionPhase, 0, 'f', 3));
        }
        if (ui->labelDisplacementValue) {
            ui->labelDisplacementValue->setText(QString("%1mm").arg(displacementMm, 0, 'f', 6));
        }
    }

    updateTransferRateDisplay();
}

void MainWindow::checkDataLimit() {}
bool MainWindow::shouldSampleData() { return false; }
void MainWindow::clearOldDataIfNeeded() {}

void MainWindow::onChartPointClicked(const QPointF &point)
{
    if (!ui || !ui->textEditLog) return;

    int index = static_cast<int>(point.x());
    quint32 value = static_cast<quint32>(point.y());

    int actualIndex = index;
    if (!isReceiving && chartScrollBar && chartScrollBar->isEnabled()) {
        actualIndex = scrollPosition + index;
    }

    QString hexValue = QString("0x%1").arg(value, 8, 16, QChar('0')).toUpper();
    QString binValue = QString::number(value, 2).rightJustified(32, '0');

    ui->textEditLog->append("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    ui->textEditLog->append(QString("📍 数据点 #%1 详细信息：").arg(actualIndex));
    ui->textEditLog->append(QString("   十进制: %1").arg(value));
    ui->textEditLog->append(QString("   十六进制: %1").arg(hexValue));
    ui->textEditLog->append(QString("   二进制: %1").arg(binValue));

    if (actualIndex > 0 && actualIndex < allDataPoints.size()) {
        quint32 prevValue = allDataPoints[actualIndex - 1];
        qint64 change = static_cast<qint64>(value) - static_cast<qint64>(prevValue);
        double changePercent = (prevValue != 0) ? (change * 100.0 / prevValue) : 0;

        ui->textEditLog->append(QString("   与前一点变化: %1 (%2%3%)")
                                    .arg(change)
                                    .arg(changePercent >= 0 ? "+" : "")
                                    .arg(changePercent, 0, 'f', 2));
    }
    ui->textEditLog->append("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
}

void MainWindow::analyzeTrendAndLog()
{
    if (!ui || !ui->textEditLog) return;

    if (allDataPoints.isEmpty()) {
        ui->textEditLog->append("⚠ 没有数据，无法进行趋势分析");
        return;
    }
    ui->textEditLog->append("✅ 接收结束并保存内存数据结构...");
}

void MainWindow::updateAutoScale() {}
void MainWindow::optimizeDisplayPoints() {}

void MainWindow::initTransferRate()
{
    transferRateTimer.start();
    lastTransferTime = 0;
    lastDataCountForRate = 0;
    currentTransferRate = 0.0;
    averageTransferRate = 0.0;
    maxTransferRate = 0.0;
    totalTransferBytes = 0;
    rateHistory.clear();

    QTimer *rateTimer = new QTimer(this);
    connect(rateTimer, &QTimer::timeout, this, &MainWindow::updateTransferRate);
    rateTimer->start(1000);
}

void MainWindow::updateTransferRate()
{
    if (!isReceiving) return;

    qint64 currentTime = transferRateTimer.elapsed();
    qint64 timeDiff = currentTime - lastTransferTime;
    qint64 dataDiff = dataCount - lastDataCountForRate;

    if (timeDiff <= 0) timeDiff = 1;
    currentTransferRate = (double)dataDiff * 1000.0 / timeDiff;

    if (currentTransferRate > maxTransferRate) maxTransferRate = currentTransferRate;
    rateHistory.append(currentTransferRate);
    if (rateHistory.size() > 60) rateHistory.removeFirst();

    if (!rateHistory.isEmpty()) {
        double sum = 0.0;
        for (double rate : rateHistory) sum += rate;
        averageTransferRate = sum / rateHistory.size();
    }

    totalTransferBytes = dataCount * 4;
    updateTransferRateDisplay();

    lastTransferTime = currentTime;
    lastDataCountForRate = dataCount;
}

void MainWindow::resetTransferRateStats()
{
    transferRateTimer.restart();
    lastTransferTime = 0;
    lastDataCountForRate = 0;
    currentTransferRate = 0.0;
    averageTransferRate = 0.0;
    maxTransferRate = 0.0;
    totalTransferBytes = 0;
    rateHistory.clear();
    updateTransferRateDisplay();
}

void MainWindow::updateTransferRateDisplay()
{
    if (!ui) return;

    const double BYTES_PER_MB = 1024.0 * 1024.0;
    const double BYTES_PER_POINT = 4.0;

    double currentMBs = (currentTransferRate * BYTES_PER_POINT) / BYTES_PER_MB;
    QString currentRateText = QString("当前速率: %1 数据/秒 (%2 MB/s)")
                                  .arg(QString::number(currentTransferRate, 'f', 0))
                                  .arg(QString::number(currentMBs, 'f', 2));

    double avgMBs = (averageTransferRate * BYTES_PER_POINT) / BYTES_PER_MB;
    QString averageRateText = QString("平均速率: %1 数据/秒 (%2 MB/s)")
                                  .arg(QString::number(averageTransferRate, 'f', 0))
                                  .arg(QString::number(avgMBs, 'f', 2));

    double maxMBs = (maxTransferRate * BYTES_PER_POINT) / BYTES_PER_MB;
    QString maxRateText = QString("最大速率: %1 数据/秒 (%2 MB/s)")
                              .arg(QString::number(maxTransferRate, 'f', 0))
                              .arg(QString::number(maxMBs, 'f', 2));

    QString totalBytesText;
    double totalMB = totalTransferBytes / BYTES_PER_MB;

    if (totalMB < 1024) {
        totalBytesText = QString("总传输: %1 MB").arg(QString::number(totalMB, 'f', 2));
    } else {
        double totalGB = totalMB / 1024.0;
        totalBytesText = QString("总传输: %1 GB").arg(QString::number(totalGB, 'f', 2));
    }

    if (ui->labelCurrentRate) ui->labelCurrentRate->setText(currentRateText);
    if (ui->labelAverageRate) ui->labelAverageRate->setText(averageRateText);
    if (ui->labelMaxRate) ui->labelMaxRate->setText(maxRateText);
    if (ui->labelTotalBytes) ui->labelTotalBytes->setText(totalBytesText);
}
