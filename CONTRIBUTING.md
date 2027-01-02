# Contributing to Chess-Project

Thanks for your interest in contributing! Bug fixes, features, documentation and testing are all welcome, including from first-time contributors.

## Getting started

1. Check the [open issues](https://github.com/hashamasim62/Chess-Project/issues).
2. Comment on the one you want to work on, so two people don't do the same work.
3. For a new idea or a large change, open an issue and discuss it before writing code.

## Project layout

| Folder | Contents |
|--------|----------|
| `backend/` | C++17 chess engine, HTTP server and WebAssembly bridge |
| `frontend/` | React + TypeScript + Vite interface |
| `android/` | Android app (WebView + JNI) |
| `.github/workflows/` | APK build and GitHub Pages deployment |

## Setup

You need Git, Node.js 20 (the version the APK build uses), and a C++17 compiler.

Fork the repository, then:

```bash
git clone https://github.com/<your-username>/Chess-Project.git
cd Chess-Project
```

### Windows

Run `start.bat`. It needs `g++` (MinGW-w64).

### Linux or macOS

Start the backend (needs CMake):

```bash
cmake -S backend -B backend/build
cmake --build backend/build
./backend/build/chess_backend --server --port 8080
```

In a second terminal, start the frontend:

```bash
cd frontend
npm ci
npm run dev
```

Open http://localhost:5173.

### WebAssembly (optional, needs Emscripten)

```bash
bash backend/wasm/build.sh
cd frontend
npm run build:pages
npm run preview -- --mode pages
```

### Android (optional)

You need JDK 17, Gradle 8.7, Android SDK 34, NDK 26.3.11579264 and CMake 3.22.1. Set `sdk.dir` in `android/local.properties`, then run from the repository root:

```bash
cd frontend && npm ci && npm run build && cd ..
rm -rf android/app/src/main/assets/www
mkdir -p android/app/src/main/assets/www
cp -r frontend/dist/* android/app/src/main/assets/www/
cd android && gradle assembleDebug
```

## Making a change

1. Create a branch from `main`, for example `fix/history-scroll` or `feat/move-undo`.
2. Keep each pull request focused on one thing.
3. Follow the style of the surrounding code.
4. Keep chess rules in the C++ engine. The frontend should not duplicate them.
5. If you change the engine's interface, update the HTTP server, JNI bridge, WASM bridge and `chessApi.ts` to match.
6. Don't commit build output, `node_modules` or APK files.

## Testing

There are no automated tests yet. Before opening a pull request:

- Run `npm run build` in `frontend/`, which also type-checks.
- Build the backend if you changed C++.
- Play a few moves and test what you changed.
- For engine changes, also check castling, en passant, promotion, check and checkmate.
- For interface changes, check a phone-sized screen.

## Commits and pull requests

- Write short, clear commit messages, such as `Fix page scrolling after a move`.
- In the pull request, explain what changed, why, and how you tested it.
- Add screenshots or a recording for visual changes.
- Link the issue with `Fixes #<number>`.
- Reply to review comments and push updates to the same branch.

## Reporting bugs

Include the steps to reproduce, what you expected, what happened, and your platform (Android, web or local server). Screenshots help.

## Conduct

Be respectful and patient. Give feedback on the code, not the person, and remember that some contributors are new.
