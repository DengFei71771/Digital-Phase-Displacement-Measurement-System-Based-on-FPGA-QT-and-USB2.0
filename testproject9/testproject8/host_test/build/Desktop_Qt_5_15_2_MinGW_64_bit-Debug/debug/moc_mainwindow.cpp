/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MainWindow_t {
    QByteArrayData data[22];
    char stringdata0[369];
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
QT_MOC_LITERAL(9, 184, 19), // "onDataBatchReceived"
QT_MOC_LITERAL(10, 204, 16), // "QVector<quint32>"
QT_MOC_LITERAL(11, 221, 9), // "dataBatch"
QT_MOC_LITERAL(12, 231, 13), // "onDeviceError"
QT_MOC_LITERAL(13, 245, 5), // "error"
QT_MOC_LITERAL(14, 251, 21), // "onDeviceStatusChanged"
QT_MOC_LITERAL(15, 273, 9), // "connected"
QT_MOC_LITERAL(16, 283, 11), // "updateChart"
QT_MOC_LITERAL(17, 295, 23), // "onScrollBarValueChanged"
QT_MOC_LITERAL(18, 319, 5), // "value"
QT_MOC_LITERAL(19, 325, 17), // "updateDataDisplay"
QT_MOC_LITERAL(20, 343, 19), // "onChartPointClicked"
QT_MOC_LITERAL(21, 363, 5) // "point"

    },
    "MainWindow\0on_btnConnect_clicked\0\0"
    "on_btnDisconnect_clicked\0"
    "on_btnStartReceive_clicked\0"
    "on_btnStopReceive_clicked\0"
    "on_btnClearData_clicked\0"
    "on_btnDiagnostic_clicked\0"
    "on_btnSaveData_clicked\0onDataBatchReceived\0"
    "QVector<quint32>\0dataBatch\0onDeviceError\0"
    "error\0onDeviceStatusChanged\0connected\0"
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
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   84,    2, 0x08 /* Private */,
       3,    0,   85,    2, 0x08 /* Private */,
       4,    0,   86,    2, 0x08 /* Private */,
       5,    0,   87,    2, 0x08 /* Private */,
       6,    0,   88,    2, 0x08 /* Private */,
       7,    0,   89,    2, 0x08 /* Private */,
       8,    0,   90,    2, 0x08 /* Private */,
       9,    1,   91,    2, 0x08 /* Private */,
      12,    1,   94,    2, 0x08 /* Private */,
      14,    1,   97,    2, 0x08 /* Private */,
      16,    0,  100,    2, 0x08 /* Private */,
      17,    1,  101,    2, 0x08 /* Private */,
      19,    0,  104,    2, 0x08 /* Private */,
      20,    1,  105,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void, QMetaType::QString,   13,
    QMetaType::Void, QMetaType::Bool,   15,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   18,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QPointF,   21,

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
        case 7: _t->onDataBatchReceived((*reinterpret_cast< const QVector<quint32>(*)>(_a[1]))); break;
        case 8: _t->onDeviceError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 9: _t->onDeviceStatusChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 10: _t->updateChart(); break;
        case 11: _t->onScrollBarValueChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 12: _t->updateDataDisplay(); break;
        case 13: _t->onChartPointClicked((*reinterpret_cast< const QPointF(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 7:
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
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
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
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
