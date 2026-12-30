import { useCallback, useEffect, useState } from 'react';
import ChessBoard from './components/ChessBoard';
import GameSidebar from './components/GameSidebar';
import PromotionModal from './components/PromotionModal';
import {
  ApiError,
  fetchGameState,
  fetchLegalMoves,
  resetGame,
  submitMove,
} from './api/chessApi';
import { isWhitePiece } from './utils/pieces';
import { playSound } from './utils/sound';

import type { Board, Color, GameState, Theme } from './types';

const EMPTY_STATE: GameState = {
  turn: 'white',
  inCheck: false,
  checkedKingSquare: '',
  gameOver: false,
  winner: '',
  endReason: '',
  player1: 'Player 1',
  player2: 'Player 2',
  lastFrom: '',
  lastTo: '',
  board: Array.from({ length: 8 }, () => Array(8).fill(null)),
  capturedByWhite: [],
  capturedByBlack: [],
  history: [],
};

function getPieceAt(board: Board, square: string) {
  if (!square || square.length !== 2) return null;
  const col = square.charCodeAt(0) - 97;
  const row = Number(square[1]) - 1;
  return board?.[row]?.[col] || null;
}

function isPromotionMove(board: Board, from: string, to: string) {
  const piece = getPieceAt(board, from);
  if (!piece) return false;
  const toRank = Number(to[1]);
  return (piece === 'P' && toRank === 8) || (piece === 'p' && toRank === 1);
}

export default function App() {
  const [gameState, setGameState] = useState(EMPTY_STATE);
  const [connected, setConnected] = useState(false);
  const [errorMsg, setErrorMsg] = useState('');
  const [selectedSquare, setSelectedSquare] = useState<string | null>(null);
  const [legalMoves, setLegalMoves] = useState<string[]>([]);
  const [pendingPromotion, setPendingPromotion] = useState<{ from: string; to: string; color: Color } | null>(null);
  const [flipped, setFlipped] = useState(false);
  const [theme, setTheme] = useState<Theme>('wood');
  const [soundEnabled, setSoundEnabled] = useState(true);
  const [player1Input, setPlayer1Input] = useState('Player 1');
  const [player2Input, setPlayer2Input] = useState('Player 2');

  const loadState = useCallback(async () => {
    try {
      const data = await fetchGameState();
      setGameState(data);
      setPlayer1Input(data.player1 || 'Player 1');
      setPlayer2Input(data.player2 || 'Player 2');
      setConnected(true);
      setErrorMsg('');
    } catch {
      setConnected(false);
      setErrorMsg(
        import.meta.env.VITE_ENGINE === 'wasm'
          ? 'Could not load the chess engine. Refresh the page to try again.'
          : 'Cannot reach the C++ backend on port 8080. Start it with: backend\\build\\chess_backend.exe --server'
      );
    }
  }, []);

  useEffect(() => {
    loadState();
  }, [loadState]);

  const executeMove = useCallback(
    async (from: string, to: string, promotion = '') => {
      try {
        const result = await submitMove(from, to, promotion);
        setGameState(result.state);
        setSelectedSquare(null);
        setLegalMoves([]);
        setPendingPromotion(null);
        setErrorMsg('');
        setConnected(true);

        if (result.move?.isCheckmate) {
          playSound('checkmate', soundEnabled);
        } else if (result.move?.isCheck) {
          playSound('check', soundEnabled);
        } else if (result.move?.isCastling) {
          playSound('castle', soundEnabled);
        } else if (result.move?.captured) {
          playSound('capture', soundEnabled);
        } else {
          playSound('move', soundEnabled);
        }
      } catch (err) {
        const data = err instanceof ApiError ? err.data : undefined;
        if (data?.needsPromotion) {
          setPendingPromotion({ from, to, color: gameState.turn });
          return;
        }
        if (data?.state) {
          setGameState(data.state);
        }
        playSound('illegal', soundEnabled);
        setErrorMsg(err instanceof Error ? err.message : 'Illegal move.');
      }
    },
    [gameState.turn, soundEnabled]
  );

  const tryMove = useCallback(
    (from: string, to: string) => {
      if (isPromotionMove(gameState.board, from, to)) {
        setPendingPromotion({ from, to, color: gameState.turn });
        return;
      }
      executeMove(from, to);
    },
    [executeMove, gameState.board, gameState.turn]
  );

  const selectSquare = useCallback(
    async (square: string) => {
      setSelectedSquare(square);
      setErrorMsg('');
      try {
        const data = await fetchLegalMoves(square);
        setLegalMoves(data.moves || []);
        setConnected(true);
      } catch {
        setLegalMoves([]);
        setConnected(false);
        setErrorMsg('Lost connection to the C++ backend server.');
      }
    },
    []
  );

  const handleSquareClick = useCallback(
    (square: string, piece: string | null) => {
      if (!connected || gameState.gameOver) return;

      const belongsToCurrent =
        piece &&
        ((gameState.turn === 'white' && isWhitePiece(piece)) ||
          (gameState.turn === 'black' && !isWhitePiece(piece)));

      if (selectedSquare === square) {
        setSelectedSquare(null);
        setLegalMoves([]);
        return;
      }

      if (selectedSquare && legalMoves.includes(square)) {
        tryMove(selectedSquare, square);
        return;
      }

      if (belongsToCurrent) {
        selectSquare(square);
      } else {
        setSelectedSquare(null);
        setLegalMoves([]);
      }
    },
    [connected, gameState.gameOver, gameState.turn, legalMoves, selectedSquare, selectSquare, tryMove]
  );

  const handlePieceDrop = useCallback(
    (from: string, to: string) => {
      if (!connected || gameState.gameOver) return;
      tryMove(from, to);
    },
    [connected, gameState.gameOver, tryMove]
  );

  const handleNewGame = async () => {
    try {
      const data = await resetGame(player1Input.trim() || 'Player 1', player2Input.trim() || 'Player 2');
      setGameState(data);
      setSelectedSquare(null);
      setLegalMoves([]);
      setPendingPromotion(null);
      setErrorMsg('');
      setConnected(true);
    } catch {
      setConnected(false);
      setErrorMsg('Could not reset game — C++ backend server is unreachable.');
    }
  };

  return (
    <div className="app-shell">
      <main className="game-layout">
        <section className="board-column">
          {errorMsg && (
            <div className="error-banner" role="alert">
              <span>{errorMsg}</span>
              <button type="button" className="banner-close" onClick={() => setErrorMsg('')}>
                &times;
              </button>
            </div>
          )}

          <ChessBoard
            board={gameState.board}
            turn={gameState.turn}
            selectedSquare={selectedSquare}
            legalMoves={legalMoves}
            lastFrom={gameState.lastFrom}
            lastTo={gameState.lastTo}
            checkedKingSquare={gameState.checkedKingSquare}
            gameOver={gameState.gameOver}
            flipped={flipped}
            theme={theme}
            onSquareClick={handleSquareClick}
            onPieceDrop={handlePieceDrop}
          />
        </section>

        <GameSidebar
          state={gameState}
          theme={theme}
          soundEnabled={soundEnabled}
          connected={connected}
          onNewGame={handleNewGame}
          onFlipBoard={() => setFlipped((prev) => !prev)}
          onThemeChange={setTheme}
          onToggleSound={() => setSoundEnabled((prev) => !prev)}
          onRetryConnection={loadState}
          player1Input={player1Input}
          player2Input={player2Input}
          onPlayer1Change={setPlayer1Input}
          onPlayer2Change={setPlayer2Input}
        />
      </main>

      {pendingPromotion && (
        <PromotionModal
          color={pendingPromotion.color}
          classicColors={theme === 'classic'}
          onSelect={(choice) => executeMove(pendingPromotion.from, pendingPromotion.to, choice)}
          onCancel={() => setPendingPromotion(null)}
        />
      )}
    </div>
  );
}
