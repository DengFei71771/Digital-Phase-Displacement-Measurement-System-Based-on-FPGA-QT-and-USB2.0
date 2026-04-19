/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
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
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1400, 900);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        groupBoxDevice = new QGroupBox(centralwidget);
        groupBoxDevice->setObjectName("groupBoxDevice");
        groupBoxDevice->setMaximumSize(QSize(16777215, 80));
        horizontalLayout = new QHBoxLayout(groupBoxDevice);
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(groupBoxDevice);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        lineEditVID = new QLineEdit(groupBoxDevice);
        lineEditVID->setObjectName("lineEditVID");
        lineEditVID->setMaximumSize(QSize(80, 16777215));

        horizontalLayout->addWidget(lineEditVID);

        label_2 = new QLabel(groupBoxDevice);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        lineEditPID = new QLineEdit(groupBoxDevice);
        lineEditPID->setObjectName("lineEditPID");
        lineEditPID->setMaximumSize(QSize(80, 16777215));

        horizontalLayout->addWidget(lineEditPID);

        btnConnect = new QPushButton(groupBoxDevice);
        btnConnect->setObjectName("btnConnect");

        horizontalLayout->addWidget(btnConnect);

        btnDisconnect = new QPushButton(groupBoxDevice);
        btnDisconnect->setObjectName("btnDisconnect");

        horizontalLayout->addWidget(btnDisconnect);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnStartReceive = new QPushButton(groupBoxDevice);
        btnStartReceive->setObjectName("btnStartReceive");

        horizontalLayout->addWidget(btnStartReceive);

        btnStopReceive = new QPushButton(groupBoxDevice);
        btnStopReceive->setObjectName("btnStopReceive");

        horizontalLayout->addWidget(btnStopReceive);

        btnClearData = new QPushButton(groupBoxDevice);
        btnClearData->setObjectName("btnClearData");

        horizontalLayout->addWidget(btnClearData);

        btnDiagnostic = new QPushButton(groupBoxDevice);
        btnDiagnostic->setObjectName("btnDiagnostic");

        horizontalLayout->addWidget(btnDiagnostic);

        btnSaveData = new QPushButton(groupBoxDevice);
        btnSaveData->setObjectName("btnSaveData");

        horizontalLayout->addWidget(btnSaveData);


        verticalLayout->addWidget(groupBoxDevice);

        splitter = new QSplitter(centralwidget);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Horizontal);
        chartContainer = new QWidget(splitter);
        chartContainer->setObjectName("chartContainer");
        chartContainer->setMinimumSize(QSize(800, 500));
        splitter->addWidget(chartContainer);
        layoutWidget = new QWidget(splitter);
        layoutWidget->setObjectName("layoutWidget");
        verticalLayout_2 = new QVBoxLayout(layoutWidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        groupBoxInfo = new QGroupBox(layoutWidget);
        groupBoxInfo->setObjectName("groupBoxInfo");
        groupBoxInfo->setMinimumSize(QSize(400, 0));
        groupBoxInfo->setMaximumSize(QSize(450, 120));
        verticalLayout_3 = new QVBoxLayout(groupBoxInfo);
        verticalLayout_3->setObjectName("verticalLayout_3");
        labelDataCount = new QLabel(groupBoxInfo);
        labelDataCount->setObjectName("labelDataCount");
        QFont font;
        font.setPointSize(11);
        font.setBold(true);
        labelDataCount->setFont(font);

        verticalLayout_3->addWidget(labelDataCount);

        labelCurrentValue = new QLabel(groupBoxInfo);
        labelCurrentValue->setObjectName("labelCurrentValue");
        QFont font1;
        font1.setPointSize(11);
        labelCurrentValue->setFont(font1);

        verticalLayout_3->addWidget(labelCurrentValue);


        verticalLayout_2->addWidget(groupBoxInfo);

        groupBoxTransferRate = new QGroupBox(layoutWidget);
        groupBoxTransferRate->setObjectName("groupBoxTransferRate");
        groupBoxTransferRate->setMinimumSize(QSize(400, 0));
        groupBoxTransferRate->setMaximumSize(QSize(450, 140));
        verticalLayout_5 = new QVBoxLayout(groupBoxTransferRate);
        verticalLayout_5->setObjectName("verticalLayout_5");
        labelCurrentRate = new QLabel(groupBoxTransferRate);
        labelCurrentRate->setObjectName("labelCurrentRate");
        QFont font2;
        font2.setPointSize(10);
        font2.setBold(true);
        labelCurrentRate->setFont(font2);

        verticalLayout_5->addWidget(labelCurrentRate);

        labelAverageRate = new QLabel(groupBoxTransferRate);
        labelAverageRate->setObjectName("labelAverageRate");
        QFont font3;
        font3.setPointSize(9);
        labelAverageRate->setFont(font3);

        verticalLayout_5->addWidget(labelAverageRate);

        labelMaxRate = new QLabel(groupBoxTransferRate);
        labelMaxRate->setObjectName("labelMaxRate");
        labelMaxRate->setFont(font3);

        verticalLayout_5->addWidget(labelMaxRate);

        labelTotalBytes = new QLabel(groupBoxTransferRate);
        labelTotalBytes->setObjectName("labelTotalBytes");
        labelTotalBytes->setFont(font3);

        verticalLayout_5->addWidget(labelTotalBytes);


        verticalLayout_2->addWidget(groupBoxTransferRate);

        groupBoxLog = new QGroupBox(layoutWidget);
        groupBoxLog->setObjectName("groupBoxLog");
        groupBoxLog->setMinimumSize(QSize(400, 400));
        groupBoxLog->setMaximumSize(QSize(450, 16777215));
        verticalLayout_4 = new QVBoxLayout(groupBoxLog);
        verticalLayout_4->setObjectName("verticalLayout_4");
        textEditLog = new QTextEdit(groupBoxLog);
        textEditLog->setObjectName("textEditLog");
        textEditLog->setFont(font3);
        textEditLog->setReadOnly(true);

        verticalLayout_4->addWidget(textEditLog);


        verticalLayout_2->addWidget(groupBoxLog);

        splitter->addWidget(layoutWidget);

        verticalLayout->addWidget(splitter);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "CY7C68013A USB\346\225\260\346\215\256\351\207\207\351\233\206\347\263\273\347\273\237", nullptr));
        groupBoxDevice->setTitle(QCoreApplication::translate("MainWindow", "\350\256\276\345\244\207\346\216\247\345\210\266", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "VID:", nullptr));
        lineEditVID->setText(QCoreApplication::translate("MainWindow", "04B4", nullptr));
        lineEditVID->setPlaceholderText(QCoreApplication::translate("MainWindow", "04B4", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "PID:", nullptr));
        lineEditPID->setText(QCoreApplication::translate("MainWindow", "1004", nullptr));
        lineEditPID->setPlaceholderText(QCoreApplication::translate("MainWindow", "1004", nullptr));
        btnConnect->setText(QCoreApplication::translate("MainWindow", "\350\277\236\346\216\245\350\256\276\345\244\207", nullptr));
        btnDisconnect->setText(QCoreApplication::translate("MainWindow", "\346\226\255\345\274\200\350\277\236\346\216\245", nullptr));
        btnStartReceive->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\346\216\245\346\224\266", nullptr));
        btnStopReceive->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242\346\216\245\346\224\266", nullptr));
        btnClearData->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272\346\225\260\346\215\256", nullptr));
        btnDiagnostic->setText(QCoreApplication::translate("MainWindow", "\350\256\276\345\244\207\350\257\212\346\226\255", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagnostic->setToolTip(QCoreApplication::translate("MainWindow", "\346\211\247\350\241\214USB\350\256\276\345\244\207\350\257\212\346\226\255\357\274\214\346\243\200\346\237\245\350\277\236\346\216\245\347\212\266\346\200\201\345\222\214\351\205\215\347\275\256", nullptr));
#endif // QT_CONFIG(tooltip)
        btnSaveData->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\225\260\346\215\256", nullptr));
#if QT_CONFIG(tooltip)
        btnSaveData->setToolTip(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\216\245\346\224\266\347\232\204\346\225\260\346\215\256\344\270\272CSV\346\210\226Excel\346\226\207\344\273\266", nullptr));
#endif // QT_CONFIG(tooltip)
        groupBoxInfo->setTitle(QCoreApplication::translate("MainWindow", "\346\225\260\346\215\256\344\277\241\346\201\257", nullptr));
        labelDataCount->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266: 0 | \344\277\235\345\255\230: 0 / 5000", nullptr));
        labelCurrentValue->setText(QCoreApplication::translate("MainWindow", "\345\275\223\345\211\215\345\200\274: 0x00000000 (0)", nullptr));
        groupBoxTransferRate->setTitle(QCoreApplication::translate("MainWindow", "\344\274\240\350\276\223\351\200\237\347\216\207", nullptr));
        labelCurrentRate->setText(QCoreApplication::translate("MainWindow", "\345\275\223\345\211\215\351\200\237\347\216\207: 0 \346\225\260\346\215\256/\347\247\222 (0 KB/s)", nullptr));
        labelAverageRate->setText(QCoreApplication::translate("MainWindow", "\345\271\263\345\235\207\351\200\237\347\216\207: 0 \346\225\260\346\215\256/\347\247\222 (0 KB/s)", nullptr));
        labelMaxRate->setText(QCoreApplication::translate("MainWindow", "\346\234\200\345\244\247\351\200\237\347\216\207: 0 \346\225\260\346\215\256/\347\247\222 (0 KB/s)", nullptr));
        labelTotalBytes->setText(QCoreApplication::translate("MainWindow", "\346\200\273\344\274\240\350\276\223: 0 \345\255\227\350\212\202 (0 KB)", nullptr));
        groupBoxLog->setTitle(QCoreApplication::translate("MainWindow", "\346\227\245\345\277\227", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
