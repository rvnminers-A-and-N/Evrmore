// ethash: C/C++ implementation of Ethash, the Ethereum Proof of Work algorithm.
// Copyright 2018-2019 Pawel Bylica.
// Licensed under the Apache License, Version 2.0.

/// @file
/// ProgPoW test vectors.

#pragma once

namespace  // In anonymous namespace to allow including in multiple compilation units.
{
/// Defines a test case for ProgPoW hash() function.
struct progpow_hash_test_case
{
    int block_number;
    const char* header_hash_hex;
    const char* nonce_hex;
    const char* mix_hash_hex;
    const char* final_hash_hex;
};

// EvrProgPow: the inputs are those of Ravencoin's KawPow vectors, the results come from an independent implementation
// with Evrmore's parameters (epochs of 12000 blocks, a 3 GiB DAG at epoch 0, the padding "EVRMORE-PROGPOW").
// Block 1959491 is the main net checkpoint: its final hash is the block hash in chainparams.cpp.
progpow_hash_test_case progpow_hash_test_cases[] = {
    {0, "0000000000000000000000000000000000000000000000000000000000000000", "0000000000000000",
        "fbfcbce38b3155da38429f17158815b6d7f75d9fcc539d3169f9860df14107ec",
        "ce5ea70a0bcdbb72373c6380b4b33e61334f0a9d973c7b1eb89902e223bd1fb5"},
    {49, "63155f732f2bf556967f906155b510c917e48e99685ead76ea83f4eca03ab12b", "0000000007073c07",
        "2bfef809554f7573c19589efc4cf65f198ad7a02c626e233a70eb374f8da2ee3",
        "51e2a833b48a8707a2df7f547df748cb628dc60bfd0a31d1614f549e7c2c1c70"},
    {50, "9e7248f20914913a73d80a70174c331b1d34f260535ac3631d770e656b5dd922", "00000000076e482e",
        "c1781af2fb87f5582e9208062b5d5b627a905ec179790f844ec28cd2ae1f1211",
        "dfd186edf036fa3d94bfe8e9f62377330e90c795754f19459baca83a364f5265"},
    {99, "de37e1824c86d35d154cf65a88de6d9286aec4f7f10c3fc9f0fa1bcc2687188d", "000000003917afab",
        "1452ee9946fbbb876d3ce3a188a785c5750dd90ad6353d7d5833f0f28797dedd",
        "5a86600cafa5e73408e76352bdf9c2c77f25aed3fa4fb34c91ce813fa0269061"},
    {29950, "ac7b55e801511b77e11d52e9599206101550144525b5679f2dab19386f23dcce", "005d409dbc23a62a",
        "b75c5a909e67f2294149e1e1369fe093d97cd460ae6539840ab6dba8a5951302",
        "5e59a2f8f092b74a00c1c2c5aee5376ca268364fad2f4fbf72791d624be42f10"},
    {29999, "e43d7e0bdc8a4a3f6e291a5ed790b9fa1a0948a2b9e33c844888690847de19f5", "005db5fa4c2a3d03",
        "1e44d42be0f485d7ec56141acc895ac5f3fc0d10efd6395d7de5e872a7c397bd",
        "8e2816227792388b3829da8612192f6657c83aad6a43f4388636a0c8fa1048cc"},
    {30000, "d34519f72c97cae8892c277776259db3320820cb5279a299d0ef1e155e5c6454", "005db8607994ff30",
        "a08b0b9b6e94e0b8f09dc6a39099eb7451e3e6c544555d14878e96139e9a50e7",
        "a3dde0b3ff210803ea9f5187a9acead656abe9ca83fd2d8da23dc374c2b5de62"},
    {30049, "8b6ce5da0b06d18db7bd8492d9e5717f8b53e7e098d9fef7886d58a6e913ef64", "005e2e215a8ca2e7",
        "8f68b023ca5ec75b2e0e9df04f0a50e5f655ace8b4b3d1f7ccfb8d36c4f8a186",
        "bcea7f8ce79ce6e3d2a22925f6f730212e07a20da75cc4547f43076de4bc9eb8"},
    {30050, "c2c46173481b9ced61123d2e293b42ede5a1b323210eb2a684df0874ffe09047", "005e30899481055e",
        "c2f5bb28e79d0bcc70da84e6702d216affb0750d43d0f3d5e788fdb5071b509b",
        "0418298e399c65d9e138dac6c5f60ea8ee3b6654d7f9bdf34396ee2de85c0fd9"},
    {30099, "ea42197eb2ba79c63cb5e655b8b1f612c5f08aae1a49ff236795a3516d87bc71", "005ea6aef136f88b",
        "214a2e61c2a3752652a2b1edc3114f01e2d9fde14d5dfa7145fecc4dab3e3edf",
        "d446437133d0dcc90c8927b62153af1eb33f5fadf1b0d77b352f194d19868e44"},
    {59950, "49e15ba4bf501ce8fe8876101c808e24c69a859be15de554bf85dbc095491bd6", "02ebe0503bd7b1da",
        "bed12648a209f5b56008dfb9e904646481bd7b2a21eea2e7759c8ff33ae86ef6",
        "2b40eae596e857db95458b9eabd09c0ec02ae21d7ddf326c174f9f5e0ef8467e"},
    {59999, "f5c50ba5c0d6210ddb16250ec3efda178de857b2b1703d8d5403bd0f848e19cf", "02edb6275bd221e3",
        "06578432611c609749685418cc833c113d258d76155248092becd51c23bcc6af",
        "a6ef01df0f4aa8195933f4f37b22bc32b2310fcecd714fbae1b3580a0236b7ca"},
    {170915, "5b3e8dfa1aafd3924a51f33e2d672d8dae32fa528d8b1d378d6e4db0ec5d665d", "0000000044975727",
        "417da7ed5419d293bb3bc6c49a26b3f80d58cca0edae74e6d5538a4a929e5bb5",
        "29e71832eb3699030e20d810a9f3418fe699a3e861e940b63e4b3b00be42b3a1"},
    {1959491, "affa5b6f56ca007de56281e15cdfb2fe88e50e5244fc45b2efc95bca20bda45b", "edc9000008a49cd8",
        "c5ed6f4da387007e297c769e7e085299783d4e1271f7ff3c59cbe7826390e6d4",
        "00000000085c676a8770099107400e522b86a42ae067637d38e664148d3988bd"},
};
}  // namespace
