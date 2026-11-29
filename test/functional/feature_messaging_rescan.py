#!/usr/bin/env python3
# Copyright (c) 2017-2020 The Raven Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.

"""The message-channel scan finds the channels of assets the wallet holds.

On a first start (no "init" flag in the channel database) the node scans the chain for asset
outputs that belong to the wallet and subscribes to their channels. Evrmore 1.1.0 started that scan
at a null block index, so it never ran (asset-parity D-10). The test removes the message databases
and checks that the restart subscribes again.
"""

import os
import shutil

from test_framework.test_framework import EvrmoreTestFramework
from test_framework.util import assert_equal


class MessagingRescanTest(EvrmoreTestFramework):
    def set_test_params(self):
        self.setup_clean_chain = True
        self.num_nodes = 1
        self.extra_args = [["-assetindex"]]

    def run_test(self):
        node = self.nodes[0]
        node.generate(432)

        node.issue("RESCAN")
        node.generate(1)
        node.issue("RESCAN~CHANNEL")
        node.generate(1)
        before = sorted(node.viewallmessagechannels())
        self.log.info("Subscribed while connecting blocks: %s" % before)
        assert "RESCAN!" in before
        assert "RESCAN~CHANNEL" in before

        self.log.info("Remove the message databases and restart: the scan subscribes again")
        self.stop_node(0)
        shutil.rmtree(os.path.join(self.nodes[0].datadir, "regtest", "messages"))
        self.start_node(0)
        assert_equal(sorted(self.nodes[0].viewallmessagechannels()), before)


if __name__ == '__main__':
    MessagingRescanTest().main()
