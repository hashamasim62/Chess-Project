#include "Knight.h"
#include "Board.h"
#include <cstdlib>

Knight::Knight() : Piece('N', true, false) {}

Knight::Knight(char sym, bool white, bool moved) : Piece(sym, white, moved) {}

bool Knight::isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const {
    if (!Board::inBounds(row1, col1) || !Board::inBounds(row2, col2)) {
        return false;
    }

    const Piece* source = board.getPiece(row1, col1);
    if (source == nullptr || source->getColor() != color) {
        return false;
    }

    int dr = std::abs(row2 - row1);
    int dc = std::abs(col2 - col1);

    if (!((dr == 2 && dc == 1) || (dr == 1 && dc == 2))) {
        return false;
    }

    const Piece* dest = board.getPiece(row2, col2);
    if (dest != nullptr && dest->getColor() == color) {
        return false;
    }

    return true;
}

char Knight::getSymbol() const {
    return symb;
}

bool Knight::getColor() const {
    return isWhite;
}

Piece* Knight::clone() const {
    return new Knight(symb, isWhite, hasMoved);
}

Knight::~Knight() {}
