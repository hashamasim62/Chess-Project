export type Color = 'white' | 'black';
export type Theme = 'wood' | 'midnight' | 'classic';
export type Board = (string | null)[][];

export interface MoveRecord {
  from: string;
  to: string;
  piece: string;
  captured: string;
  isCheck: boolean;
  isCheckmate: boolean;
  isCastling: boolean;
  isEnPassant: boolean;
  notation: string;
}

export interface GameState {
  turn: Color;
  inCheck: boolean;
  checkedKingSquare: string;
  gameOver: boolean;
  winner: string;
  endReason: string;
  player1: string;
  player2: string;
  lastFrom: string;
  lastTo: string;
  board: Board;
  capturedByWhite: string[];
  capturedByBlack: string[];
  history: Pick<MoveRecord, 'notation'>[];
}

export interface MoveResponse {
  ok: boolean;
  move?: MoveRecord;
  state: GameState;
  error?: string;
  needsPromotion?: boolean;
}
