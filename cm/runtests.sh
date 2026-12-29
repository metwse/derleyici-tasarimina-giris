#!/bin/bash

CFLAGS='--coverage' make -j

for test in $(ls ./target/*.test); do
    valgrind $test > $test.log <<< ";"
done

gcovr *
