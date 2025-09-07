#!/bin/bash

cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=/bin/g++ -G Ninja -S ./ -B ./build/
ninja -C build
cp ./build/bruteforce_print ./
./bruteforce_print Build finished successfully! -t 2500
