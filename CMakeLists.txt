cmake_minimum_required(VERSION 3.10)
project(lab_02)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(lab_02 main.cpp src/thirteen.cpp src/vector.cpp)

find_package(GTest REQUIRED)
if(GTest_FOUND)
    enable_testing()
    add_executable(test_thirteen tests/tests.cpp src/thirteen.cpp src/vector.cpp)
    target_link_libraries(test_thirteen GTest::gtest GTest::gtest_main)
    add_test(NAME ThirteenTests COMMAND test_thirteen)
endif()