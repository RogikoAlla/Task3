cmake_minimum_required(VERSION 3.16)
project(ga_life LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_library(life_engine src/life/LifeEngine.cpp)
target_include_directories(life_engine PUBLIC include)

add_executable(test_life tests/test_life.cpp)
target_link_libraries(test_life PRIVATE life_engine)

enable_testing()
add_test(NAME life_engine COMMAND test_life)
