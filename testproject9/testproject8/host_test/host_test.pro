QT       += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# Qt 5.12 + GCC 7 may emit deprecated-copy warnings from Qt headers.
# Keep project warning-clean by suppressing this specific external warning.
QMAKE_CXXFLAGS += -Wno-deprecated-copy

# LibUSB configuration
win32 {
    INCLUDEPATH += $$PWD/libusb/include
#                   $$PWD/libusb/include/libusb-1.0
#    LIBS += -L$$PWD/libusb/MS64/dll -lusb-1.0
   LIBS += "$$PWD/libusb/MS64/dll/libusb-1.0.lib"

# 构建时拷贝 DLL 到可执行文件夹，避免运行时报找不到 DLL
    CONFIG(debug, debug|release) {
        QMAKE_POST_LINK += copy /Y \"$$shell_path($$PWD/libusb/MS64/dll/libusb-1.0.dll)\" \"$$shell_path($$OUT_PWD/debug/)\"$$escape_expand(\\n\\t)
    } else {
        QMAKE_POST_LINK += copy /Y \"$$shell_path($$PWD/libusb/MS64/dll/libusb-1.0.dll)\" \"$$shell_path($$OUT_PWD/release/)\"$$escape_expand(\\n\\t)
    }

    # 调试信息
    message("LibUSB INCLUDEPATH: $$PWD/libusb/include")
   # message("LibUSB LIBS: $$PWD/libusb/MS64/dll")
    message("LibUSB LIBS: $$PWD/libusb/MS64/dll/libusb-1.0.lib")

    #QMAKE_CFLAGS += /utf-8
    #QMAKE_CXXFLAGS += /utf-8

}

unix {
    CONFIG += link_pkgconfig
    PKGCONFIG += libusb-1.0
}

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    usbdevice.cpp \
    usb_diagnostic.cpp

HEADERS += \
    mainwindow.h \
    usbdevice.h \
    usb_diagnostic.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
