import { useState } from 'react';
import type { Board, Color, Theme } from '../types';
import { ChessPieceSvg, isWhitePiece } from '../utils/pieces.jsx';

const FILES = ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'];

function toSquare(row: number, col: number) {
  return `${FILES[col]}${row + 1}`;
}

interface ChessBoardProps {
  board: Board;
  turn: Color;
  selectedSquare: string | null;
  legalMoves: string[];
  lastFrom: string;
  lastTo: string;
  checkedKingSquare: string;
  gameOver: boolean;
  flipped: boolean;
  theme: Theme;
  onSquareClick: (square: string, piece: string | null) => void;
  onPieceDrop: (from: string, to: string) => void;
}

export default function ChessBoard({
  board,
  turn,
  selectedSquare,
  legalMoves,
  lastFrom,
  lastTo,
  checkedKingSquare,
  gameOver,
  flipped,
  theme,
  onSquareClick,
  onPieceDrop,
}: ChessBoardProps) {
  const [dragOverSquare, setDragOverSquare] = useState<string | null>(null);
  const classicColors = theme === 'classic';
  const legalSet = new Set(legalMoves);

  const rowOrder = flipped ? [0, 1, 2, 3, 4, 5, 6, 7] : [7, 6, 5, 4, 3, 2, 1, 0];
  const colOrder = flipped ? [7, 6, 5, 4, 3, 2, 1, 0] : [0, 1, 2, 3, 4, 5, 6, 7];

  return (
    <div className={`board-wrapper theme-${theme}`}>
      <div className="chess-board" role="grid" aria-label="Chess board">
        {rowOrder.map((row, visualRowIdx) =>
          colOrder.map((col, visualColIdx) => {
            const square = toSquare(row, col);
            const piece = board?.[row]?.[col] || null;
            const isLight = (row + col) % 2 === 1;
            const isSelected = selectedSquare === square;
            const isLegal = legalSet.has(square);
            const isLastMove = square === lastFrom || square === lastTo;
            const isKingInCheck = square === checkedKingSquare;
            const isDragOver = dragOverSquare === square;
            const canDrag =
              !gameOver &&
              piece &&
              ((turn === 'white' && isWhitePiece(piece)) ||
                (turn === 'black' && !isWhitePiece(piece)));

            const classes = [
              'square',
              isLight ? 'square-light' : 'square-dark',
              isLastMove ? 'square-last-move' : '',
              isSelected ? 'square-selected' : '',
              isKingInCheck ? 'square-check' : '',
              isDragOver ? 'square-drag-over' : '',
            ]
              .filter(Boolean)
              .join(' ');

            return (
              <div
                key={square}
                className={classes}
                role="gridcell"
                aria-label={`Square ${square}${piece ? ` with ${piece}` : ''}`}
                data-square={square}
                onClick={() => onSquareClick(square, piece)}
                onDragOver={(e) => {
                  if (legalSet.has(square) || canDrag) {
                    e.preventDefault();
                    setDragOverSquare(square);
                  }
                }}
                onDragLeave={() => {
                  if (dragOverSquare === square) {
                    setDragOverSquare(null);
                  }
                }}
                onDrop={(e) => {
                  e.preventDefault();
                  setDragOverSquare(null);
                  const fromSquare = e.dataTransfer.getData('text/plain');
                  if (fromSquare && fromSquare !== square) {
                    onPieceDrop(fromSquare, square);
                  }
                }}
              >
                {visualColIdx === 0 && (
                  <span className="coord coord-rank">{row + 1}</span>
                )}
                {visualRowIdx === 7 && (
                  <span className="coord coord-file">{FILES[col].toUpperCase()}</span>
                )}

                {piece && (
                  <div
                    className={`piece-holder ${canDrag ? 'piece-draggable' : ''}`}
                    draggable={Boolean(canDrag)}
                    onDragStart={(e) => {
                      e.dataTransfer.setData('text/plain', square);
                      e.dataTransfer.effectAllowed = 'move';
                      if (selectedSquare !== square) {
                        onSquareClick(square, piece);
                      }
                    }}
                  >
                    <ChessPieceSvg symbol={piece} classicColors={classicColors} />
                  </div>
                )}

                {isLegal && !piece && <span className="legal-dot" />}
                {isLegal && piece && <span className="legal-capture-ring" />}
              </div>
            );
          })
        )}
      </div>
    </div>
  );
}
