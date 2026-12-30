#!/usr/bin/env bash
# Compiles the C++ engine to frontend/public/engine (requires Emscripten).
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=../frontend/public/engine
mkdir -p "$OUT"
em++ -std=c++17 -O2 -Iinclude wasm/wasm_bridge.cpp \
  src/{Piece,Pawn,Rook,Knight,Bishop,Queen,King,Board,Player,Game}.cpp \
  -sMODULARIZE=1 -sEXPORT_ES6=1 -sENVIRONMENT=web,node \
  -sALLOW_MEMORY_GROWTH=1 -sEXPORTED_RUNTIME_METHODS=ccall \
  -o "$OUT/chess_engine.js"
