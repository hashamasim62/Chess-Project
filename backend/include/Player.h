#pragma once

#include "Board.h"
#include <string>

class Player {
private:
    std::string name;
    bool isWhite;

public:
    Player();
    Player(const std::string& n, bool white);

    bool getColor() const;
    std::string getName() const;
    void setName(const std::string& n);

    // Parses algebraic square (e.g. "e2") into 0-based (row, col)
    static bool parseSquare(const std::string& sq, int& row, int& col);
    static std::string formatSquare(int row, int col);

    bool makeMove(const std::string& from, const std::string& to, Board& board, bool color,
                  char promotionChoice = 'Q');

    ~Player();
};
