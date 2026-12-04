// Copyright (c) 2026 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_QT_COREQUANTUMBACKEND_H
#define EVRMORE_QT_COREQUANTUMBACKEND_H

#include "quantumbackend.h"

class WalletModel;

/** QuantumBackend on the wallet of a WalletModel. Reads use TRY_LOCK so the GUI thread never waits on the node. */
class CoreQuantumBackend : public QuantumBackend
{
public:
    explicit CoreQuantumBackend(WalletModel* model) : model(model) {}

    bool exposedAddresses(QList<ExposedAddress>& out) override;
    int addressUse(const QString& address, bool& exposed) override;
    MovePlan planMove() override;
    MovePlan move() override;

private:
    WalletModel* model;
    MovePlan run(bool fDryRun);
};

#endif // EVRMORE_QT_COREQUANTUMBACKEND_H
