cmake_minimum_required(VERSION 3.16)
project(ChessBackend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB CHESS_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(chess_backend ${CHESS_SOURCES})
target_include_directories(chess_backend PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(WIN32)
    target_link_libraries(chess_backend PRIVATE ws2_32)
endif()
