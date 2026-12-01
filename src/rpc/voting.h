// Copyright (c) 2026 The Evrmore Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef EVRMORE_RPC_VOTING_H
#define EVRMORE_RPC_VOTING_H

#include "assets/voting.h"

class UniValue;

/** Signed ballots as the RPCs and files have them. Throws a JSON-RPC error or std::runtime_error if it is something else. */
std::vector<voting::SignedBallot> ParseSignedBallots(const UniValue& value);
UniValue SignedBallotToJSON(const voting::SignedBallot& ballot);

#endif // EVRMORE_RPC_VOTING_H
