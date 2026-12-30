# Chess-Project

2nd Semester **OOP Lab** final project refactored into a clean modular **C++ backend** (class-by-class) with a **React + Vite frontend**.

The C++ engine supports both:
- **Classic console mode** (original terminal experience with colored board and legal-move path highlights)
- **HTTP API server mode** (`--server`) that powers the interactive React chessboard in the browser

## Gameplay Demo

**[Play the live game](https://hashamasim62.github.io/Chess-Project/)**

Watch the live React + C++ gameplay recording (Scholar's Mate, legal move hints, move history, and theme switching):

**[▶️ Download / Play `demo/gameplay.webm`](demo/gameplay.webm)**

| Wood Theme (Checkmate) | Classic OOP Green/Red Theme |
| :---: | :---: |
| ![Checkmate on Wood theme](demo/gameplay-checkmate.png) | ![Classic OOP Green/Red theme](demo/gameplay-classic.png) |

## Android APK (Offline Gameplay)

Download and install the standalone Android APK built with **Android NDK + JNI** (runs the exact same C++ OOP engine natively on your phone, completely offline):

**[Download `OOP-Chess.apk` (Latest Release)](https://github.com/hashamasim62/Chess-Project/releases/latest/download/OOP-Chess.apk)**

- Source: [`android/`](android/) (pure Java + `WebViewAssetLoader` + `libchess_engine.so` via CMake)
- Auto-built on every push via [`.github/workflows/build-apk.yml`](.github/workflows/build-apk.yml)

## Project Structure

```text
Chess-Project/
├── backend/
│   ├── include/
│   │   ├── Piece.h          # Abstract base class (virtual isValid, getSymbol, getColor, clone)
│   │   ├── Pawn.h           # Forward 1/2, diagonal capture, en passant
│   │   ├── Rook.h           # Horizontal & vertical movement with obstacle checks
│   │   ├── Knight.h         # L-shape movement
│   │   ├── Bishop.h         # Diagonal movement with obstacle checks
│   │   ├── Queen.h          # Combined rook & bishop movement
│   │   ├── King.h           # 1-step movement + kingside/queenside castling
│   │   ├── Board.h          # 8x8 Piece* grid, deep copy, check/checkmate/stalemate detection
│   │   ├── Player.h         # Player state & coordinate parsing
│   │   ├── Game.h           # Turn flow, promotion, move history, JSON serialization
│   │   └── ChessServer.h    # Lightweight WinSock/POSIX HTTP REST server
│   ├── src/                 # Matching .cpp implementation for each class + main.cpp
│   ├── CMakeLists.txt
│   └── build.bat
├── frontend/
│   ├── src/
│   │   ├── api/chessApi.js
│   │   ├── components/
│   │   │   ├── ChessBoard.jsx
│   │   │   ├── GameSidebar.jsx
│   │   │   └── PromotionModal.jsx
│   │   ├── utils/
│   │   │   ├── pieces.jsx   # Crisp SVG chess pieces & material calculator
│   │   │   └── sound.js     # Web Audio API move/capture/check sound effects
│   │   ├── App.jsx
│   │   ├── main.jsx
│   │   └── index.css
│   ├── index.html
│   ├── package.json
│   └── vite.config.js
└── start.bat
```

## Features

- Full OOP inheritance & polymorphism (`Piece` → `Pawn`, `Rook`, `Knight`, `Bishop`, `Queen`, `King`)
- Complete chess rules enforced by the **C++ backend**:
  - Legal move generation (filters out moves leaving your own king in check)
  - Check, Checkmate, and Stalemate detection
  - Kingside & Queenside **Castling** (checks piece history, clear path, and check-through-squares)
  - **En Passant** captures on both sides for both colors
  - **Pawn Promotion** (Queen, Rook, Bishop, Knight) with proper memory cleanup
- Interactive **React frontend**:
  - Click-to-move and drag-and-drop
  - Legal move dots & capture rings, last-move highlight, pulsing king-in-check indicator
  - Editable player names, captured pieces & material advantage badge, paired algebraic move history
  - Board flip, sound toggle, and 3 board themes (`Wood`, `Midnight`, `OOP Green/Red`)

## Prerequisites

- **C++17 compiler**: `g++` (MinGW-w64 on Windows) or CMake
- **Node.js** 18+ and `npm`

## Quick Start (Windows)

Run `start.bat` from the repo root, or run the backend and frontend manually:

### 1. Build & Run C++ Backend

```powershell
cd backend
.\build.bat

# API mode for React frontend (port 8080)
.\build\chess_backend.exe --server --port 8080

# Or classic console mode
.\build\chess_backend.exe
```

### 2. Install & Run React Frontend

```powershell
cd frontend
npm install
npm run dev
```

Open http://localhost:5173 in your browser. Vite proxies `/api/*` requests directly to the C++ backend on port `8080`.

## API Endpoints

| Method | Path | Description |
|--------|------|-------------|
| `GET` | `/api/health` | Engine health check |
| `GET` | `/api/state` | Full board, turn, check/checkmate status, captures, move history |
| `GET` | `/api/moves?from=e2` | Legal destination squares for a piece |
| `POST` | `/api/move` | Execute move `{ "from": "e2", "to": "e4", "promotion": "Q" }` |
| `POST` | `/api/reset` | Reset match `{ "player1": "Alice", "player2": "Bob" }` |

## Web Version (GitHub Pages)

The frontend is written in TypeScript. On every push to `main`, `.github/workflows/deploy-pages.yml` compiles the C++ engine to WebAssembly and deploys the app to https://hashamasim62.github.io/Chess-Project/

One-time setup: **Settings → Pages → Source → GitHub Actions**.

To run the WebAssembly build locally (requires Emscripten): `bash backend/wasm/build.sh`, then `cd frontend && npm run build:pages && npm run preview -- --mode pages`.
