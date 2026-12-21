cmake_minimum_required(VERSION 3.22.1)
project(chess_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BACKEND_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../backend")

add_library(chess_engine SHARED
    chess_jni.cpp
    "${BACKEND_DIR}/src/Piece.cpp"
    "${BACKEND_DIR}/src/Pawn.cpp"
    "${BACKEND_DIR}/src/Rook.cpp"
    "${BACKEND_DIR}/src/Knight.cpp"
    "${BACKEND_DIR}/src/Bishop.cpp"
    "${BACKEND_DIR}/src/Queen.cpp"
    "${BACKEND_DIR}/src/King.cpp"
    "${BACKEND_DIR}/src/Board.cpp"
    "${BACKEND_DIR}/src/Player.cpp"
    "${BACKEND_DIR}/src/Game.cpp"
)

target_include_directories(chess_engine PRIVATE "${BACKEND_DIR}/include")
