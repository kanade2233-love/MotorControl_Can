/****************************************************************************
** Meta object code from reading C++ file 'motorcontrolwidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../motorcontrolwidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'motorcontrolwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MotorControlWidget_t {
    QByteArrayData data[21];
    char stringdata0[291];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MotorControlWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MotorControlWidget_t qt_meta_stringdata_MotorControlWidget = {
    {
QT_MOC_LITERAL(0, 0, 18), // "MotorControlWidget"
QT_MOC_LITERAL(1, 19, 10), // "onStartCAN"
QT_MOC_LITERAL(2, 30, 0), // ""
QT_MOC_LITERAL(3, 31, 9), // "onStopCAN"
QT_MOC_LITERAL(4, 41, 13), // "onEnableMotor"
QT_MOC_LITERAL(5, 55, 14), // "onDisableMotor"
QT_MOC_LITERAL(6, 70, 12), // "onClearError"
QT_MOC_LITERAL(7, 83, 14), // "onSetSpeedMode"
QT_MOC_LITERAL(8, 98, 17), // "onSetPositionMode"
QT_MOC_LITERAL(9, 116, 10), // "onSetSpeed"
QT_MOC_LITERAL(10, 127, 12), // "onStartMotor"
QT_MOC_LITERAL(11, 140, 11), // "onStopMotor"
QT_MOC_LITERAL(12, 152, 12), // "onQuerySpeed"
QT_MOC_LITERAL(13, 165, 9), // "onQueryTC"
QT_MOC_LITERAL(14, 175, 20), // "onSpeedSliderChanged"
QT_MOC_LITERAL(15, 196, 5), // "value"
QT_MOC_LITERAL(16, 202, 14), // "onUpdateStatus"
QT_MOC_LITERAL(17, 217, 13), // "onSetPosition"
QT_MOC_LITERAL(18, 231, 21), // "onSetAbsolutePosition"
QT_MOC_LITERAL(19, 253, 17), // "onSetZeroPosition"
QT_MOC_LITERAL(20, 271, 19) // "onStartPositionMove"

    },
    "MotorControlWidget\0onStartCAN\0\0onStopCAN\0"
    "onEnableMotor\0onDisableMotor\0onClearError\0"
    "onSetSpeedMode\0onSetPositionMode\0"
    "onSetSpeed\0onStartMotor\0onStopMotor\0"
    "onQuerySpeed\0onQueryTC\0onSpeedSliderChanged\0"
    "value\0onUpdateStatus\0onSetPosition\0"
    "onSetAbsolutePosition\0onSetZeroPosition\0"
    "onStartPositionMove"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MotorControlWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,  104,    2, 0x08 /* Private */,
       3,    0,  105,    2, 0x08 /* Private */,
       4,    0,  106,    2, 0x08 /* Private */,
       5,    0,  107,    2, 0x08 /* Private */,
       6,    0,  108,    2, 0x08 /* Private */,
       7,    0,  109,    2, 0x08 /* Private */,
       8,    0,  110,    2, 0x08 /* Private */,
       9,    0,  111,    2, 0x08 /* Private */,
      10,    0,  112,    2, 0x08 /* Private */,
      11,    0,  113,    2, 0x08 /* Private */,
      12,    0,  114,    2, 0x08 /* Private */,
      13,    0,  115,    2, 0x08 /* Private */,
      14,    1,  116,    2, 0x08 /* Private */,
      16,    0,  119,    2, 0x08 /* Private */,
      17,    0,  120,    2, 0x08 /* Private */,
      18,    0,  121,    2, 0x08 /* Private */,
      19,    0,  122,    2, 0x08 /* Private */,
      20,    0,  123,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   15,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void MotorControlWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MotorControlWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onStartCAN(); break;
        case 1: _t->onStopCAN(); break;
        case 2: _t->onEnableMotor(); break;
        case 3: _t->onDisableMotor(); break;
        case 4: _t->onClearError(); break;
        case 5: _t->onSetSpeedMode(); break;
        case 6: _t->onSetPositionMode(); break;
        case 7: _t->onSetSpeed(); break;
        case 8: _t->onStartMotor(); break;
        case 9: _t->onStopMotor(); break;
        case 10: _t->onQuerySpeed(); break;
        case 11: _t->onQueryTC(); break;
        case 12: _t->onSpeedSliderChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 13: _t->onUpdateStatus(); break;
        case 14: _t->onSetPosition(); break;
        case 15: _t->onSetAbsolutePosition(); break;
        case 16: _t->onSetZeroPosition(); break;
        case 17: _t->onStartPositionMove(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MotorControlWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_MotorControlWidget.data,
    qt_meta_data_MotorControlWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MotorControlWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MotorControlWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MotorControlWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int MotorControlWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 18;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
