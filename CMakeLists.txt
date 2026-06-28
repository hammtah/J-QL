cmake_minimum_required(VERSION 3.29)
project(json_parser)
# Find the installed replxx package
#find_package(replxx.hxx REQUIRED)

#add_executable(my_app main.cpp)

set(CMAKE_CXX_STANDARD 20)

add_executable(json_parser main.cpp
        json/Reader.h
        json/Scanner.h
        json/Parser.h
        json/AstNodes.h
        json/Token.h
        Error.h
        Query/QueryNodes.h
        Query/QueryScanner.h
        Query/QueryToken.h
        Query/QueryParser.h
        Query/Evaluator.h
        cmd/Autocomplete.h
        cmd/SuggestionDTO.h
        json/Scanner.cpp
        json/AstNodes.cpp
        json/Parser.cpp
        Query/QueryNodes.cpp
        Query/QueryNodes.cpp
        Query/QueryNodes.cpp
        Query/QueryParser.cpp
        Query/QueryScanner.cpp
        Main.h
)
#target_link_libraries(json_parser PRIVATE replxx::replxx)

# Prefer CMake package if available
find_package(replxx QUIET CONFIG)
if(replxx_FOUND)
    target_link_libraries(json_parser PRIVATE replxx::replxx)
else()
    # Fallback: find installed library and headers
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

# replxx uses threads on many platforms
find_package(Threads REQUIRED)
target_link_libraries(json_parser PRIVATE Threads::Threads)

# Help runtime loader find /usr/local/lib when running from build tree
# (optional if /usr/local/lib is already in ldconfig paths)
set_target_properties(json_parser PROPERTIES
        BUILD_RPATH "/usr/local/lib"
)
