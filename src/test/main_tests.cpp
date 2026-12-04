// Copyright (c) 2014-2016 The Bitcoin Core developers
// Copyright (c) 2017-2019 The Raven Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include "chainparams.h"
#include "validation.h"
#include "net.h"

#include "test/test_evrmore.h"

#include <boost/signals2/signal.hpp>
#include <boost/test/unit_test.hpp>

BOOST_FIXTURE_TEST_SUITE(main_tests, TestingSetup)

    static void TestBlockSubsidyHalvings(const Consensus::Params &consensusParams)
    {
        int maxHalvings = 64;
        CAmount nInitialSubsidy = consensusParams.baseReward;

        CAmount nPreviousSubsidy = nInitialSubsidy * 2; // for height == 0
        BOOST_CHECK_EQUAL(nPreviousSubsidy, nInitialSubsidy * 2);
        for (int nHalvings = 0; nHalvings < maxHalvings; nHalvings++)
        {
            int nHeight = nHalvings * consensusParams.rewardReductionInterval;
            CAmount nSubsidy = GetBlockSubsidy(nHeight, consensusParams);
            BOOST_CHECK(nSubsidy <= nInitialSubsidy);
            BOOST_CHECK_EQUAL(nSubsidy, nPreviousSubsidy / 2);
            // the last block before the next reduction
            BOOST_CHECK_EQUAL(GetBlockSubsidy(nHeight + consensusParams.rewardReductionInterval - 1, consensusParams), nSubsidy);
            nPreviousSubsidy = nSubsidy;
        }
        BOOST_CHECK_EQUAL(GetBlockSubsidy(maxHalvings * consensusParams.rewardReductionInterval, consensusParams), 0);
    }

    static void TestBlockSubsidyHalvings(int nRewardReductionInterval)
    {
        Consensus::Params consensusParams;
        consensusParams.baseReward = 2778 * COIN;
        consensusParams.rewardReductionInterval = nRewardReductionInterval;
        TestBlockSubsidyHalvings(consensusParams);
    }

    BOOST_AUTO_TEST_CASE(block_subsidy_test)
    {
        BOOST_TEST_MESSAGE("Running Block Subsidy Test");

        const auto chainParams = CreateChainParams(CBaseChainParams::MAIN);
        BOOST_CHECK_EQUAL(chainParams->GetConsensus().baseReward, 2778 * COIN);
        BOOST_CHECK_EQUAL(chainParams->GetConsensus().rewardReductionInterval, 1648776);
        TestBlockSubsidyHalvings(chainParams->GetConsensus()); // As in main
        TestBlockSubsidyHalvings(150); // As in regtest
        TestBlockSubsidyHalvings(1000); // Just another interval
    }

    BOOST_AUTO_TEST_CASE(subsidy_limit_test)
    {
        BOOST_TEST_MESSAGE("Running Subsidy Limit Test");

        const auto chainParams = CreateChainParams(CBaseChainParams::MAIN);
        CAmount nSum = 0;
        for (int nHeight = 0; nHeight < 14000000; nHeight += 1000)
        {
            CAmount nSubsidy = GetBlockSubsidy(nHeight, chainParams->GetConsensus());
            BOOST_CHECK(nSubsidy <= 2778 * COIN);
            nSum += nSubsidy * 1000;
            BOOST_CHECK(MoneyRange(nSum));
        }
        // 2778 EVR, halved every 1648776 blocks: sum of 1000 * (277800000000 >> (nHeight / 1648776))
        BOOST_CHECK_EQUAL(nSum, (int64_t)913466083593750000ULL);

        // All blocks of all halvings: sum of 1648776 * (277800000000 >> n)
        nSum = 0;
        for (int nHalvings = 0; nHalvings < 64; nHalvings++)
            nSum += GetBlockSubsidy(nHalvings * chainParams->GetConsensus().rewardReductionInterval, chainParams->GetConsensus()) *
                    chainParams->GetConsensus().rewardReductionInterval;
        BOOST_CHECK_EQUAL(nSum, (int64_t)916059945576917136ULL);

        // Together with the airdrop in the genesis block they stay below the 21 billion EVR limit
        const CAmount nGenesis = chainParams->GenesisBlock().vtx[0]->GetValueOut();
        BOOST_CHECK(MoneyRange(nGenesis));
        BOOST_CHECK(MoneyRange(nSum + nGenesis));
    }

    bool ReturnFalse()
    { return false; }

    bool ReturnTrue()
    { return true; }

    BOOST_AUTO_TEST_CASE(combiner_all_test)
    {
        BOOST_TEST_MESSAGE("Running Combiner All Test");

        boost::signals2::signal<bool(), CombinerAll> Test;
        BOOST_CHECK(Test());
        Test.connect(&ReturnFalse);
        BOOST_CHECK(!Test());
        Test.connect(&ReturnTrue);
        BOOST_CHECK(!Test());
        Test.disconnect(&ReturnFalse);
        BOOST_CHECK(Test());
        Test.disconnect(&ReturnTrue);
        BOOST_CHECK(Test());
    }

BOOST_AUTO_TEST_SUITE_END()
