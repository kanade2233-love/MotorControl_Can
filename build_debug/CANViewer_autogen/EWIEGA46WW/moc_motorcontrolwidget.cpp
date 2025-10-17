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
    QByteArrayData data[16];
    char stringdata0[199];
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
QT_MOC_LITERAL(8, 98, 10), // "onSetSpeed"
QT_MOC_LITERAL(9, 109, 12), // "onStartMotor"
QT_MOC_LITERAL(10, 122, 11), // "onStopMotor"
QT_MOC_LITERAL(11, 134, 12), // "onQuerySpeed"
QT_MOC_LITERAL(12, 147, 9), // "onQueryTC"
QT_MOC_LITERAL(13, 157, 20), // "onSpeedSliderChanged"
QT_MOC_LITERAL(14, 178, 5), // "value"
QT_MOC_LITERAL(15, 184, 14) // "onUpdateStatus"

    },
    "MotorControlWidget\0onStartCAN\0\0onStopCAN\0"
    "onEnableMotor\0onDisableMotor\0onClearError\0"
    "onSetSpeedMode\0onSetSpeed\0onStartMotor\0"
    "onStopMotor\0onQuerySpeed\0onQueryTC\0"
    "onSpeedSliderChanged\0value\0onUpdateStatus"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MotorControlWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   79,    2, 0x08 /* Private */,
       3,    0,   80,    2, 0x08 /* Private */,
       4,    0,   81,    2, 0x08 /* Private */,
       5,    0,   82,    2, 0x08 /* Private */,
       6,    0,   83,    2, 0x08 /* Private */,
       7,    0,   84,    2, 0x08 /* Private */,
       8,    0,   85,    2, 0x08 /* Private */,
       9,    0,   86,    2, 0x08 /* Private */,
      10,    0,   87,    2, 0x08 /* Private */,
      11,    0,   88,    2, 0x08 /* Private */,
      12,    0,   89,    2, 0x08 /* Private */,
      13,    1,   90,    2, 0x08 /* Private */,
      15,    0,   93,    2, 0x08 /* Private */,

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
    QMetaType::Void, QMetaType::Int,   14,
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
        case 6: _t->onSetSpeed(); break;
        case 7: _t->onStartMotor(); break;
        case 8: _t->onStopMotor(); break;
        case 9: _t->onQuerySpeed(); break;
        case 10: _t->onQueryTC(); break;
        case 11: _t->onSpeedSliderChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 12: _t->onUpdateStatus(); break;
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
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 13;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
