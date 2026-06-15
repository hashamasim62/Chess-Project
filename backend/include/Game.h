#pragma once

#include "Board.h"
#include "Player.h"
#include <string>
#include <vector>

struct MoveRecord {
    std::string from;
    std::string to;
    char piece;
    char captured;
    char promotion;
    bool isWhite;
    bool isCheck;
    bool isCheckmate;
    bool isCastling;
    bool isEnPassant;
    std::string notation;
};

struct MoveResult {
    bool ok;
    std::string error;
    bool needsPromotion;
    MoveRecord record;
};

class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    bool isWhiteTurn;
    bool gameOver;
    std::string winner;     // "white", "black", "draw", or ""
    std::string endReason;  // "checkmate", "stalemate", or ""
    std::string lastFrom;
    std::string lastTo;
    std::vector<MoveRecord> history;
    std::vector<char> capturedByWhite;
    std::vector<char> capturedByBlack;

    std::string buildNotation(char piece, const std::string& from, const std::string& to,
                              char captured, char promotion, bool isCastling,
                              bool isCheck, bool isCheckmate) const;
    void updateGameStatus();
    static std::string jsonEscape(const std::string& s);

public:
    Game();
    Game(const std::string& p1Name, const std::string& p2Name);
    ~Game();

    // Console mode (original semester project flow)
    void startGame();
    bool switchTurn();
    void play();
    bool checkGameOver();

    // API / engine mode (used by React frontend)
    void reset(const std::string& p1Name = "", const std::string& p2Name = "");
    MoveResult makeApiMove(const std::string& from, const std::string& to, char promotion = '\0');
    std::vector<std::string> getLegalMoveSquares(const std::string& from) const;

    std::string toJson() const;
    std::string legalMovesToJson(const std::string& from) const;
};
