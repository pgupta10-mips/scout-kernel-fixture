#  -----------------------------------------------------
#        __  __  _____  _____    _____
#       |  \/  ||_   _||  __ \  / ____|
#       | \  / |  | |  | |__) || (___
#       | |\/| |  | |  |  ___/  \___ \
#       | |  | | _| |_ | |      ____) |
#       |_|  |_||_____||_|     |_____/
#   -----------------------------------------------------
#   Copyright (c) 2026, MIPS All rights reserved.
#   SPDX-License-Identifier: GPL-3.0-or-later
#  -----------------------------------------------------

cmake_minimum_required(VERSION 3.16)
project(kernel_fixture C)

option(KERNEL_FIXTURE_TESTS "Build the reference tests" ON)

add_library(kernel_fixture
  src/dot_f32_sve.c
  src/add_s8_sve2.c
  src/gemm_s8_sme2.c
)
target_include_directories(kernel_fixture PUBLIC include)
target_compile_options(kernel_fixture PRIVATE -march=armv9-a+sme2 -O2)

if(KERNEL_FIXTURE_TESTS)
  enable_testing()
  foreach(t dot_f32 add_s8 gemm_s8)
    add_executable(test_${t} tests/test_${t}.c)
    target_link_libraries(test_${t} PRIVATE kernel_fixture)
    add_test(NAME ${t} COMMAND test_${t})
  endforeach()
endif()
