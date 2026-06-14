#pragma once

#include "Piece.h"
#include <utility>
#include <vector>

struct SquareCoord {
    int row;
    int col;
};

class Board {
private:
    Piece* grid[8][8];
    int whiteKingRow;
    int whiteKingCol;
    int blackKingRow;
    int blackKingCol;

    // En passant tracking (opponent pawn that just moved two squares)
    int lastDoublePawnRow;
    int lastDoublePawnCol;
    bool lastDoublePawnColor;

    void clear();
    void copyFrom(const Board& other);

public:
    Board();
    Board(const Board& other);
    Board& operator=(const Board& other);
    ~Board();

    static bool inBounds(int row, int col);

    void initializeBoard();
    void display() const;
    void displayWithHighlights(const std::vector<SquareCoord>& highlights) const;

    Piece* getPiece(int row, int col);
    const Piece* getPiece(int row, int col) const;
    void setPiece(int row, int col, Piece* piece);

    int getKingRow(bool isWhite) const;
    int getKingCol(bool isWhite) const;
    void setKingPos(bool isWhite, int row, int col);

    int getLastDoublePawnRow() const;
    int getLastDoublePawnCol() const;
    bool getLastDoublePawnColor() const;
    void setLastDoublePawn(int row, int col, bool color);
    void clearLastDoublePawn();

    bool isSquareAttacked(int row, int col, bool byColor) const;
    bool isInCheck(bool color) const;
    bool canEscape(int row1, int col1, int row2, int col2, bool color) const;
    bool hasAnyLegalMove(bool color) const;
    bool isCheckmate(bool color) const;
    bool isStalemate(bool color) const;

    std::vector<SquareCoord> getLegalMoves(int row, int col, bool color) const;
    bool isEnPassantMove(int row1, int col1, int row2, int col2, bool color) const;

    // Executes a validated move on the board (does not handle promotion prompt).
    // Returns symbol of captured piece (or '\0' if none).
    char applyMove(int row1, int col1, int row2, int col2, bool color,
                   bool& outWasEnPassant, bool& outWasCastling,
                   char promotionChoice = '\0');
};
