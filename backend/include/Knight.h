#pragma once

#include "Piece.h"

class Knight : public Piece {
public:
    Knight();
    Knight(char sym, bool white, bool moved = false);

    bool isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const override;
    char getSymbol() const override;
    bool getColor() const override;
    Piece* clone() const override;

    ~Knight() override;
};
