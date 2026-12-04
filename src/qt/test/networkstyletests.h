// Copyright (c) 2026 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_QT_TEST_NETWORKSTYLETESTS_H
#define EVRMORE_QT_TEST_NETWORKSTYLETESTS_H

#include <QObject>
#include <QTest>

class NetworkStyle;

/** The colours of the networks: the table, contrast, the icons against the other chain's, and that the strip,
 *  the tool bar, the splash screen and the About box show them. NETWORK_SCREENSHOTS=<dir> saves pictures. */
class NetworkStyleTests : public QObject
{
    Q_OBJECT

public:
    /** Also devnet, which a branch of its own adds to the networks */
    static const NetworkStyle *instantiate(const QString &networkId);

private Q_SLOTS:
    void initTestCase();
    void tableTest();
    void contrastTest();
    void iconTest();
    void stripTest();
    void windowTest();
};

#endif // EVRMORE_QT_TEST_NETWORKSTYLETESTS_H
