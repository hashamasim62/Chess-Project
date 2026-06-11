#include "Pawn.h"
#include "Board.h"
#include <cstdlib>

Pawn::Pawn() : Piece('P', true, false) {}

Pawn::Pawn(char sym, bool white, bool moved) : Piece(sym, white, moved) {}

bool Pawn::isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const {
    if (!Board::inBounds(row1, col1) || !Board::inBounds(row2, col2)) {
        return false;
    }

    const Piece* source = board.getPiece(row1, col1);
    if (source == nullptr || source->getColor() != color) {
        return false;
    }

    if (row1 == row2 && col1 == col2) {
        return false;
    }

    int dir = color ? 1 : -1;       // White/Green moves up (row 1 -> 7), Black/Red moves down (row 6 -> 0)
    int startRow = color ? 1 : 6;
    int dr = row2 - row1;
    int dc = col2 - col1;

    const Piece* dest = board.getPiece(row2, col2);

    // Forward movement (no capture)
    if (dc == 0) {
        if (dr == dir && dest == nullptr) {
            return true;
        }
        if (dr == 2 * dir && row1 == startRow) {
            const Piece* mid = board.getPiece(row1 + dir, col1);
            if (mid == nullptr && dest == nullptr) {
                return true;
            }
        }
        return false;
    }

    // Diagonal capture or en passant
    if (std::abs(dc) == 1 && dr == dir) {
        if (dest != nullptr) {
            return dest->getColor() != color;
        }

        // En passant check: opponent pawn just double-stepped to (row1, col2)
        const Piece* adjacent = board.getPiece(row1, col2);
        if (adjacent != nullptr && adjacent->getColor() != color &&
            (adjacent->getSymbol() == 'P' || adjacent->getSymbol() == 'p') &&
            board.getLastDoublePawnRow() == row1 &&
            board.getLastDoublePawnCol() == col2 &&
            board.getLastDoublePawnColor() == adjacent->getColor()) {
            return true;
        }
    }

    return false;
}

char Pawn::getSymbol() const {
    return symb;
}

bool Pawn::getColor() const {
    return isWhite;
}

Piece* Pawn::clone() const {
    return new Pawn(symb, isWhite, hasMoved);
}

Pawn::~Pawn() {}
