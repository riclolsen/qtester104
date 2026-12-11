/****************************************************************************
** Meta object code from reading C++ file 'qiec104.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../qiec104.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'qiec104.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN7QIec104E_t {};
} // unnamed namespace

template <> constexpr inline auto QIec104::qt_create_metaobjectdata<qt_meta_tag_ZN7QIec104E_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "QIec104",
        "signal_dataAvailable",
        "",
        "signal_interrogationActConfIndication",
        "signal_interrogationActTermIndication",
        "signal_tcp_connect",
        "peerAddress",
        "signal_tcp_disconnect",
        "signal_commandActRespIndication",
        "iec_obj",
        "obj",
        "signal_commandRejected",
        "slot_tcpdisconnect",
        "slot_modeChanged",
        "QSslSocket::SslMode",
        "mode",
        "slot_tcpconnect",
        "slot_tcpreadytoread",
        "slot_tcperror",
        "QAbstractSocket::SocketError",
        "socketError",
        "slot_keep_alive",
        "slot_sslErrors",
        "QList<QSslError>",
        "errors",
        "slot_socketEncrypted",
        "slot_handshakeInterruptedOnError",
        "QSslError",
        "error"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'signal_dataAvailable'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'signal_interrogationActConfIndication'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'signal_interrogationActTermIndication'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'signal_tcp_connect'
        QtMocHelpers::SignalData<void(const QString &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 6 },
        }}),
        // Signal 'signal_tcp_disconnect'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'signal_commandActRespIndication'
        QtMocHelpers::SignalData<void(const iec_obj &)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 10 },
        }}),
        // Signal 'signal_commandRejected'
        QtMocHelpers::SignalData<void(const iec_obj &)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 10 },
        }}),
        // Slot 'slot_tcpdisconnect'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slot_modeChanged'
        QtMocHelpers::SlotData<void(QSslSocket::SslMode)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 14, 15 },
        }}),
        // Slot 'slot_tcpconnect'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'slot_tcpreadytoread'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'slot_tcperror'
        QtMocHelpers::SlotData<void(QAbstractSocket::SocketError)>(18, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 19, 20 },
        }}),
        // Slot 'slot_keep_alive'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'slot_sslErrors'
        QtMocHelpers::SlotData<void(const QList<QSslError> &)>(22, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 23, 24 },
        }}),
        // Slot 'slot_socketEncrypted'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'slot_handshakeInterruptedOnError'
        QtMocHelpers::SlotData<void(const QSslError &)>(26, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 27, 28 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<QIec104, qt_meta_tag_ZN7QIec104E_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject QIec104::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7QIec104E_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7QIec104E_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN7QIec104E_t>.metaTypes,
    nullptr
} };

void QIec104::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<QIec104 *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->signal_dataAvailable(); break;
        case 1: _t->signal_interrogationActConfIndication(); break;
        case 2: _t->signal_interrogationActTermIndication(); break;
        case 3: _t->signal_tcp_connect((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->signal_tcp_disconnect(); break;
        case 5: _t->signal_commandActRespIndication((*reinterpret_cast<std::add_pointer_t<iec_obj>>(_a[1]))); break;
        case 6: _t->signal_commandRejected((*reinterpret_cast<std::add_pointer_t<iec_obj>>(_a[1]))); break;
        case 7: _t->slot_tcpdisconnect(); break;
        case 8: _t->slot_modeChanged((*reinterpret_cast<std::add_pointer_t<QSslSocket::SslMode>>(_a[1]))); break;
        case 9: _t->slot_tcpconnect(); break;
        case 10: _t->slot_tcpreadytoread(); break;
        case 11: _t->slot_tcperror((*reinterpret_cast<std::add_pointer_t<QAbstractSocket::SocketError>>(_a[1]))); break;
        case 12: _t->slot_keep_alive(); break;
        case 13: _t->slot_sslErrors((*reinterpret_cast<std::add_pointer_t<QList<QSslError>>>(_a[1]))); break;
        case 14: _t->slot_socketEncrypted(); break;
        case 15: _t->slot_handshakeInterruptedOnError((*reinterpret_cast<std::add_pointer_t<QSslError>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 5:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< iec_obj >(); break;
            }
            break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< iec_obj >(); break;
            }
            break;
        case 11:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QAbstractSocket::SocketError >(); break;
            }
            break;
        case 13:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<QSslError> >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)()>(_a, &QIec104::signal_dataAvailable, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)()>(_a, &QIec104::signal_interrogationActConfIndication, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)()>(_a, &QIec104::signal_interrogationActTermIndication, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)(const QString & )>(_a, &QIec104::signal_tcp_connect, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)()>(_a, &QIec104::signal_tcp_disconnect, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)(const iec_obj & )>(_a, &QIec104::signal_commandActRespIndication, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (QIec104::*)(const iec_obj & )>(_a, &QIec104::signal_commandRejected, 6))
            return;
    }
}

const QMetaObject *QIec104::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *QIec104::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7QIec104E_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "iec104_class"))
        return static_cast< iec104_class*>(this);
    return QObject::qt_metacast(_clname);
}

int QIec104::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void QIec104::signal_dataAvailable()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void QIec104::signal_interrogationActConfIndication()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void QIec104::signal_interrogationActTermIndication()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void QIec104::signal_tcp_connect(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void QIec104::signal_tcp_disconnect()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void QIec104::signal_commandActRespIndication(const iec_obj & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void QIec104::signal_commandRejected(const iec_obj & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}
QT_WARNING_POP
