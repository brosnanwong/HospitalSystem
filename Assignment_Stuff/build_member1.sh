#!/bin/bash
g++ -std=c++17 -O2 -Wall -Wextra \
    -Iarray_group/member1_array \
    array_group/member1_array/DataLoader.cpp \
    array_group/member1_array/Member1Algorithms.cpp \
    array_group/member1_array/main.cpp \
    -o array_group/member1_array/member1_bench \
    && echo "--- BUILD SUCCESSFUL ---"