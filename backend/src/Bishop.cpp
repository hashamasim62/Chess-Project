#include "Bishop.h"
#include "Board.h"
#include <cstdlib>

Bishop::Bishop() : Piece('B', true, false) {}

Bishop::Bishop(char sym, bool white, bool moved) : Piece(sym, white, moved) {}

bool Bishop::isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const {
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

    if (std::abs(row2 - row1) != std::abs(col2 - col1)) {
        return false;
    }

    int rowStep = (row2 > row1) ? 1 : -1;
    int colStep = (col2 > col1) ? 1 : -1;

    int r = row1 + rowStep;
    int c = col1 + colStep;
    while (r != row2 && c != col2) {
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

char Bishop::getSymbol() const {
    return symb;
}

bool Bishop::getColor() const {
    return isWhite;
}

Piece* Bishop::clone() const {
    return new Bishop(symb, isWhite, hasMoved);
}

Bishop::~Bishop() {}
