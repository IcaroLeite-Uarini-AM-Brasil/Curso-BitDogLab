#!/usr/bin/env bash
# O teste usa o compilador C do computador e simula as chamadas à placa.
set -euo pipefail
cd "$(dirname "$0")/.."
temporario=$(mktemp -d)
trap 'rm -rf "$temporario"' EXIT
cmake -S Testes -B "$temporario" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$temporario" --parallel 4
ctest --test-dir "$temporario" --output-on-failure
