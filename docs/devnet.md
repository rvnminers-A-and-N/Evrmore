# The development network (`-devnet`)

Devnet is a fourth network beside main, testnet and regtest. It has the rules of
the main network with every deployment active, and is mined with SHA256d, so
that a laptop, a CI job or a cheap SHA256 miner can make blocks without a GPU
and without a DAG.

| Network | Proof of work | Use |
|---|---|---|
| main | EvrProgPow | |
| testnet | SHA256d, lowest difficulty 2^24 hashes, no recovery rule | public test network, as it is |
| regtest | SHA256d | one machine, blocks on demand |
| **devnet** | **SHA256d, for CPUs** | wallets, exchanges, asset software, many machines |

Testnet already has SHA256d as a constant of the network, set in
`chainparams.cpp`; devnet does the same. There is **no option for the algorithm
and no time from which it applies**. Main, testnet and regtest are as they were.

The difference to testnet: blocks for one CPU core, a difficulty that recovers
when the hash rate leaves, no airdrop in the genesis block (a node starts at
once), no dev fund output in the coinbase, prefixes of its own, and resets. With
devnet for developers, testnet could one day get EvrProgPow, which no public
test network of Evrmore runs.

Ravencoin has the same network, with the same option and rules and identifiers
of its own.

## Use

    evrmored -devnet
    evrmore-cli -devnet getblockchaininfo        # "chain": "devnet"
    evrmore-cli -devnet generatetoaddress 1 <address>
    evrmore-qt -devnet                            # own settings and icon colour, "[devnet]" in the title
    evrmore-tx -devnet ...

or `devnet=1` in `evrmore.conf`. `-devnet` together with `-testnet` or `-regtest`
is an error. Settings under a `[devnet]` header (at the end of the file), or
written as `devnet.name=value`, are used on devnet only and come before those
outside it; the command line comes before both. (The other networks have no
such sections.)

There are no seeds. The first node stands alone; others get `addnode=<host>`.

## Parameters

| | Value | Reason |
|---|---|---|
| Name in RPC, `-getinfo`, BIP70 | `devnet` | `testnet` in `getinfo` stays false |
| Message start | `45 56 52 44` ("EVRD") | refused by every other network, which closes the connection |
| P2P / RPC port | 28820 / 28819 | main + 20000; not used on either chain, below the ephemeral ports of Linux |
| Data directory | `devnet1` | the number goes up with a reset |
| Genesis block | `0000215c7586b38ea18a559a3e7e7f237c02a982e30d29abbf340e78efb3ee0f` | |
| Merkle root | `d11b7be7d8f89ecd5801ebbfafa62a9772a30abbf469eaba5c98b48f7f8f9183` | own coinbase text, output `OP_RETURN`, no airdrop |
| Genesis time, nonce, bits | 1795996800 (2026-11-30 00:00 UTC), 35546, `1f00ffff` | |
| Key address | 132, "v" | |
| Script address | 135, "w" | |
| Private key (WIF) | 232, "b" (compressed) or "8" | |
| Extended public key | `030e8245`, "edub" | |
| Extended private key | `030e7e0a`, "edrv" | |
| BIP44 coin type | 1 | SLIP-44 has one for all test networks |
| Burn addresses | `vE...` | the names of the main network with the prefix of devnet |
| Subsidy (2778), its reduction, burn amounts, 60 s blocks, maturity, reorganization limit | main network | software sees what it will see there |
| Dev fund in the coinbase | off (testnet: on) | a miner that builds its own coinbase makes valid blocks; testnet has it for rehearsals. `-enableminerdevfund` would put one node on rules of its own: do not use it |
| Non-standard transactions | off, `-acceptnonstdtxn` allows them | as testnet |
| Tip age that counts as synced | 30 days (others 24 h), `-maxtipage` | see "After a rest" |
| Checkpoints, minimum work, assumed-valid block, DNS seeds, fixed seeds | none | a devnet may be reset |

The unit test `devnet_tests` holds a table of the identifiers of all networks of
Ravencoin and Evrmore, and fails if one of a devnet is used twice. Ravencoin's
devnet has its own (`RVND`, 28767/28766, "d", "s", "a", `rdub`, `rdrv`).

## Proof of work

A block has the 80 byte header of Bitcoin (version, previous block, merkle root,
time, bits, 32 bit nonce). Its hash, which is both its id and its proof of work,
is SHA256d of these 80 bytes, for the genesis block and all others. The EvrProgPow
fields (height, 64 bit nonce, mix hash) are not part of the header, not hashed,
not sent and not stored.

The algorithm is the existing `fEvrprogpowAsMiningAlgo`, which the parameters of
each network set. Making the parameters of another network sets it too, so the
help text, which does that, now restores it on devnet as on the other networks.

The version of a block is at least `0x30000000`, as on main with assets active.

## Difficulty

The retarget is DarkGravityWave v3, the code of the main network, over 24 blocks
(the window of the original) instead of 180. The lowest difficulty, which the
first 24 blocks have, is 65536 hashes: a fraction of a second on one core. One
core of 1 MH/s settles at about 1000 times that.

DGW alone does not recover when the hash rate leaves: the target is the one of
the tip however long nobody finds a block. (The rule of testnet for blocks of
lowest difficulty is not reached with DGW either: it is tied to
`fPowNoRetargeting`.) So devnet adds one rule, `nPowEasingDelay`:

> If a block is more than 5 minutes later than its parent, its target doubles for
> every minute, or part of one, beyond that, up to the limit.

- A chance gap of more than 5 minutes is 1 in 90 blocks. It then costs a factor
  of 2 to 8 for one block, not a reset; the mean stays at 62 seconds.
- In a simulation (200 runs each) of a hash rate that falls to 1 MH/s from the one
  of the difficulty, the pace was back after about an hour:

  | Fall by | Next block, at most | Ten blocks, median (max) |
  |---|---|---|
  | 1000 | 17 min | 46 (59) min |
  | a million | 27 min | 51 (71) min |
  | a billion | 37 min | 60 (74) min |

- After a rest of days the next block is at the limit. There is no schedule that
  the chain would catch up with: about 85 blocks come fast, within 4 minutes, until
  the difficulty is back (1 MH/s).
- When a large miner comes, the difficulty goes up by a factor of three over the
  average of 24 blocks with each block: 70 fast blocks for a factor of 1000, 160
  for a million, in 3 to 4 minutes.
- A new chain with 1 MH/s has its first 101 blocks, which make the first coinbase
  mature, in about 12 minutes.
- A miner can set the time of a block up to 12 minutes ahead and have an easier
  block (2^7), but not again before the clock has caught up. Devnet coins have no
  value; a public devnet that is disturbed is reset (below).

Because the target depends on the time of the block, `getblocktemplate` does not
list `time` under `mutable` on devnet.

## getblocktemplate and stratum

- `getblocktemplate` is the one of Bitcoin: `bits`, `target`, `curtime`,
  `noncerange` of 32 bits, `submitblock` with a full block. `pprpcheader` and
  `pprpcepoch` are not in it, `pprpcsb` has nothing to submit, `getevrprogpowhash`
  still computes EvrProgPow.
- A server sends ordinary SHA256 stratum v1 (`mining.notify` with coinbase parts
  and merkle branches, `mining.submit` with a 32 bit nonce). Difficulty 1 is the
  one of Bitcoin, 2^32 hashes; CPU miners want a share difficulty of 0.00002 to
  0.01. A pool must select SHA256d by the network, not by the coin.
- A job keeps its `curtime`: no rolling of `ntime`. Ask for a new template every
  10 seconds or so; once a block is late the target changes every minute.
- Version rolling (BIP320) changes bit 28, which all blocks here must have set.
  Restrict the mask to `0x0fffe000`.
- A lone node has no peers, and `getblocktemplate` then answers "not connected";
  start it with `-bypassdownload=1` (an existing option). `generatetoaddress` and
  `setgenerate` always work.
- `headerhash`, `mixhash` and `nonce64` in `getblock` have no meaning here, as
  on testnet.

## Deployments

Each one is set to `BIP9Deployment::ALWAYS_ACTIVE` (the start time -1 that
Bitcoin Core uses): active from block 1 without signalling, `"since": 0` in
`getblockchaininfo`: the transfer overflow check, and the test dummy. Assets,
messaging, restricted assets and P2SH assets are always active on every network of
Evrmore. Segwit, CSV and BIP34/65/66 are on as on main.

A new deployment is added to the list in `CDevNetParams` like the others. To
rehearse signalling instead, give it a start time there, for a window of 144
blocks and a threshold of 108, and reset the chain, or use regtest with
`-vbparams`, or testnet. There is no option to change it per node.

## After a rest

Nodes that think they are behind do not hand out headers or templates. With a
limit of 24 hours, a devnet that rested for a day and whose nodes were restarted
would not serve a new node. Hence the 30 days. After a longer rest, or on a new
chain whose genesis block is older, make one block on the node with the longest
chain:

    evrmore-cli -devnet generatetoaddress 1 <address>

or start the nodes with `-maxtipage=315360000`.

## Running a public devnet

Nothing of this is done or needed for private use.

**Seed nodes.** Two or three small machines (1 core, 1 GB) at different
providers, with a fixed address each, `devnet=1`, `listen=1`, `txindex=1`,
`maxtipage=315360000` and `addnode` of each other, port 28820 open and RPC on
loopback only. Until there is a DNS seeder, publish `addnode=devnet1.<domain>`
lines. Later add `vSeeds` in `CDevNetParams`; this is not a consensus change.

**Base hash rate.** One seed runs a miner of one core, at a low priority, so that
there are blocks when no developer is mining. With one 1 MH/s core there is a
block a minute. Any SHA256 machine will take the chain over; that is the price
of SHA256, and the easing rule brings the chain back when it leaves. If it
becomes a nuisance, the next step is signed blocks (BIP325): a challenge in the
network parameters. That is a new chain and not part of this change.

**Resets.** Reset on a schedule, say twice a year, announced two weeks before, or
when the chain is disturbed or a planned rule changes before it is final. To
reset: new text and time of the genesis block, a nonce for it, data directory
`devnet2` and one changed byte of the message start, so that old nodes are
refused. Old data stays in `devnet1`. Ports and address prefixes stay. A wallet
keeps its keys (copy `wallet.dat`) but not its coins.

**Faucet.** A small web service beside a node, with a wallet of its own:
`sendtoaddress` of 2000 coins (enough to issue some assets) per address and day,
a limit per IP address, RPC over loopback or cookie only. The base miner pays to
the faucet's address; at 2778 coins a block it does not run dry. It must refuse
to start unless `getblockchaininfo` says `devnet`. Keep no data beyond the limit
counters.

**Explorer.** Electrum and Blockbook servers need the prefixes above and SHA256d
for the 80 byte header, the same as for Bitcoin.

**Monitoring.** Height and tip age of each seed, equal tips on all seeds, faucet
balance.
