#include "Piece.h"

Piece::Piece() : symb(' '), isWhite(true), hasMoved(false) {}

Piece::Piece(char sym, bool white, bool moved)
    : symb(sym), isWhite(white), hasMoved(moved) {}

bool Piece::isValid(int /*col1*/, int /*row1*/, int /*col2*/, int /*row2*/, const Board& /*board*/, bool /*color*/) const {
    return false;
}

char Piece::getSymbol() const {
    return symb;
}

bool Piece::getColor() const {
    return isWhite;
}

Piece::~Piece() {}
