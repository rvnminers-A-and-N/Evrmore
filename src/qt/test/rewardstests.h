// Copyright (c) 2026 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_QT_TEST_REWARDSTESTS_H
#define EVRMORE_QT_TEST_REWARDSTESTS_H

#include <QObject>
#include <QTest>

class RewardsTests : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();

    void listModelTest();
    void statesTest();
    void requestTest();
    void cancelTest();
    void holdersTest();
    void formTest();
    void previewTest();
    void distributeTest();
    void distributionsTest();
    void accessibilityTest();
    void coreBackendTest();
    void screenshots();
};

#endif // EVRMORE_QT_TEST_REWARDSTESTS_H
