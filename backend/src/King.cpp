#include "King.h"
#include "Board.h"
#include <cstdlib>

King::King() : Piece('K', true, false) {}

King::King(char sym, bool white, bool moved) : Piece(sym, white, moved) {}

bool King::isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const {
    if (!Board::inBounds(row1, col1) || !Board::inBounds(row2, col2)) {
        return false;
    }

    const Piece* source = board.getPiece(row1, col1);
    if (source == nullptr || source->getColor() != color) {
        return false;
    }

    int dr = std::abs(row2 - row1);
    int dc = std::abs(col2 - col1);

    if (dr == 0 && dc == 0) {
        return false;
    }

    // Standard single-square king move
    if (dr <= 1 && dc <= 1) {
        const Piece* dest = board.getPiece(row2, col2);
        if (dest != nullptr && dest->getColor() == color) {
            return false;
        }
        return true;
    }

    // Castling validation (kingside: col 4 -> 6, queenside: col 4 -> 2)
    int homeRow = color ? 0 : 7;
    if (row1 == homeRow && col1 == 4 && row2 == homeRow && dc == 2 && !source->hasMoved) {
        bool isKingSide = (col2 == 6);
        int rookCol = isKingSide ? 7 : 0;
        const Piece* rook = board.getPiece(homeRow, rookCol);

        char expectedRookSym = color ? 'R' : 'r';
        if (rook == nullptr || rook->getColor() != color ||
            rook->getSymbol() != expectedRookSym || rook->hasMoved) {
            return false;
        }

        // Ensure squares between king and rook are empty
        int step = isKingSide ? 1 : -1;
        for (int c = col1 + step; c != rookCol; c += step) {
            if (board.getPiece(homeRow, c) != nullptr) {
                return false;
            }
        }

        // King cannot castle out of, through, or into check
        bool opponent = !color;
        if (board.isSquareAttacked(homeRow, col1, opponent) ||
            board.isSquareAttacked(homeRow, col1 + step, opponent) ||
            board.isSquareAttacked(homeRow, col2, opponent)) {
            return false;
        }

        return true;
    }

    return false;
}

char King::getSymbol() const {
    return symb;
}

bool King::getColor() const {
    return isWhite;
}

Piece* King::clone() const {
    return new King(symb, isWhite, hasMoved);
}

King::~King() {}
