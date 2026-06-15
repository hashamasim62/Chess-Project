#include "Player.h"
#include <cctype>
#include <iostream>
#include <stdexcept>

Player::Player() : name("Player"), isWhite(true) {}

Player::Player(const std::string& n, bool white) : name(n), isWhite(white) {}

bool Player::getColor() const {
    return isWhite;
}

std::string Player::getName() const {
    return name;
}

void Player::setName(const std::string& n) {
    if (!n.empty()) {
        name = n;
    }
}

bool Player::parseSquare(const std::string& sq, int& row, int& col) {
    if (sq.size() != 2) {
        return false;
    }
    char file = static_cast<char>(std::tolower(static_cast<unsigned char>(sq[0])));
    char rank = sq[1];
    col = file - 'a';
    row = rank - '1';
    return Board::inBounds(row, col);
}

std::string Player::formatSquare(int row, int col) {
    std::string s;
    s.push_back(static_cast<char>('a' + col));
    s.push_back(static_cast<char>('1' + row));
    return s;
}

bool Player::makeMove(const std::string& from, const std::string& to, Board& board, bool color,
                      char promotionChoice) {
    int row1, col1, row2, col2;
    if (!parseSquare(from, row1, col1) || !parseSquare(to, row2, col2)) {
        std::cout << "===Invalid input or out of bounds===\n";
        return false;
    }

    const Piece* moving = board.getPiece(row1, col1);
    if (moving == nullptr) {
        std::cout << "===No piece at " << from << "===\n";
        return false;
    }

    if (moving->getColor() != color) {
        std::cout << "===No friendly piece at " << from << "===\n";
        return false;
    }

    if (!moving->isValid(col1, row1, col2, row2, board, color)) {
        std::cout << "===Illegal move (piece rules)===\n";
        return false;
    }

    if (!board.canEscape(row1, col1, row2, col2, color)) {
        std::cout << "===Illegal move (leaves your King in check)===\n";
        return false;
    }

    char sym = moving->getSymbol();
    bool needsPromotion = (sym == 'P' && row2 == 7) || (sym == 'p' && row2 == 0);
    char promo = promotionChoice;

    if (needsPromotion && promo == '\0') {
        std::cout << "===Pawn Promotion===\n";
        int choice = 0;
        while (true) {
            try {
                std::cout << "Choose piece to promote to (1-Queen, 2-Rook, 3-Bishop, 4-Knight): ";
                std::cin >> choice;
                if (std::cin.fail()) {
                    throw std::invalid_argument("Invalid input type");
                }
                if (choice < 1 || choice > 4) {
                    throw std::invalid_argument("Invalid choice (must be 1-4)");
                }
                std::cin.ignore(1000, '\n');
                break;
            } catch (const std::invalid_argument& e) {
                std::cout << e.what() << ", try again...\n";
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }
        }
        static const char promoMap[] = {' ', 'Q', 'R', 'B', 'N'};
        promo = promoMap[choice];
    }

    bool wasEnPassant = false;
    bool wasCastling = false;
    board.applyMove(row1, col1, row2, col2, color, wasEnPassant, wasCastling, needsPromotion ? promo : '\0');

    std::cout << "\n\n";
    board.display();

    if (board.isInCheck(!color)) {
        std::cout << "\n\t\t=== " << (!color ? "Green" : "Red") << " King is in CHECK! ===\n";
    }

    return true;
}

Player::~Player() {}
