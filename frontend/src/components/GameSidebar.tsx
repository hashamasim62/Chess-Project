import { useEffect, useRef } from 'react';
import type { GameState, Theme } from '../types';
import { engineLabel } from '../api/chessApi.js';
import { ChessPieceSvg, getMaterialScore } from '../utils/pieces.jsx';

function formatCapturedRow(pieces: string[], classicColors: boolean) {
  const order: Record<string, number> = { q: 0, r: 1, b: 2, n: 3, p: 4 };
  const sorted = [...pieces].sort(
    (a, b) => (order[a.toLowerCase()] ?? 9) - (order[b.toLowerCase()] ?? 9)
  );
  return sorted.map((sym, idx) => (
    <span key={`${sym}-${idx}`} className="captured-icon">
      <ChessPieceSvg symbol={sym} classicColors={classicColors} size="20px" />
    </span>
  ));
}

interface GameSidebarProps {
  state: GameState;
  theme: Theme;
  soundEnabled: boolean;
  connected: boolean;
  onNewGame: () => void;
  onFlipBoard: () => void;
  onThemeChange: (theme: Theme) => void;
  onToggleSound: () => void;
  onRetryConnection: () => void;
  player1Input: string;
  player2Input: string;
  onPlayer1Change: (name: string) => void;
  onPlayer2Change: (name: string) => void;
}

export default function GameSidebar({
  state,
  theme,
  soundEnabled,
  connected,
  onNewGame,
  onFlipBoard,
  onThemeChange,
  onToggleSound,
  onRetryConnection,
  player1Input,
  player2Input,
  onPlayer1Change,
  onPlayer2Change,
}: GameSidebarProps) {
  const historyEndRef = useRef<HTMLDivElement>(null);
  const classicColors = theme === 'classic';
  const materialDiff = getMaterialScore(state.capturedByWhite, state.capturedByBlack);

  useEffect(() => {
    historyEndRef.current?.scrollIntoView({ behavior: 'smooth' });
  }, [state.history?.length]);

  const movePairs = [];
  const hist = state.history || [];
  for (let i = 0; i < hist.length; i += 2) {
    movePairs.push({
      number: i / 2 + 1,
      white: hist[i],
      black: hist[i + 1] || null,
    });
  }

  let statusText = `${state.turn === 'white' ? state.player1 : state.player2}'s Turn`;
  let statusClass = `status-pill turn-${state.turn}`;
  if (state.gameOver) {
    if (state.endReason === 'checkmate') {
      const winnerName = state.winner === 'white' ? state.player1 : state.player2;
      statusText = `Checkmate — ${winnerName} Wins!`;
      statusClass = 'status-pill status-checkmate';
    } else {
      statusText = 'Stalemate — Draw!';
      statusClass = 'status-pill status-draw';
    }
  } else if (state.inCheck) {
    statusText = `CHECK! ${state.turn === 'white' ? state.player1 : state.player2} must respond`;
    statusClass = 'status-pill status-check';
  }

  return (
    <aside className="sidebar">
      <div className="brand-header">
        <div>
          <h1>OOP Chess</h1>
          <p className="subtitle">C++ Engine &middot; React Frontend</p>
        </div>
        <button
          type="button"
          className={`conn-badge ${connected ? 'conn-online' : 'conn-offline'}`}
          onClick={!connected ? onRetryConnection : undefined}
          title={connected ? 'Connected to C++ backend' : 'Click to retry C++ backend connection'}
        >
          <span className="conn-dot" />
          {connected ? engineLabel() : 'Offline'}
        </button>
      </div>

      <div className={statusClass}>{statusText}</div>

      <div className="players-panel">
        <div className={`player-card ${state.turn === 'black' && !state.gameOver ? 'active' : ''}`}>
          <div className="player-header">
            <span className={`swatch ${classicColors ? 'swatch-red' : 'swatch-black'}`} />
            <input
              type="text"
              value={player2Input}
              onChange={(e) => onPlayer2Change(e.target.value)}
              aria-label="Player 2 name"
              className="player-name-input"
              maxLength={20}
            />
            {materialDiff < 0 && (
              <span className="material-badge">+{Math.abs(materialDiff)}</span>
            )}
          </div>
          <div className="captured-tray">
            {state.capturedByBlack?.length
              ? formatCapturedRow(state.capturedByBlack, classicColors)
              : <span className="captured-empty">No captures</span>}
          </div>
        </div>

        <div className={`player-card ${state.turn === 'white' && !state.gameOver ? 'active' : ''}`}>
          <div className="player-header">
            <span className={`swatch ${classicColors ? 'swatch-green' : 'swatch-white'}`} />
            <input
              type="text"
              value={player1Input}
              onChange={(e) => onPlayer1Change(e.target.value)}
              aria-label="Player 1 name"
              className="player-name-input"
              maxLength={20}
            />
            {materialDiff > 0 && (
              <span className="material-badge">+{materialDiff}</span>
            )}
          </div>
          <div className="captured-tray">
            {state.capturedByWhite?.length
              ? formatCapturedRow(state.capturedByWhite, classicColors)
              : <span className="captured-empty">No captures</span>}
          </div>
        </div>
      </div>

      <div className="history-card">
        <div className="history-header">
          <span>Move History</span>
          <span className="history-count">{hist.length} plies</span>
        </div>
        <div className="history-list">
          {movePairs.length === 0 ? (
            <div className="history-empty">Make a move to start the game.</div>
          ) : (
            <table>
              <tbody>
                {movePairs.map((pair) => (
                  <tr key={pair.number}>
                    <td className="move-num">{pair.number}.</td>
                    <td className="move-cell">{pair.white?.notation}</td>
                    <td className="move-cell">{pair.black?.notation || ''}</td>
                  </tr>
                ))}
              </tbody>
            </table>
          )}
          <div ref={historyEndRef} />
        </div>
      </div>

      <div className="controls-grid">
        <button type="button" className="btn btn-primary" onClick={onNewGame}>
          New Game
        </button>
        <button type="button" className="btn btn-secondary" onClick={onFlipBoard}>
          Flip Board
        </button>
        <button type="button" className="btn btn-secondary" onClick={onToggleSound}>
          {soundEnabled ? 'Sound: On' : 'Sound: Off'}
        </button>
        <select
          className="theme-select"
          value={theme}
          onChange={(e) => onThemeChange(e.target.value as Theme)}
          aria-label="Board theme"
        >
          <option value="wood">Wood Board</option>
          <option value="midnight">Midnight</option>
          <option value="classic">OOP Green/Red</option>
        </select>
      </div>
    </aside>
  );
}
