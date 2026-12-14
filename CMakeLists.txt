cmake_minimum_required(VERSION 3.20)
project(ZBTC_Core VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(ZBTC_BUILD_TESTS "Build ZBTC unit tests" ON)

add_library(zbtc_core
    src/base/error.c
    src/base/checked.c
    src/bytes.c
    src/serialization.c
    src/transaction.c
    src/utxo.c
    src/version.c
)
target_include_directories(zbtc_core PUBLIC include)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(zbtc_core PRIVATE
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
endif()
