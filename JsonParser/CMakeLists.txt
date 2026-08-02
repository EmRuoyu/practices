cmake_minimum_required(VERSION 3.14)
project(JsonParser CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

add_executable(json_parser
    src/json_lexer.cpp
    src/json_parser.cpp
    src/json_serializer.cpp
    src/json_query.cpp
    src/json_diff.cpp
    src/json_merge.cpp
    src/json_stats.cpp
    src/main.cpp
    tests/json_tests.cpp
)
