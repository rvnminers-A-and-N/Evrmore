// Copyright (c) 2026 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include "unitstests.h"

#include "amount.h"
#include "evrmoreunits.h"

void UnitsTests::assetParseTests()
{
    CAmount amount = 0;

    // The largest amount, with every number of decimals
    CAmount factor = 1;
    for (int units = MAX_ASSET_UNITS; units >= MIN_ASSET_UNITS; units--) {
        QVERIFY(EvrmoreUnits::assetParse(units, "21000000000", &amount));
        QCOMPARE(amount * factor, CAmount(MAX_MONEY));
        QVERIFY(!EvrmoreUnits::assetParse(units, "21000000001", &amount));
        QVERIFY(!EvrmoreUnits::assetParse(units, "999999999999999999999999", &amount));
        factor *= 10;
    }
    QVERIFY(EvrmoreUnits::assetParse(8, "20999999999.99999999", &amount));
    QCOMPARE(amount, CAmount(MAX_MONEY - 1));
    QVERIFY(!EvrmoreUnits::assetParse(8, "21000000000.00000001", &amount));
    QVERIFY(EvrmoreUnits::assetParse(8, "21 000 000 000.00000000", &amount));

    // Decimals
    QVERIFY(EvrmoreUnits::assetParse(2, "1.5", &amount));
    QCOMPARE(amount, CAmount(150));
    QVERIFY(!EvrmoreUnits::assetParse(2, "1.555", &amount));
    QVERIFY(!EvrmoreUnits::assetParse(0, "1.5", &amount));

    // No numbers
    QVERIFY(!EvrmoreUnits::assetParse(8, "", &amount));
    QVERIFY(!EvrmoreUnits::assetParse(8, "abc", &amount));
    QVERIFY(!EvrmoreUnits::assetParse(8, "1.2.3", &amount));
    QVERIFY(!EvrmoreUnits::assetParse(9, "1", &amount));
    QVERIFY(!EvrmoreUnits::assetParse(-1, "1", &amount));
}
