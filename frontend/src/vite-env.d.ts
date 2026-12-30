/// <reference types="vite/client" />

interface ImportMetaEnv {
  readonly VITE_API_URL?: string;
  readonly VITE_ENGINE?: 'wasm';
}

interface Window {
  ChessNative?: {
    getState(): string;
    getLegalMoves(from: string): string;
    makeMove(from: string, to: string, promotion: string): string;
    resetGame(player1: string, player2: string): string;
  };
  webkitAudioContext?: typeof AudioContext;
}
