#include "Queen.h"
#include "Board.h"
#include <cstdlib>

Queen::Queen() : Piece('Q', true, false) {}

Queen::Queen(char sym, bool white, bool moved) : Piece(sym, white, moved) {}

bool Queen::isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const {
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

    int dr = row2 - row1;
    int dc = col2 - col1;
    bool straight = (row1 == row2 || col1 == col2);
    bool diagonal = (std::abs(dr) == std::abs(dc));

    if (!straight && !diagonal) {
        return false;
    }

    int rowStep = (dr == 0) ? 0 : (dr > 0 ? 1 : -1);
    int colStep = (dc == 0) ? 0 : (dc > 0 ? 1 : -1);

    int r = row1 + rowStep;
    int c = col1 + colStep;
    while (r != row2 || c != col2) {
        if (board.getPiece(r, c) != nullptr) {
            return false;
        }
        r += rowStep;
        c += colStep;
    }

    const Piece* dest = board.getPiece(row2, col2);
    if (dest != nullptr && dest->getColor() == color) {
        return false;
    }

    return true;
}

char Queen::getSymbol() const {
    return symb;
}

bool Queen::getColor() const {
    return isWhite;
}

Piece* Queen::clone() const {
    return new Queen(symb, isWhite, hasMoved);
}

Queen::~Queen() {}
