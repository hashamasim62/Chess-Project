import type { GameState, MoveResponse } from '../types';
import { callEngine } from './wasmEngine';

const API_BASE = import.meta.env.VITE_API_URL || '';
const USE_WASM = import.meta.env.VITE_ENGINE === 'wasm';

export class ApiError extends Error {
  constructor(message: string, readonly data: Partial<MoveResponse> = {}, readonly status = 400) {
    super(message);
  }
}

export function isNativeAndroid(): boolean {
  return typeof window !== 'undefined' && Boolean(window.ChessNative);
}

export function engineLabel(): string {
  if (isNativeAndroid()) return 'C++ NDK';
  return USE_WASM ? 'C++ WASM' : 'C++ Online';
}

function parseEngineJson<T>(raw: string): T {
  try {
    return JSON.parse(raw) as T;
  } catch {
    throw new Error('Invalid response from the C++ engine.');
  }
}

async function request<T>(path: string, body?: object): Promise<T> {
  const res = await fetch(
    `${API_BASE}${path}`,
    body && {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(body),
    }
  );
  const data = await res.json().catch(() => ({}));
  if (!res.ok) {
    throw new ApiError(data.error || `Request failed (${res.status})`, data, res.status);
  }
  return data as T;
}

export async function fetchGameState(): Promise<GameState> {
  if (window.ChessNative) return parseEngineJson(window.ChessNative.getState());
  if (USE_WASM) return parseEngineJson(await callEngine('chess_get_state'));
  return request('/api/state');
}

export async function fetchLegalMoves(from: string): Promise<{ moves?: string[] }> {
  if (window.ChessNative) return parseEngineJson(window.ChessNative.getLegalMoves(from));
  if (USE_WASM) return parseEngineJson(await callEngine('chess_get_legal_moves', from));
  return request(`/api/moves?from=${encodeURIComponent(from)}`);
}

export async function submitMove(from: string, to: string, promotion = ''): Promise<MoveResponse> {
  let raw: string;
  if (window.ChessNative) {
    raw = window.ChessNative.makeMove(from, to, promotion);
  } else if (USE_WASM) {
    raw = await callEngine('chess_make_move', from, to, promotion);
  } else {
    return request('/api/move', { from, to, promotion });
  }
  const data = parseEngineJson<MoveResponse>(raw);
  if (!data.ok) throw new ApiError(data.error || 'Illegal move.', data);
  return data;
}

export async function resetGame(player1: string, player2: string): Promise<GameState> {
  if (window.ChessNative) return parseEngineJson(window.ChessNative.resetGame(player1, player2));
  if (USE_WASM) return parseEngineJson(await callEngine('chess_reset', player1, player2));
  return request('/api/reset', { player1, player2 });
}
