#!/usr/bin/env bash
cd "$(dirname "$0")"
mkdir -p build
echo "Building Ashen Hours (C++ backend)..."
g++ -std=c++17 -O2 -Iinclude $(find src -name '*.cpp') -o build/ashen_hours -pthread || exit 1
./build/ashen_hours "$@"
