#pragma once

class Board; // Forward declaration

// Base class representing any chess piece
class Piece {
protected:
    char symb;
    bool isWhite;

public:
    bool hasMoved;

    Piece();
    Piece(char sym, bool white, bool moved = false);

    virtual bool isValid(int col1, int row1, int col2, int row2, const Board& board, bool color) const;
    virtual char getSymbol() const;
    virtual bool getColor() const;
    virtual Piece* clone() const = 0;

    virtual ~Piece();
};
