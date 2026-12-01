// Copyright (c) 2022 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_AIRDROP_H
#define EVRMORE_AIRDROP_H

#include "primitives/transaction.h"

struct AirdropAddressItem {
    // A plain array: the 50,000-entry tables in chainparams.cpp need no code to initialise and no relocations, and
    // the compiler rejects a string that is too long. With std::string, GCC 13 builds one huge dynamic initialiser
    // and needs over an hour and about 100 GB of RAM to compile it.
    char hashaddr[41];
    CAmount amount;
};

struct AirdropScriptItem {
    CScript script;
    CAmount amount;
};

std::vector<AirdropScriptItem> LoadAirdrop();
std::vector<AirdropScriptItem> EmptyAirdrop();

#endif // EVRMORE_AIRDROP_H
