/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.12)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../host_test/mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.12. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MainWindow_t {
    QByteArrayData data[23];
    char stringdata0[397];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 0, 10), // "MainWindow"
QT_MOC_LITERAL(1, 11, 21), // "on_btnConnect_clicked"
QT_MOC_LITERAL(2, 33, 0), // ""
QT_MOC_LITERAL(3, 34, 24), // "on_btnDisconnect_clicked"
QT_MOC_LITERAL(4, 59, 26), // "on_btnStartReceive_clicked"
QT_MOC_LITERAL(5, 86, 25), // "on_btnStopReceive_clicked"
QT_MOC_LITERAL(6, 112, 23), // "on_btnClearData_clicked"
QT_MOC_LITERAL(7, 136, 24), // "on_btnDiagnostic_clicked"
QT_MOC_LITERAL(8, 161, 22), // "on_btnSaveData_clicked"
QT_MOC_LITERAL(9, 184, 27), // "on_btnResetPosition_clicked"
QT_MOC_LITERAL(10, 212, 19), // "onDataBatchReceived"
QT_MOC_LITERAL(11, 232, 16), // "QVector<quint32>"
QT_MOC_LITERAL(12, 249, 9), // "dataBatch"
QT_MOC_LITERAL(13, 259, 13), // "onDeviceError"
QT_MOC_LITERAL(14, 273, 5), // "error"
QT_MOC_LITERAL(15, 279, 21), // "onDeviceStatusChanged"
QT_MOC_LITERAL(16, 301, 9), // "connected"
QT_MOC_LITERAL(17, 311, 11), // "updateChart"
QT_MOC_LITERAL(18, 323, 23), // "onScrollBarValueChanged"
QT_MOC_LITERAL(19, 347, 5), // "value"
QT_MOC_LITERAL(20, 353, 17), // "updateDataDisplay"
QT_MOC_LITERAL(21, 371, 19), // "onChartPointClicked"
QT_MOC_LITERAL(22, 391, 5) // "point"

    },
    "MainWindow\0on_btnConnect_clicked\0\0"
    "on_btnDisconnect_clicked\0"
    "on_btnStartReceive_clicked\0"
    "on_btnStopReceive_clicked\0"
    "on_btnClearData_clicked\0"
    "on_btnDiagnostic_clicked\0"
    "on_btnSaveData_clicked\0"
    "on_btnResetPosition_clicked\0"
    "onDataBatchReceived\0QVector<quint32>\0"
    "dataBatch\0onDeviceError\0error\0"
    "onDeviceStatusChanged\0connected\0"
    "updateChart\0onScrollBarValueChanged\0"
    "value\0updateDataDisplay\0onChartPointClicked\0"
    "point"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   89,    2, 0x08 /* Private */,
       3,    0,   90,    2, 0x08 /* Private */,
       4,    0,   91,    2, 0x08 /* Private */,
       5,    0,   92,    2, 0x08 /* Private */,
       6,    0,   93,    2, 0x08 /* Private */,
       7,    0,   94,    2, 0x08 /* Private */,
       8,    0,   95,    2, 0x08 /* Private */,
       9,    0,   96,    2, 0x08 /* Private */,
      10,    1,   97,    2, 0x08 /* Private */,
      13,    1,  100,    2, 0x08 /* Private */,
      15,    1,  103,    2, 0x08 /* Private */,
      17,    0,  106,    2, 0x08 /* Private */,
      18,    1,  107,    2, 0x08 /* Private */,
      20,    0,  110,    2, 0x08 /* Private */,
      21,    1,  111,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 11,   12,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void, QMetaType::Bool,   16,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   19,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QPointF,   22,

       0        // eod
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_btnConnect_clicked(); break;
        case 1: _t->on_btnDisconnect_clicked(); break;
        case 2: _t->on_btnStartReceive_clicked(); break;
        case 3: _t->on_btnStopReceive_clicked(); break;
        case 4: _t->on_btnClearData_clicked(); break;
        case 5: _t->on_btnDiagnostic_clicked(); break;
        case 6: _t->on_btnSaveData_clicked(); break;
        case 7: _t->on_btnResetPosition_clicked(); break;
        case 8: _t->onDataBatchReceived((*reinterpret_cast< const QVector<quint32>(*)>(_a[1]))); break;
        case 9: _t->onDeviceError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 10: _t->onDeviceStatusChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 11: _t->updateChart(); break;
        case 12: _t->onScrollBarValueChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 13: _t->updateDataDisplay(); break;
        case 14: _t->onChartPointClicked((*reinterpret_cast< const QPointF(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 8:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QVector<quint32> >(); break;
            }
            break;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MainWindow::staticMetaObject = { {
    &QMainWindow::staticMetaObject,
    qt_meta_stringdata_MainWindow.data,
    qt_meta_data_MainWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
