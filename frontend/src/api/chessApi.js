const API_BASE = import.meta.env.VITE_API_URL || '';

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
  const res = await fetch(`${API_BASE}/api/health`);
  return parseJsonResponse(res);
}

export async function fetchGameState() {
  const res = await fetch(`${API_BASE}/api/state`);
  return parseJsonResponse(res);
}

export async function fetchLegalMoves(from) {
  const res = await fetch(`${API_BASE}/api/moves?from=${encodeURIComponent(from)}`);
  return parseJsonResponse(res);
}

export async function submitMove(from, to, promotion = '') {
  const res = await fetch(`${API_BASE}/api/move`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ from, to, promotion }),
  });
  return parseJsonResponse(res);
}

export async function resetGame(player1, player2) {
  const res = await fetch(`${API_BASE}/api/reset`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ player1, player2 }),
  });
  return parseJsonResponse(res);
}
