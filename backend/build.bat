@echo off
setlocal
cd /d "%~dp0"

if not exist build mkdir build

echo Compiling C++ OOP Chess Backend...
g++ -std=c++17 -Wall -Wextra -Iinclude src\*.cpp -o build\chess_backend.exe -lws2_32

if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b %ERRORLEVEL%
)

echo Build succeeded: build\chess_backend.exe
echo Run in API mode:     build\chess_backend.exe --server --port 8080
echo Run in console mode: build\chess_backend.exe
