// Copyright (c) 2026 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_QT_TEST_UNITSTESTS_H
#define EVRMORE_QT_TEST_UNITSTESTS_H

#include <QObject>
#include <QTest>

class UnitsTests : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void assetParseTests();
};

#endif // EVRMORE_QT_TEST_UNITSTESTS_H
