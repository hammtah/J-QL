cmake_minimum_required(VERSION 3.29)
project(json_parser)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(json_parser_lib STATIC
        json/Scanner.cpp
        json/AstNodes.cpp
        json/Parser.cpp
        Query/QueryNodes.cpp
        Query/QueryParser.cpp
        Query/QueryScanner.cpp
        cmd/StructureTree.cpp
)

target_include_directories(json_parser_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(json_parser main.cpp)

find_package(replxx QUIET CONFIG)
if(replxx_FOUND)
    target_link_libraries(json_parser PRIVATE replxx::replxx)
else()
    find_library(REPLXX_LIBRARY NAMES replxx PATHS /usr/local/lib /usr/lib)
    if(NOT REPLXX_LIBRARY)
        message(FATAL_ERROR "replxx library not found. Ensure it is installed (sudo make install) or set REPLXX_LIBRARY.")
    endif()
    target_link_libraries(json_parser PRIVATE ${REPLXX_LIBRARY})

    find_path(REPLXX_INCLUDE_DIR NAMES replxx.hxx PATHS /usr/local/include /usr/include)
    if(REPLXX_INCLUDE_DIR)
        target_include_directories(json_parser PRIVATE ${REPLXX_INCLUDE_DIR})
    endif()
endif()

find_package(Threads REQUIRED)
target_link_libraries(json_parser PRIVATE json_parser_lib Threads::Threads)

set_target_properties(json_parser PROPERTIES
        BUILD_RPATH "/usr/local/lib"
)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(json_parser_tests
        tests/scanner_test.cpp
        tests/parser_test.cpp
        tests/evaluator_test.cpp
        tests/regression_test.cpp
        tests/serializer_test.cpp
        tests/autocomplete_test.cpp
        tests/structure_tree_test.cpp
        tests/query_parser_test.cpp
)

target_link_libraries(json_parser_tests PRIVATE json_parser_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(json_parser_tests)
