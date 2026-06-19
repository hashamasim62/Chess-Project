import React from 'react';
import { ChessPieceSvg, PIECE_NAMES } from '../utils/pieces.jsx';

const PROMOTION_OPTIONS = ['Q', 'R', 'B', 'N'];

export default function PromotionModal({ color, classicColors, onSelect, onCancel }) {
  const isWhite = color === 'white';

  return (
    <div className="modal-backdrop" role="dialog" aria-modal="true" aria-label="Pawn Promotion">
      <div className="promotion-modal">
        <h3>Promote Pawn</h3>
        <p>Choose a piece for your promoted {isWhite ? 'White' : 'Black'} pawn:</p>
        <div className="promotion-grid">
          {PROMOTION_OPTIONS.map((opt) => {
            const sym = isWhite ? opt : opt.toLowerCase();
            return (
              <button
                key={opt}
                type="button"
                className="promotion-btn"
                onClick={() => onSelect(opt)}
              >
                <ChessPieceSvg symbol={sym} classicColors={classicColors} size="48px" />
                <span>{PIECE_NAMES[opt.toLowerCase()]}</span>
              </button>
            );
          })}
        </div>
        <button type="button" className="btn btn-ghost" onClick={onCancel}>
          Cancel
        </button>
      </div>
    </div>
  );
}
