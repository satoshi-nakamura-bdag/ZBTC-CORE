cmake_minimum_required(VERSION 3.20)
project(ZBTC_Core VERSION 0.1.0 LANGUAGES C)

find_package(OpenSSL 3.0 REQUIRED COMPONENTS Crypto)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(ZBTC_BUILD_TESTS "Build ZBTC unit tests" ON)

add_library(zbtc_core
    src/base/error.c
    src/base/checked.c
    src/crypto/sha256.c
    src/bitcoin/coinbase.c
    src/bitcoin/auxpow.c
    src/block/header.c
    src/chain/block_index.c
    src/chain/header_chain.c
    src/chain/chainwork.c
    src/block/block.c
    src/block/pow.c
    src/block/merkle.c
    src/pow/target.c
    src/miner/cpu.c
    src/difficulty/asert.c
    src/bytes.c
    src/serialization.c
    src/transaction.c
    src/utxo.c
    src/wallet/keystore.c
    src/wallet/signing.c
    src/p2p/frame.c
    src/p2p/peer.c
    src/p2p/tcp.c
    src/p2p/tcp_listener.c
    src/rpc/health_server.c
    src/ledger/snapshot.c
    src/version.c
)
target_include_directories(zbtc_core PUBLIC include)
target_link_libraries(zbtc_core PUBLIC OpenSSL::Crypto)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion
        -Wshadow -Wstrict-prototypes -Wmissing-prototypes
        -Werror
    )
endif()

add_executable(zbtc-node src/main.c)
target_link_libraries(zbtc-node PRIVATE zbtc_core)

if(ZBTC_BUILD_TESTS)
    enable_testing()
    add_executable(zbtc-core-tests tests/test_core.c)
    target_link_libraries(zbtc-core-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-core-tests COMMAND zbtc-core-tests)

    add_executable(zbtc-base-tests tests/unit/test_base.c)
    target_link_libraries(zbtc-base-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-base-tests COMMAND zbtc-base-tests)

    add_executable(zbtc-crypto-tests tests/unit/test_crypto.c)
    target_link_libraries(zbtc-crypto-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-crypto-tests COMMAND zbtc-crypto-tests)

    add_executable(zbtc-block-pow-tests tests/unit/test_block_pow.c)
    target_link_libraries(zbtc-block-pow-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-block-pow-tests COMMAND zbtc-block-pow-tests)

    add_executable(zbtc-block-index-tests tests/unit/test_block_index.c)
    target_link_libraries(zbtc-block-index-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-block-index-tests COMMAND zbtc-block-index-tests)

    add_executable(zbtc-header-chain-tests tests/unit/test_header_chain.c)
    target_link_libraries(zbtc-header-chain-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-header-chain-tests COMMAND zbtc-header-chain-tests)

    add_executable(zbtc-chainwork-tests tests/unit/test_chainwork.c)
    target_link_libraries(zbtc-chainwork-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-chainwork-tests COMMAND zbtc-chainwork-tests)

    add_executable(zbtc-block-header-tests tests/unit/test_block_header.c)
    target_link_libraries(zbtc-block-header-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-block-header-tests COMMAND zbtc-block-header-tests)

    add_executable(zbtc-block-commitment-tests tests/unit/test_block_commitments.c)
    target_link_libraries(zbtc-block-commitment-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-block-commitment-tests COMMAND zbtc-block-commitment-tests)

    add_executable(zbtc-cpu-miner-tests tests/unit/test_cpu_miner.c)
    target_link_libraries(zbtc-cpu-miner-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-cpu-miner-tests COMMAND zbtc-cpu-miner-tests)

    add_executable(zbtc-pow-target-tests tests/unit/test_pow_target.c)
    target_link_libraries(zbtc-pow-target-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-pow-target-tests COMMAND zbtc-pow-target-tests)

    add_executable(zbtc-merkle-tests tests/unit/test_merkle.c)
    target_link_libraries(zbtc-merkle-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-merkle-tests COMMAND zbtc-merkle-tests)

    add_executable(zbtc-merkle-branch-tests tests/unit/test_merkle_branch.c)
    target_link_libraries(zbtc-merkle-branch-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-merkle-branch-tests COMMAND zbtc-merkle-branch-tests)

    add_executable(zbtc-bitcoin-coinbase-tests tests/unit/test_bitcoin_coinbase.c)
    target_link_libraries(zbtc-bitcoin-coinbase-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-bitcoin-coinbase-tests COMMAND zbtc-bitcoin-coinbase-tests)

    add_executable(zbtc-auxpow-tests tests/unit/test_auxpow.c)
    target_link_libraries(zbtc-auxpow-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-auxpow-tests COMMAND zbtc-auxpow-tests)

    add_executable(zbtc-utxo-snapshot-tests tests/unit/test_utxo_snapshot.c)
    target_link_libraries(zbtc-utxo-snapshot-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-utxo-snapshot-tests COMMAND zbtc-utxo-snapshot-tests)

    add_executable(zbtc-p2p-frame-tests tests/unit/test_p2p_frame.c)
    target_link_libraries(zbtc-p2p-frame-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-p2p-frame-tests COMMAND zbtc-p2p-frame-tests)

    add_executable(zbtc-p2p-peer-tests tests/unit/test_p2p_peer.c)
    target_link_libraries(zbtc-p2p-peer-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-p2p-peer-tests COMMAND zbtc-p2p-peer-tests)

    add_executable(zbtc-p2p-tcp-tests tests/unit/test_p2p_tcp.c)
    target_link_libraries(zbtc-p2p-tcp-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-p2p-tcp-tests COMMAND zbtc-p2p-tcp-tests)

    add_executable(zbtc-p2p-tcp-listener-tests tests/unit/test_p2p_tcp_listener.c)
    target_link_libraries(zbtc-p2p-tcp-listener-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-p2p-tcp-listener-tests COMMAND zbtc-p2p-tcp-listener-tests)

    add_executable(zbtc-health-server-tests tests/unit/test_health_server.c)
    target_link_libraries(zbtc-health-server-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-health-server-tests COMMAND zbtc-health-server-tests)

    add_executable(zbtc-wallet-keystore-tests tests/unit/test_wallet_keystore.c)
    target_link_libraries(zbtc-wallet-keystore-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-wallet-keystore-tests COMMAND zbtc-wallet-keystore-tests)

    add_executable(zbtc-wallet-signing-tests tests/unit/test_wallet_signing.c)
    target_link_libraries(zbtc-wallet-signing-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-wallet-signing-tests COMMAND zbtc-wallet-signing-tests)

    add_executable(zbtc-asert-tests tests/unit/test_asert.c)
    target_link_libraries(zbtc-asert-tests PRIVATE zbtc_core)
    add_test(NAME zbtc-asert-tests COMMAND zbtc-asert-tests)

    add_executable(zbtc-asert-vector-tests tests/unit/test_asert_vectors.c)
    target_link_libraries(zbtc-asert-vector-tests PRIVATE zbtc_core)
    target_compile_definitions(zbtc-asert-vector-tests PRIVATE
        ZBTC_ASERT_VECTOR_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/asert"
    )
    add_test(NAME zbtc-asert-vector-tests COMMAND zbtc-asert-vector-tests)
endif()
