# -reindex and the genesis block

## What was wrong (Evrmore 1.1.0, main net only)

A main-net node could not be rebuilt with `-reindex`.

EvrProgPow is the proof of work from the genesis block on, and the genesis block was never mined:
its `mix_hash` is null. On a first start the node takes the genesis block from its chain parameters
(`LoadGenesisBlock`) and no proof-of-work check runs on it. `-reindex` reads the copy stored at the
start of `blk00000.dat` and passed it through the ordinary block acceptance, whose full EvrProgPow
check refused it ("high-hash, proof of work failed"). From there:

- the genesis index entry stayed marked failed, without block data, so every later block was
  refused for its parent;
- after the last block file, `LoadGenesisBlock` found the entry and did nothing;
- start-up waited for the genesis block without ever looking at a shutdown request. RPC stayed in
  warm-up ("Loading block index...") and refused `stop`; the process had to be ended from outside.

Test net and regtest use SHA256 headers with a mined genesis nonce and were not affected, which is
why the regtest reindex test never showed it. `-loadblock` with a node's own block files is not a
way round it: those files are in arrival order and `-loadblock` drops blocks whose parent it has
not seen yet.

## What changed

1. Importing block files (`-reindex`, `-loadblock`, `bootstrap.dat`): the block whose hash is the
   hard-coded genesis hash is not asked for proof of work, exactly as on a first start. Every other
   check on it runs (merkle root, transactions, size). A genesis block that arrives any other way,
   for instance from a peer, is checked as before and refused.
2. `LoadGenesisBlock`: a genesis index entry that never had block data no longer counts as an
   initialised chain. The block is written from the chain parameters and the entry is repaired, so
   a block file whose genesis copy is damaged still gives a working node.
3. Start-up: the wait for the genesis block ends when shutdown is requested.

No rule for any other block changes. The version string does not change either: a node cannot be
recognised as fixed by `getnetworkinfo`; go by the release (later than 1.1.0) or by the build.

## Tests

- `src/test/reindex_genesis_tests.cpp`: the main-net genesis block through the block-file import
  is accepted and connected; the same block offered as a new block is still refused; an index
  entry without data is repaired.
- `test/functional/feature_reindex_genesis.py`: `-reindex` over a block file whose genesis copy is
  damaged comes up at the right tip. That run sets `-checkblockindex=0`: the consistency check
  assumes that only the genesis block is in the index while no chain is active.

## Ravencoin

Ravencoin's genesis blocks (main, test, regtest) are X16R blocks from 2018 with real proof of
work, so its `-reindex` accepts them. Points 2 and 3 are shared code and are fixed there as well.
