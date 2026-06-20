@echo off
setlocal
cd /d "%~dp0"

if not exist backend\build\chess_backend.exe (
    call backend\build.bat
    if %ERRORLEVEL% NEQ 0 exit /b %ERRORLEVEL%
)

if not exist frontend\node_modules (
    echo Installing React frontend dependencies...
    pushd frontend
    call npm install
    popd
)

echo Starting C++ Chess API backend on http://localhost:8080 ...
start "C++ Chess Backend" cmd /k "cd /d "%~dp0backend" && build\chess_backend.exe --server --port 8080"

echo Starting React frontend on http://localhost:5173 ...
start "React Chess Frontend" cmd /k "cd /d "%~dp0frontend" && npm run dev"
