#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

mkdir -p build
cd build

# Prefer system Qt5
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j1

printf "\n========= Run =========\n"
./sysros_tool || true
