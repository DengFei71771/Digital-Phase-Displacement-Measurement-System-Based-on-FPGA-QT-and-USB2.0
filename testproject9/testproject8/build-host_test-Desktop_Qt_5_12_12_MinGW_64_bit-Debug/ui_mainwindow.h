/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBoxDevice;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEditVID;
    QLabel *label_2;
    QLineEdit *lineEditPID;
    QPushButton *btnConnect;
    QPushButton *btnDisconnect;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnStartReceive;
    QPushButton *btnStopReceive;
    QPushButton *btnClearData;
    QPushButton *btnDiagnostic;
    QPushButton *btnSaveData;
    QSplitter *splitter;
    QWidget *chartContainer;
    QWidget *layoutWidget;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBoxInfo;
    QVBoxLayout *verticalLayout_3;
    QLabel *labelDataCount;
    QLabel *labelCurrentValue;
    QHBoxLayout *horizontalLayoutResetInfo;
    QPushButton *btnResetPosition;
    QLabel *labelResetPositionText;
    QLabel *labelResetPositionValue;
    QLabel *labelResetSeparator;
    QLabel *labelDisplacementText;
    QLabel *labelDisplacementValue;
    QSpacerItem *horizontalSpacerResetInfo;
    QGroupBox *groupBoxTransferRate;
    QVBoxLayout *verticalLayout_5;
    QLabel *labelCurrentRate;
    QLabel *labelAverageRate;
    QLabel *labelMaxRate;
    QLabel *labelTotalBytes;
    QGroupBox *groupBoxLog;
    QVBoxLayout *verticalLayout_4;
    QTextEdit *textEditLog;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1400, 900);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        groupBoxDevice = new QGroupBox(centralwidget);
        groupBoxDevice->setObjectName(QString::fromUtf8("groupBoxDevice"));
        groupBoxDevice->setMaximumSize(QSize(16777215, 80));
        horizontalLayout = new QHBoxLayout(groupBoxDevice);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(groupBoxDevice);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEditVID = new QLineEdit(groupBoxDevice);
        lineEditVID->setObjectName(QString::fromUtf8("lineEditVID"));
        lineEditVID->setMaximumSize(QSize(80, 16777215));

        horizontalLayout->addWidget(lineEditVID);

        label_2 = new QLabel(groupBoxDevice);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);

        lineEditPID = new QLineEdit(groupBoxDevice);
        lineEditPID->setObjectName(QString::fromUtf8("lineEditPID"));
        lineEditPID->setMaximumSize(QSize(80, 16777215));

        horizontalLayout->addWidget(lineEditPID);

        btnConnect = new QPushButton(groupBoxDevice);
        btnConnect->setObjectName(QString::fromUtf8("btnConnect"));

        horizontalLayout->addWidget(btnConnect);

        btnDisconnect = new QPushButton(groupBoxDevice);
        btnDisconnect->setObjectName(QString::fromUtf8("btnDisconnect"));

        horizontalLayout->addWidget(btnDisconnect);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnStartReceive = new QPushButton(groupBoxDevice);
        btnStartReceive->setObjectName(QString::fromUtf8("btnStartReceive"));

        horizontalLayout->addWidget(btnStartReceive);

        btnStopReceive = new QPushButton(groupBoxDevice);
        btnStopReceive->setObjectName(QString::fromUtf8("btnStopReceive"));

        horizontalLayout->addWidget(btnStopReceive);

        btnClearData = new QPushButton(groupBoxDevice);
        btnClearData->setObjectName(QString::fromUtf8("btnClearData"));

        horizontalLayout->addWidget(btnClearData);

        btnDiagnostic = new QPushButton(groupBoxDevice);
        btnDiagnostic->setObjectName(QString::fromUtf8("btnDiagnostic"));

        horizontalLayout->addWidget(btnDiagnostic);

        btnSaveData = new QPushButton(groupBoxDevice);
        btnSaveData->setObjectName(QString::fromUtf8("btnSaveData"));

        horizontalLayout->addWidget(btnSaveData);


        verticalLayout->addWidget(groupBoxDevice);

        splitter = new QSplitter(centralwidget);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        chartContainer = new QWidget(splitter);
        chartContainer->setObjectName(QString::fromUtf8("chartContainer"));
        chartContainer->setMinimumSize(QSize(800, 500));
        splitter->addWidget(chartContainer);
        layoutWidget = new QWidget(splitter);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        verticalLayout_2 = new QVBoxLayout(layoutWidget);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        groupBoxInfo = new QGroupBox(layoutWidget);
        groupBoxInfo->setObjectName(QString::fromUtf8("groupBoxInfo"));
        groupBoxInfo->setMinimumSize(QSize(320, 0));
        groupBoxInfo->setMaximumSize(QSize(16777215, 220));
        verticalLayout_3 = new QVBoxLayout(groupBoxInfo);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        labelDataCount = new QLabel(groupBoxInfo);
        labelDataCount->setObjectName(QString::fromUtf8("labelDataCount"));
        QFont font;
        font.setPointSize(11);
        font.setBold(true);
        font.setWeight(75);
        labelDataCount->setFont(font);
        labelDataCount->setWordWrap(true);

        verticalLayout_3->addWidget(labelDataCount);

        labelCurrentValue = new QLabel(groupBoxInfo);
        labelCurrentValue->setObjectName(QString::fromUtf8("labelCurrentValue"));
        QFont font1;
        font1.setPointSize(11);
        labelCurrentValue->setFont(font1);
        labelCurrentValue->setWordWrap(true);

        verticalLayout_3->addWidget(labelCurrentValue);

        horizontalLayoutResetInfo = new QHBoxLayout();
        horizontalLayoutResetInfo->setObjectName(QString::fromUtf8("horizontalLayoutResetInfo"));
        btnResetPosition = new QPushButton(groupBoxInfo);
        btnResetPosition->setObjectName(QString::fromUtf8("btnResetPosition"));
        btnResetPosition->setMinimumSize(QSize(70, 0));
        btnResetPosition->setMaximumSize(QSize(90, 16777215));

        horizontalLayoutResetInfo->addWidget(btnResetPosition);

        labelResetPositionText = new QLabel(groupBoxInfo);
        labelResetPositionText->setObjectName(QString::fromUtf8("labelResetPositionText"));
        labelResetPositionText->setFont(font1);

        horizontalLayoutResetInfo->addWidget(labelResetPositionText);

        labelResetPositionValue = new QLabel(groupBoxInfo);
        labelResetPositionValue->setObjectName(QString::fromUtf8("labelResetPositionValue"));
        labelResetPositionValue->setFont(font1);

        horizontalLayoutResetInfo->addWidget(labelResetPositionValue);

        labelResetSeparator = new QLabel(groupBoxInfo);
        labelResetSeparator->setObjectName(QString::fromUtf8("labelResetSeparator"));
        labelResetSeparator->setFont(font1);

        horizontalLayoutResetInfo->addWidget(labelResetSeparator);

        labelDisplacementText = new QLabel(groupBoxInfo);
        labelDisplacementText->setObjectName(QString::fromUtf8("labelDisplacementText"));
        labelDisplacementText->setFont(font1);

        horizontalLayoutResetInfo->addWidget(labelDisplacementText);

        labelDisplacementValue = new QLabel(groupBoxInfo);
        labelDisplacementValue->setObjectName(QString::fromUtf8("labelDisplacementValue"));
        labelDisplacementValue->setFont(font1);

        horizontalLayoutResetInfo->addWidget(labelDisplacementValue);

        horizontalSpacerResetInfo = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayoutResetInfo->addItem(horizontalSpacerResetInfo);


        verticalLayout_3->addLayout(horizontalLayoutResetInfo);


        verticalLayout_2->addWidget(groupBoxInfo);

        groupBoxTransferRate = new QGroupBox(layoutWidget);
        groupBoxTransferRate->setObjectName(QString::fromUtf8("groupBoxTransferRate"));
        groupBoxTransferRate->setMinimumSize(QSize(320, 0));
        groupBoxTransferRate->setMaximumSize(QSize(16777215, 260));
        verticalLayout_5 = new QVBoxLayout(groupBoxTransferRate);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        labelCurrentRate = new QLabel(groupBoxTransferRate);
        labelCurrentRate->setObjectName(QString::fromUtf8("labelCurrentRate"));
        QFont font2;
        font2.setPointSize(10);
        font2.setBold(true);
        font2.setWeight(75);
        labelCurrentRate->setFont(font2);
        labelCurrentRate->setWordWrap(true);

        verticalLayout_5->addWidget(labelCurrentRate);

        labelAverageRate = new QLabel(groupBoxTransferRate);
        labelAverageRate->setObjectName(QString::fromUtf8("labelAverageRate"));
        QFont font3;
        font3.setPointSize(9);
        labelAverageRate->setFont(font3);
        labelAverageRate->setWordWrap(true);

        verticalLayout_5->addWidget(labelAverageRate);

        labelMaxRate = new QLabel(groupBoxTransferRate);
        labelMaxRate->setObjectName(QString::fromUtf8("labelMaxRate"));
        labelMaxRate->setFont(font3);
        labelMaxRate->setWordWrap(true);

        verticalLayout_5->addWidget(labelMaxRate);

        labelTotalBytes = new QLabel(groupBoxTransferRate);
        labelTotalBytes->setObjectName(QString::fromUtf8("labelTotalBytes"));
        labelTotalBytes->setFont(font3);
        labelTotalBytes->setWordWrap(true);

        verticalLayout_5->addWidget(labelTotalBytes);


        verticalLayout_2->addWidget(groupBoxTransferRate);

        groupBoxLog = new QGroupBox(layoutWidget);
        groupBoxLog->setObjectName(QString::fromUtf8("groupBoxLog"));
        groupBoxLog->setMinimumSize(QSize(320, 400));
        groupBoxLog->setMaximumSize(QSize(16777215, 16777215));
        verticalLayout_4 = new QVBoxLayout(groupBoxLog);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        textEditLog = new QTextEdit(groupBoxLog);
        textEditLog->setObjectName(QString::fromUtf8("textEditLog"));
        textEditLog->setFont(font3);
        textEditLog->setReadOnly(true);

        verticalLayout_4->addWidget(textEditLog);


        verticalLayout_2->addWidget(groupBoxLog);

        splitter->addWidget(layoutWidget);

        verticalLayout->addWidget(splitter);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1200, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "CY7C68013A USB\346\225\260\346\215\256\351\207\207\351\233\206\347\263\273\347\273\237", nullptr));
        groupBoxDevice->setTitle(QApplication::translate("MainWindow", "\350\256\276\345\244\207\346\216\247\345\210\266", nullptr));
        label->setText(QApplication::translate("MainWindow", "VID:", nullptr));
        lineEditVID->setText(QApplication::translate("MainWindow", "04B4", nullptr));
        lineEditVID->setPlaceholderText(QApplication::translate("MainWindow", "04B4", nullptr));
        label_2->setText(QApplication::translate("MainWindow", "PID:", nullptr));
        lineEditPID->setText(QApplication::translate("MainWindow", "1004", nullptr));
        lineEditPID->setPlaceholderText(QApplication::translate("MainWindow", "1004", nullptr));
        btnConnect->setText(QApplication::translate("MainWindow", "\350\277\236\346\216\245\350\256\276\345\244\207", nullptr));
        btnDisconnect->setText(QApplication::translate("MainWindow", "\346\226\255\345\274\200\350\277\236\346\216\245", nullptr));
        btnStartReceive->setText(QApplication::translate("MainWindow", "\345\274\200\345\247\213\346\216\245\346\224\266", nullptr));
        btnStopReceive->setText(QApplication::translate("MainWindow", "\345\201\234\346\255\242\346\216\245\346\224\266", nullptr));
        btnClearData->setText(QApplication::translate("MainWindow", "\346\270\205\347\251\272\346\225\260\346\215\256", nullptr));
        btnDiagnostic->setText(QApplication::translate("MainWindow", "\350\256\276\345\244\207\350\257\212\346\226\255", nullptr));
#ifndef QT_NO_TOOLTIP
        btnDiagnostic->setToolTip(QApplication::translate("MainWindow", "\346\211\247\350\241\214USB\350\256\276\345\244\207\350\257\212\346\226\255\357\274\214\346\243\200\346\237\245\350\277\236\346\216\245\347\212\266\346\200\201\345\222\214\351\205\215\347\275\256", nullptr));
#endif // QT_NO_TOOLTIP
        btnSaveData->setText(QApplication::translate("MainWindow", "\344\277\235\345\255\230\346\225\260\346\215\256", nullptr));
#ifndef QT_NO_TOOLTIP
        btnSaveData->setToolTip(QApplication::translate("MainWindow", "\344\277\235\345\255\230\346\216\245\346\224\266\347\232\204\346\225\260\346\215\256\344\270\272CSV\346\210\226Excel\346\226\207\344\273\266", nullptr));
#endif // QT_NO_TOOLTIP
        groupBoxInfo->setTitle(QApplication::translate("MainWindow", "\346\225\260\346\215\256\344\277\241\346\201\257", nullptr));
        labelDataCount->setText(QApplication::translate("MainWindow", "\346\216\245\346\224\266: 0 | \344\277\235\345\255\230: 0 / 5000", nullptr));
        labelCurrentValue->setText(QApplication::translate("MainWindow", "\345\275\223\345\211\215\345\200\274: 0x00000000 (0)", nullptr));
        btnResetPosition->setText(QApplication::translate("MainWindow", "\345\244\215\344\275\215", nullptr));
        labelResetPositionText->setText(QApplication::translate("MainWindow", "\345\244\215\344\275\215\344\275\215\347\275\256\357\274\232", nullptr));
        labelResetPositionValue->setText(QApplication::translate("MainWindow", "0.000\302\260", nullptr));
        labelResetSeparator->setText(QApplication::translate("MainWindow", "|", nullptr));
        labelDisplacementText->setText(QApplication::translate("MainWindow", "\344\275\215\347\247\273\357\274\232", nullptr));
        labelDisplacementValue->setText(QApplication::translate("MainWindow", "0.00mm", nullptr));
        groupBoxTransferRate->setTitle(QApplication::translate("MainWindow", "\344\274\240\350\276\223\351\200\237\347\216\207", nullptr));
        labelCurrentRate->setText(QApplication::translate("MainWindow", "\345\275\223\345\211\215\351\200\237\347\216\207: 0 \346\225\260\346\215\256/\347\247\222 (0 KB/s)", nullptr));
        labelAverageRate->setText(QApplication::translate("MainWindow", "\345\271\263\345\235\207\351\200\237\347\216\207: 0 \346\225\260\346\215\256/\347\247\222 (0 KB/s)", nullptr));
        labelMaxRate->setText(QApplication::translate("MainWindow", "\346\234\200\345\244\247\351\200\237\347\216\207: 0 \346\225\260\346\215\256/\347\247\222 (0 KB/s)", nullptr));
        labelTotalBytes->setText(QApplication::translate("MainWindow", "\346\200\273\344\274\240\350\276\223: 0 \345\255\227\350\212\202 (0 KB)", nullptr));
        groupBoxLog->setTitle(QApplication::translate("MainWindow", "\346\227\245\345\277\227", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
