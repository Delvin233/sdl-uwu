#!/bin/bash
#
mkdir -p ../linux_build
pushd ../linux_build
# gcc ../code/hello_world.cpp -o zaWordo -g "$(pkg-config --cflags --libs sdl3)"
g++ ../code/main.cpp -o prog -g $(pkg-config --cflags --libs sdl3 sdl3-ttf)
# g++ ../code/main_callback.cpp -o prog_callback -g "$(pkg-config --cflags --libs sdl3)"
popd
