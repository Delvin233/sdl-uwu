#!/bin/bash
#
mkdir -p ../linux_build
pushd ../linux_build
# gcc ../code/hello_world.cpp -o zaWordo -g "$(pkg-config --cflags --libs sdl3)"
gcc ../code/hello_world.cpp -o zaWordo -g "$(pkg-config --cflags --libs sdl3)"
popd
