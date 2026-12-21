cmake_minimum_required(VERSION 3.14)

project(OME VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(Threads REQUIRED)


# ============================================================
# Core
# ============================================================

set(OME_CORE_SOURCES
    core/Ome.cpp
)


# ============================================================
# Concurrency
# ============================================================

# set(OME_CONCURRENCY_SOURCES
#     concurrency/Spscqueue.cpp
# )


# ============================================================
# FIX
# ============================================================

set(OME_FIX_SOURCES
    fix/FixMsg.cpp
    fix/Parser.cpp
)


# ============================================================
# Network
# ============================================================

set(OME_NETWORK_SOURCES
    network/Acceptor.cpp
    network/Client.cpp
    network/ClientManager.cpp
    network/Server.cpp
)


# ============================================================
# Order
# ============================================================

set(OME_ORDER_SOURCES
    order/Order.cpp
    order/OrderBook.cpp
)


# ============================================================
# Reactor
# ============================================================

set(OME_REACTOR_SOURCES
    reactor/Reactor.cpp
)

if(APPLE)
    list(APPEND OME_REACTOR_SOURCES reactor/Kqueue.cpp)
else()
    list(APPEND OME_REACTOR_SOURCES reactor/Epoll.cpp)
endif()


# ============================================================
# All sources
# ============================================================

set(OME_SOURCES
    ${OME_CORE_SOURCES}
    ${OME_CONCURRENCY_SOURCES}
    ${OME_FIX_SOURCES}
    ${OME_NETWORK_SOURCES}
    ${OME_ORDER_SOURCES}
    ${OME_REACTOR_SOURCES}
)


# ============================================================
# OME Library
# ============================================================

add_library(ome_core ${OME_SOURCES})

target_include_directories(ome_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/core
        ${PROJECT_SOURCE_DIR}/fix
        ${PROJECT_SOURCE_DIR}/network
        ${PROJECT_SOURCE_DIR}/order
        ${PROJECT_SOURCE_DIR}/reactor
		${PROJECT_SOURCE_DIR}/concurrency
        ${PROJECT_SOURCE_DIR}/utils
)

target_link_libraries(ome_core
    PUBLIC
        Threads::Threads
)

target_compile_options(ome_core
    PRIVATE
        -Wall #-Wextra -Wpedantic
)


# ============================================================
# OME Application
# ============================================================

add_executable(ome main.cpp)

target_link_libraries(ome
    PRIVATE
        ome_core
)


# ============================================================
# Tests
# ============================================================

# option(OME_BUILD_TESTS "Build OME tests" OFF)

# if(OME_BUILD_TESTS)

#     enable_testing()

#     find_package(GTest REQUIRED)

#     add_executable(ome_tests
#         test/parser_test.cpp
#         # test/spscqueue_test.cpp   # add once the file exists
#     )

#     target_link_libraries(ome_tests
#         PRIVATE
#             ome_core
#             GTest::gtest_main
#     )

#     include(GoogleTest)
#     gtest_discover_tests(ome_tests)

# endif()
