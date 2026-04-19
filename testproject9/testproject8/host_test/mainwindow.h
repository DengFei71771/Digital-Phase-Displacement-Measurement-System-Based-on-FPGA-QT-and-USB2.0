#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QTimer>
#include <QQueue>
#include <QScrollBar>
#include <QVector>
#include <QElapsedTimer>
#include "usbdevice.h"
#include "usb_diagnostic.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

QT_CHARTS_USE_NAMESPACE

    class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnConnect_clicked();
    void on_btnDisconnect_clicked();
    void on_btnStartReceive_clicked();
    void on_btnStopReceive_clicked();
    void on_btnClearData_clicked();
    void on_btnDiagnostic_clicked();
    void on_btnSaveData_clicked();
    void on_btnResetPosition_clicked();

    // 批量数据接收槽
    void onDataBatchReceived(const QVector<quint32> &dataBatch);

    void onDeviceError(const QString &error);
    void onDeviceStatusChanged(bool connected);
    void updateChart();
    void onScrollBarValueChanged(int value);
    void updateDataDisplay();
    void onChartPointClicked(const QPointF &point);

private:
    Ui::MainWindow *ui;
    USBDevice *usbDevice;
    USBDiagnostic *usbDiagnostic;

    QChart *chart;
    QChartView *chartView;
    QLineSeries *series;
    QValueAxis *axisX;
    QValueAxis *axisY;
    QScrollBar *chartScrollBar;

    QQueue<quint32> dataQueue;
    QVector<quint32> allDataPoints;
    qint64 dataCount;
    qint64 sampledDataCount;
    qint64 delayedSampleCount;
    int scrollPosition;
    bool isReceiving;
    bool isDelayPhase;
    QElapsedTimer sampleTimer;
    qint64 lastSampleTime;
    bool autoScaleEnabled;

    QElapsedTimer transferRateTimer;
    qint64 lastTransferTime;
    qint64 lastDataCountForRate;
    double currentTransferRate;
    double averageTransferRate;
    double maxTransferRate;
    qint64 totalTransferBytes;
    QVector<double> rateHistory;

    quint32 m_currentUsbValue; // 用于在线程间共享的最新数据值
    qint64 m_plotIndex;        // 绘图专用的 X 轴计数器 (0, 1, 2...)
    qint32 m_lastSlopeValue = 0;
    double m_resetPositionPhase = 0.0;
    bool m_hasResetReference = false;
    QElapsedTimer m_receiveActionTimer;
    qint64 m_lastReceiveActionMs = -100000;
    bool m_receiveActionInProgress = false;

    // --- 常量定义 ---
    static const int MAX_DISPLAY_POINTS = 2000;
    static const int UPDATE_INTERVAL = 16;
    static const int SAMPLE_INTERVAL = 0;
    static const int DELAY_SAMPLE_COUNT = 510;
    static const int AUTO_SCALE_THRESHOLD = 800;
    static const int RECEIVE_ACTION_DEBOUNCE_MS = 400;

    // 这里的 MAX_DATA_LIMIT 是导致第一个报错的原因，确保它在这里定义了
    static const int MAX_DATA_LIMIT = 1000000;

    QTimer *updateTimer;
    // QTimer *dataReadTimer; // 已删除

    void initUI();
    void initChart();
    void initConnections();

    void updateStatusBar(const QString &message);
    void enableControls(bool connected, bool receiving);
    void updateScrollBar();
    void saveDataToCSV(const QString &filename);
    void saveDataToExcel(const QString &filename);
    void checkDataLimit();
    bool shouldSampleData();
    void clearOldDataIfNeeded();
    void analyzeTrendAndLog();
    void updateAutoScale();
    void optimizeDisplayPoints();

    void initTransferRate();
    void updateTransferRate();
    void resetTransferRateStats();
    void updateTransferRateDisplay();
};
#endif // MAINWINDOW_H
