// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only

#ifndef ENUMSIZE_H
#define ENUMSIZE_H

#include <QtCore/qobject.h>
#include <QtQml/qqml.h>

// Enums whose size moc does not know. moc sees no underlying type, so the .qmltypes file has
// none either, and qmlcachegen stores the values in int. The C++ compiler gives them another
// size. This happens to unscoped enums without a fixed type: with values beyond 32 bits they
// have 8 bytes, and with -fshort-enums (the default of some embedded ABIs) a small one has
// 1 byte. The Q_MOC_RUN branch gives these sizes on every platform.
#ifdef Q_MOC_RUN
#  define ENUMSIZE_SMALL
#  define ENUMSIZE_BIG
#else
#  define ENUMSIZE_SMALL : qint8
#  define ENUMSIZE_BIG : qint64
#endif

struct EnumSizeGadget
{
    Q_GADGET
    QML_VALUE_TYPE(enumSizeGadget)
    Q_PROPERTY(Small small READ small FINAL CONSTANT)
    Q_PROPERTY(Big big READ big FINAL CONSTANT)

public:
    enum Small ENUMSIZE_SMALL { SmallOne = 1, SmallMinusOne = -1 };
    Q_ENUM(Small)
    enum Big ENUMSIZE_BIG { BigOne = 1, BigMinusTwo = -2 };
    Q_ENUM(Big)

    Small small() const { return SmallMinusOne; }
    Big big() const { return BigMinusTwo; }
};

class EnumSizeHolder : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(Small small READ small FINAL CONSTANT)
    Q_PROPERTY(Big big READ big FINAL CONSTANT)
    Q_PROPERTY(EnumSizeGadget gadget READ gadget FINAL CONSTANT)

public:
    enum Small ENUMSIZE_SMALL { SmallOne = 1, SmallMinusOne = -1 };
    Q_ENUM(Small)
    enum Big ENUMSIZE_BIG { BigOne = 1, BigMinusTwo = -2 };
    Q_ENUM(Big)

    EnumSizeHolder(QObject *parent = nullptr) : QObject(parent) {}

    Small small() const { return SmallMinusOne; }
    Big big() const { return BigMinusTwo; }
    EnumSizeGadget gadget() const { return {}; }
};

#undef ENUMSIZE_SMALL
#undef ENUMSIZE_BIG

#endif // ENUMSIZE_H
