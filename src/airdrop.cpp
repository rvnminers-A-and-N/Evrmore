// Copyright (c) 2022 The Evrmore Core developers
// Copyright (c) 2025 The Echelon Technology Group developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include "airdrop.h"
#include "airdropitems.h"
#include "utilstrencodings.h"

#include <assert.h>
#include <iterator>
#include <string.h>

static std::vector<unsigned char> ParseAirdropHash(const AirdropAddressItem& item)
{
    // sanity checks
    assert(strlen(item.hashaddr) == 40);
    assert(item.amount > 0);
    return ParseHex(item.hashaddr);
}

static std::vector<AirdropScriptItem> BuildAirdrop()
{
    std::vector<AirdropScriptItem> airdrop;
    airdrop.reserve(std::size(airdrop_items_p2pkh) + std::size(airdrop_items_p2sh));

    // The order is part of the genesis block: all P2PKH entries, then all P2SH entries.
    for (const AirdropAddressItem& item : airdrop_items_p2pkh) {
        airdrop.push_back({CScript() << OP_DUP << OP_HASH160 << ParseAirdropHash(item) << OP_EQUALVERIFY << OP_CHECKSIG, item.amount});
    }
    for (const AirdropAddressItem& item : airdrop_items_p2sh) {
        airdrop.push_back({CScript() << OP_HASH160 << ParseAirdropHash(item) << OP_EQUAL, item.amount});
    }
    return airdrop;
}

const std::vector<AirdropScriptItem>& LoadAirdrop()
{
    static const std::vector<AirdropScriptItem> airdrop = BuildAirdrop();
    return airdrop;
}
