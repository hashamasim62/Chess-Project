const API_BASE = import.meta.env.VITE_API_URL || '';

export function isNativeAndroid() {
  return typeof window !== 'undefined' && Boolean(window.ChessNative);
}

function parseNativeJson(raw) {
  try {
    return JSON.parse(raw);
  } catch {
    throw new Error('Invalid response from native C++ engine.');
  }
}

async function parseJsonResponse(res) {
  const data = await res.json().catch(() => ({}));
  if (!res.ok) {
    const err = new Error(data.error || `Request failed (${res.status})`);
    err.data = data;
    err.status = res.status;
    throw err;
  }
  return data;
}

export async function checkHealth() {
  if (isNativeAndroid()) {
    return { status: 'ok', engine: 'C++ OOP Chess (Android NDK)' };
  }
  const res = await fetch(`${API_BASE}/api/health`);
  return parseJsonResponse(res);
}

export async function fetchGameState() {
  if (isNativeAndroid()) {
    return parseNativeJson(window.ChessNative.getState());
  }
  const res = await fetch(`${API_BASE}/api/state`);
  return parseJsonResponse(res);
}

export async function fetchLegalMoves(from) {
  if (isNativeAndroid()) {
    return parseNativeJson(window.ChessNative.getLegalMoves(from));
  }
  const res = await fetch(`${API_BASE}/api/moves?from=${encodeURIComponent(from)}`);
  return parseJsonResponse(res);
}

export async function submitMove(from, to, promotion = '') {
  if (isNativeAndroid()) {
    const data = parseNativeJson(window.ChessNative.makeMove(from, to, promotion || ''));
    if (!data.ok) {
      const err = new Error(data.error || 'Illegal move.');
      err.data = data;
      err.status = 400;
      throw err;
    }
    return data;
  }
  const res = await fetch(`${API_BASE}/api/move`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ from, to, promotion }),
  });
  return parseJsonResponse(res);
}

export async function resetGame(player1, player2) {
  if (isNativeAndroid()) {
    return parseNativeJson(
      window.ChessNative.resetGame(player1 || 'Player 1', player2 || 'Player 2')
    );
  }
  const res = await fetch(`${API_BASE}/api/reset`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ player1, player2 }),
  });
  return parseJsonResponse(res);
}
