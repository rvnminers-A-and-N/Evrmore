// Copyright (c) 2022 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_AIRDROP_H
#define EVRMORE_AIRDROP_H

#include "primitives/transaction.h"

#include <string_view>

struct AirdropAddressItem {
    // A string_view keeps the 50,000-entry tables in chainparams.cpp constant-initialised. With
    // std::string, GCC 13 builds one huge dynamic initialiser and needs over an hour and 100 GB of RAM
    // to compile chainparams.cpp at -O1.
    std::string_view hashaddr;
    CAmount amount;
};

struct AirdropScriptItem {
    CScript script;
    CAmount amount;
};

std::vector<AirdropScriptItem> LoadAirdrop();
std::vector<AirdropScriptItem> EmptyAirdrop();

#endif // EVRMORE_AIRDROP_H
