#include "Game.h"
#include <cctype>
#include <iostream>
#include <sstream>

Game::Game()
    : player1(nullptr), player2(nullptr), isWhiteTurn(true), gameOver(false) {
    std::string name;
    std::cout << "\nEnter Player 1 Name (Green / White): ";
    std::getline(std::cin, name);
    player1 = new Player(name.empty() ? "Player 1" : name, true);

    std::cout << "Enter Player 2 Name (Red / Black): ";
    std::getline(std::cin, name);
    player2 = new Player(name.empty() ? "Player 2" : name, false);

    board.initializeBoard();
}

Game::Game(const std::string& p1Name, const std::string& p2Name)
    : player1(new Player(p1Name.empty() ? "Player 1" : p1Name, true)),
      player2(new Player(p2Name.empty() ? "Player 2" : p2Name, false)),
      isWhiteTurn(true), gameOver(false) {
    board.initializeBoard();
}

Game::~Game() {
    delete player1;
    delete player2;
    player1 = nullptr;
    player2 = nullptr;
}

void Game::reset(const std::string& p1Name, const std::string& p2Name) {
    if (!p1Name.empty()) player1->setName(p1Name);
    if (!p2Name.empty()) player2->setName(p2Name);

    board.initializeBoard();
    isWhiteTurn = true;
    gameOver = false;
    winner.clear();
    endReason.clear();
    lastFrom.clear();
    lastTo.clear();
    history.clear();
    capturedByWhite.clear();
    capturedByBlack.clear();
}

void Game::startGame() {
    board.initializeBoard();
    board.display();

    while (true) {
        if (!checkGameOver()) {
            play();
        } else {
            break;
        }
    }
}

bool Game::switchTurn() {
    return isWhiteTurn;
}

void Game::play() {
    std::string from, to;
    Player* current = isWhiteTurn ? player1 : player2;
    std::string label = isWhiteTurn ? "Green" : "Red";
    bool moved = false;

    do {
        std::cout << "\n" << label << " Player (" << current->getName() << ")'s Turn\n";
        if (board.isInCheck(isWhiteTurn)) {
            std::cout << "*** Your King is in CHECK - you must get out of check! ***\n";
        }

        std::cout << "\nEnter Starting Location (e.g. e2): ";
        std::getline(std::cin, from);

        int row1, col1;
        if (Player::parseSquare(from, row1, col1)) {
            auto highlights = board.getLegalMoves(row1, col1, isWhiteTurn);
            board.displayWithHighlights(highlights);
        }

        std::cout << "Enter Destination (e.g. e4): ";
        std::getline(std::cin, to);

        moved = current->makeMove(from, to, board, isWhiteTurn, '\0');
        if (!moved) {
            std::cout << "Try again...\n";
        }
    } while (!moved);

    isWhiteTurn = !isWhiteTurn;
}

bool Game::checkGameOver() {
    if (board.isCheckmate(true)) {
        std::cout << "\n\n====== CHECKMATE ======\n";
        std::cout << "Red Player (" << player2->getName() << ") Wins!\n";
        gameOver = true;
        winner = "black";
        endReason = "checkmate";
        return true;
    }

    if (board.isCheckmate(false)) {
        std::cout << "\n\n====== CHECKMATE ======\n";
        std::cout << "Green Player (" << player1->getName() << ") Wins!\n";
        gameOver = true;
        winner = "white";
        endReason = "checkmate";
        return true;
    }

    if (board.isStalemate(isWhiteTurn)) {
        std::cout << "\n\n====== STALEMATE ======\n";
        std::cout << "Game ends in a draw!\n";
        gameOver = true;
        winner = "draw";
        endReason = "stalemate";
        return true;
    }

    return false;
}

std::string Game::buildNotation(char piece, const std::string& from, const std::string& to,
                                char captured, char promotion, bool isCastling,
                                bool isCheck, bool isCheckmate) const {
    std::string note;
    if (isCastling) {
        note = (to[0] == 'g') ? "O-O" : "O-O-O";
    } else {
        char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(piece)));
        if (upper != 'P') {
            note.push_back(upper);
        } else if (captured != '\0') {
            note.push_back(from[0]);
        }
        if (captured != '\0') {
            note.push_back('x');
        }
        note += to;
        if (promotion != '\0') {
            note.push_back('=');
            note.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(promotion))));
        }
    }

    if (isCheckmate) {
        note.push_back('#');
    } else if (isCheck) {
        note.push_back('+');
    }
    return note;
}

void Game::updateGameStatus() {
    if (board.isCheckmate(isWhiteTurn)) {
        gameOver = true;
        winner = isWhiteTurn ? "black" : "white";
        endReason = "checkmate";
    } else if (board.isStalemate(isWhiteTurn)) {
        gameOver = true;
        winner = "draw";
        endReason = "stalemate";
    } else {
        gameOver = false;
        winner.clear();
        endReason.clear();
    }
}

MoveResult Game::makeApiMove(const std::string& from, const std::string& to, char promotion) {
    MoveResult res{};
    res.ok = false;
    res.needsPromotion = false;

    if (gameOver) {
        res.error = "Game is already over. Start a new game to play again.";
        return res;
    }

    int row1, col1, row2, col2;
    if (!Player::parseSquare(from, row1, col1) || !Player::parseSquare(to, row2, col2)) {
        res.error = "Invalid square coordinates.";
        return res;
    }

    const Piece* moving = board.getPiece(row1, col1);
    if (moving == nullptr) {
        res.error = "No piece at " + from + ".";
        return res;
    }

    if (moving->getColor() != isWhiteTurn) {
        res.error = std::string("It is ") + (isWhiteTurn ? "White" : "Black") + "'s turn.";
        return res;
    }

    if (!moving->isValid(col1, row1, col2, row2, board, isWhiteTurn)) {
        res.error = "Illegal move according to piece rules.";
        return res;
    }

    if (!board.canEscape(row1, col1, row2, col2, isWhiteTurn)) {
        res.error = "Illegal move: leaves your King in check.";
        return res;
    }

    char pieceSym = moving->getSymbol();
    bool isPromotion = (pieceSym == 'P' && row2 == 7) || (pieceSym == 'p' && row2 == 0);
    char normalizedPromo = '\0';
    if (isPromotion) {
        char up = static_cast<char>(std::toupper(static_cast<unsigned char>(promotion)));
        if (up != 'Q' && up != 'R' && up != 'B' && up != 'N') {
            res.needsPromotion = true;
            res.error = "Promotion piece required (Q, R, B, or N).";
            return res;
        }
        normalizedPromo = up;
    }

    bool moverIsWhite = isWhiteTurn;
    bool wasEnPassant = false;
    bool wasCastling = false;
    char captured = board.applyMove(row1, col1, row2, col2, moverIsWhite,
                                    wasEnPassant, wasCastling, normalizedPromo);

    if (captured != '\0') {
        if (moverIsWhite) {
            capturedByWhite.push_back(captured);
        } else {
            capturedByBlack.push_back(captured);
        }
    }

    lastFrom = Player::formatSquare(row1, col1);
    lastTo = Player::formatSquare(row2, col2);
    isWhiteTurn = !isWhiteTurn;
    updateGameStatus();

    bool oppInCheck = board.isInCheck(isWhiteTurn);
    bool oppCheckmated = (endReason == "checkmate");

    MoveRecord rec{};
    rec.from = lastFrom;
    rec.to = lastTo;
    rec.piece = pieceSym;
    rec.captured = captured;
    rec.promotion = normalizedPromo;
    rec.isWhite = moverIsWhite;
    rec.isCheck = oppInCheck;
    rec.isCheckmate = oppCheckmated;
    rec.isCastling = wasCastling;
    rec.isEnPassant = wasEnPassant;
    rec.notation = buildNotation(pieceSym, lastFrom, lastTo, captured, normalizedPromo,
                                 wasCastling, oppInCheck, oppCheckmated);

    history.push_back(rec);

    res.ok = true;
    res.record = rec;
    return res;
}

std::vector<std::string> Game::getLegalMoveSquares(const std::string& from) const {
    std::vector<std::string> squares;
    if (gameOver) return squares;

    int row, col;
    if (!Player::parseSquare(from, row, col)) return squares;

    auto coords = board.getLegalMoves(row, col, isWhiteTurn);
    squares.reserve(coords.size());
    for (const auto& sq : coords) {
        squares.push_back(Player::formatSquare(sq.row, sq.col));
    }
    return squares;
}

std::string Game::jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:   out.push_back(c); break;
        }
    }
    return out;
}

std::string Game::legalMovesToJson(const std::string& from) const {
    auto squares = getLegalMoveSquares(from);
    std::ostringstream oss;
    oss << "{\"from\":\"" << jsonEscape(from) << "\",\"moves\":[";
    for (size_t i = 0; i < squares.size(); i++) {
        if (i > 0) oss << ",";
        oss << "\"" << squares[i] << "\"";
    }
    oss << "]}";
    return oss.str();
}

std::string Game::toJson() const {
    std::ostringstream oss;
    bool inCheck = board.isInCheck(isWhiteTurn);
    std::string checkedKingSquare;
    if (inCheck) {
        checkedKingSquare = Player::formatSquare(
            board.getKingRow(isWhiteTurn),
            board.getKingCol(isWhiteTurn)
        );
    }

    oss << "{";
    oss << "\"turn\":\"" << (isWhiteTurn ? "white" : "black") << "\",";
    oss << "\"inCheck\":" << (inCheck ? "true" : "false") << ",";
    oss << "\"checkedKingSquare\":\"" << checkedKingSquare << "\",";
    oss << "\"gameOver\":" << (gameOver ? "true" : "false") << ",";
    oss << "\"winner\":\"" << jsonEscape(winner) << "\",";
    oss << "\"endReason\":\"" << jsonEscape(endReason) << "\",";
    oss << "\"player1\":\"" << jsonEscape(player1->getName()) << "\",";
    oss << "\"player2\":\"" << jsonEscape(player2->getName()) << "\",";
    oss << "\"lastFrom\":\"" << lastFrom << "\",";
    oss << "\"lastTo\":\"" << lastTo << "\",";

    // Board matrix: board[row][col], row 0 = rank 1, row 7 = rank 8
    oss << "\"board\":[";
    for (int r = 0; r < 8; r++) {
        if (r > 0) oss << ",";
        oss << "[";
        for (int c = 0; c < 8; c++) {
            if (c > 0) oss << ",";
            const Piece* p = board.getPiece(r, c);
            if (p == nullptr) {
                oss << "null";
            } else {
                oss << "\"" << p->getSymbol() << "\"";
            }
        }
        oss << "]";
    }
    oss << "],";

    // Captured pieces
    oss << "\"capturedByWhite\":[";
    for (size_t i = 0; i < capturedByWhite.size(); i++) {
        if (i > 0) oss << ",";
        oss << "\"" << capturedByWhite[i] << "\"";
    }
    oss << "],\"capturedByBlack\":[";
    for (size_t i = 0; i < capturedByBlack.size(); i++) {
        if (i > 0) oss << ",";
        oss << "\"" << capturedByBlack[i] << "\"";
    }
    oss << "],";

    // Move history
    oss << "\"history\":[";
    for (size_t i = 0; i < history.size(); i++) {
        const auto& m = history[i];
        if (i > 0) oss << ",";
        oss << "{";
        oss << "\"from\":\"" << m.from << "\",";
        oss << "\"to\":\"" << m.to << "\",";
        oss << "\"piece\":\"" << m.piece << "\",";
        oss << "\"captured\":\"" << (m.captured ? std::string(1, m.captured) : "") << "\",";
        oss << "\"promotion\":\"" << (m.promotion ? std::string(1, m.promotion) : "") << "\",";
        oss << "\"color\":\"" << (m.isWhite ? "white" : "black") << "\",";
        oss << "\"isCheck\":" << (m.isCheck ? "true" : "false") << ",";
        oss << "\"isCheckmate\":" << (m.isCheckmate ? "true" : "false") << ",";
        oss << "\"isCastling\":" << (m.isCastling ? "true" : "false") << ",";
        oss << "\"isEnPassant\":" << (m.isEnPassant ? "true" : "false") << ",";
        oss << "\"notation\":\"" << jsonEscape(m.notation) << "\"";
        oss << "}";
    }
    oss << "]";

    oss << "}";
    return oss.str();
}
