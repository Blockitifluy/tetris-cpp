#!/bin/bash

echo "Building tetris with flags: $@"

if g++ src/tetris.cpp -o tetris $@; then
    echo "Build Successful"
else
    echo "Build Failed"
    exit 1
fi
