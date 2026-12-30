cmake_minimum_required(VERSION 3.18)
project(libblake3-conda-test LANGUAGES C)

find_package(blake3 REQUIRED CONFIG)

add_executable(test_blake3 test_blake3.c)
target_link_libraries(test_blake3 PRIVATE BLAKE3::blake3)
