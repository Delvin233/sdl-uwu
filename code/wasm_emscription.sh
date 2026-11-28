#!/bin/bash
#
mkdir -p ../wasm_emsc_build
pushd ../wasm_emsc_build
emcc -sUSE_SDL=3 ../code/hello.c -o hello.html
popd
