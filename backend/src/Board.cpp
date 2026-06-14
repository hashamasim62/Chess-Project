#include "Board.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include <cctype>
#include <cstdlib>
#include <iostream>

#define ANSI_RED   "\033[31m"
#define ANSI_GREEN "\033[32m"
#define ANSI_CYAN  "\033[36m"
#define ANSI_RESET "\033[0m"

Board::Board()
    : whiteKingRow(0), whiteKingCol(4),
      blackKingRow(7), blackKingCol(4),
      lastDoublePawnRow(-1), lastDoublePawnCol(-1), lastDoublePawnColor(false) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = nullptr;
        }
    }
}

Board::Board(const Board& other)
    : whiteKingRow(other.whiteKingRow), whiteKingCol(other.whiteKingCol),
      blackKingRow(other.blackKingRow), blackKingCol(other.blackKingCol),
      lastDoublePawnRow(other.lastDoublePawnRow),
      lastDoublePawnCol(other.lastDoublePawnCol),
      lastDoublePawnColor(other.lastDoublePawnColor) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = other.grid[i][j] ? other.grid[i][j]->clone() : nullptr;
        }
    }
}

Board& Board::operator=(const Board& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

Board::~Board() {
    clear();
}

void Board::clear() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            delete grid[i][j];
            grid[i][j] = nullptr;
        }
    }
}

void Board::copyFrom(const Board& other) {
    whiteKingRow = other.whiteKingRow;
    whiteKingCol = other.whiteKingCol;
    blackKingRow = other.blackKingRow;
    blackKingCol = other.blackKingCol;
    lastDoublePawnRow = other.lastDoublePawnRow;
    lastDoublePawnCol = other.lastDoublePawnCol;
    lastDoublePawnColor = other.lastDoublePawnColor;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = other.grid[i][j] ? other.grid[i][j]->clone() : nullptr;
        }
    }
}

bool Board::inBounds(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

void Board::initializeBoard() {
    clear();

    // White / Green pieces on rows 0 and 1 (ranks 1 and 2)
    grid[0][0] = new Rook('R', true);
    grid[0][1] = new Knight('N', true);
    grid[0][2] = new Bishop('B', true);
    grid[0][3] = new Queen('Q', true);
    grid[0][4] = new King('K', true);
    grid[0][5] = new Bishop('B', true);
    grid[0][6] = new Knight('N', true);
    grid[0][7] = new Rook('R', true);
    for (int j = 0; j < 8; j++) {
        grid[1][j] = new Pawn('P', true);
    }

    // Black / Red pieces on rows 6 and 7 (ranks 7 and 8)
    for (int j = 0; j < 8; j++) {
        grid[6][j] = new Pawn('p', false);
    }
    grid[7][0] = new Rook('r', false);
    grid[7][1] = new Knight('n', false);
    grid[7][2] = new Bishop('b', false);
    grid[7][3] = new Queen('q', false);
    grid[7][4] = new King('k', false);
    grid[7][5] = new Bishop('b', false);
    grid[7][6] = new Knight('n', false);
    grid[7][7] = new Rook('r', false);

    whiteKingRow = 0;
    whiteKingCol = 4;
    blackKingRow = 7;
    blackKingCol = 4;
    clearLastDoublePawn();
}

void Board::display() const {
    displayWithHighlights({});
}

void Board::displayWithHighlights(const std::vector<SquareCoord>& highlights) const {
    bool isHighlighted[8][8] = {};
    for (const auto& sq : highlights) {
        if (inBounds(sq.row, sq.col)) {
            isHighlighted[sq.row][sq.col] = true;
        }
    }

    std::cout << "    A       B       C       D       E       F       G       H\n";
    for (int i = 7; i >= 0; i--) {
        for (int j = 0; j < 8; j++) {
            std::cout << "+-------";
        }
        std::cout << "+\n";

        for (int k = 0; k < 8; k++) {
            if (grid[i][k] != nullptr) {
                char sym = grid[i][k]->getSymbol();
                const char* colorCode = grid[i][k]->getColor() ? ANSI_GREEN : ANSI_RED;
                if (isHighlighted[i][k]) {
                    std::cout << "|  " << ANSI_CYAN << "[" << colorCode << sym << ANSI_CYAN << "]" << ANSI_RESET << "  ";
                } else {
                    std::cout << "|   " << colorCode << sym << ANSI_RESET << "   ";
                }
            } else if (isHighlighted[i][k]) {
                std::cout << "|   " << ANSI_CYAN << "*" << ANSI_RESET << "   ";
            } else {
                std::cout << "|       ";
            }
        }
        std::cout << "|  " << (i + 1) << "\n";
    }
    for (int j = 0; j < 8; j++) {
        std::cout << "+-------";
    }
    std::cout << "+\n";
}

Piece* Board::getPiece(int row, int col) {
    if (!inBounds(row, col)) return nullptr;
    return grid[row][col];
}

const Piece* Board::getPiece(int row, int col) const {
    if (!inBounds(row, col)) return nullptr;
    return grid[row][col];
}

void Board::setPiece(int row, int col, Piece* piece) {
    if (inBounds(row, col)) {
        grid[row][col] = piece;
    }
}

int Board::getKingRow(bool isWhite) const {
    return isWhite ? whiteKingRow : blackKingRow;
}

int Board::getKingCol(bool isWhite) const {
    return isWhite ? whiteKingCol : blackKingCol;
}

void Board::setKingPos(bool isWhite, int row, int col) {
    if (isWhite) {
        whiteKingRow = row;
        whiteKingCol = col;
    } else {
        blackKingRow = row;
        blackKingCol = col;
    }
}

int Board::getLastDoublePawnRow() const { return lastDoublePawnRow; }
int Board::getLastDoublePawnCol() const { return lastDoublePawnCol; }
bool Board::getLastDoublePawnColor() const { return lastDoublePawnColor; }

void Board::setLastDoublePawn(int row, int col, bool color) {
    lastDoublePawnRow = row;
    lastDoublePawnCol = col;
    lastDoublePawnColor = color;
}

void Board::clearLastDoublePawn() {
    lastDoublePawnRow = -1;
    lastDoublePawnCol = -1;
    lastDoublePawnColor = false;
}

bool Board::isSquareAttacked(int row, int col, bool byColor) const {
    // Pawn attacks
    int pawnSourceRow = byColor ? (row - 1) : (row + 1);
    char pawnSym = byColor ? 'P' : 'p';
    for (int dc : {-1, 1}) {
        int pc = col + dc;
        if (inBounds(pawnSourceRow, pc)) {
            const Piece* p = grid[pawnSourceRow][pc];
            if (p != nullptr && p->getColor() == byColor && p->getSymbol() == pawnSym) {
                return true;
            }
        }
    }

    // Knight attacks
    static const int knightMoves[8][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };
    char knightSym = byColor ? 'N' : 'n';
    for (const auto& m : knightMoves) {
        int nr = row + m[0];
        int nc = col + m[1];
        if (inBounds(nr, nc)) {
            const Piece* p = grid[nr][nc];
            if (p != nullptr && p->getColor() == byColor && p->getSymbol() == knightSym) {
                return true;
            }
        }
    }

    // King attacks (direct adjacency avoids castling recursion)
    char kingSym = byColor ? 'K' : 'k';
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int kr = row + dr;
            int kc = col + dc;
            if (inBounds(kr, kc)) {
                const Piece* p = grid[kr][kc];
                if (p != nullptr && p->getColor() == byColor && p->getSymbol() == kingSym) {
                    return true;
                }
            }
        }
    }

    // Straight rays (Rook / Queen)
    static const int straightDirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    char rookSym = byColor ? 'R' : 'r';
    char queenSym = byColor ? 'Q' : 'q';
    for (const auto& d : straightDirs) {
        int r = row + d[0];
        int c = col + d[1];
        while (inBounds(r, c)) {
            const Piece* p = grid[r][c];
            if (p != nullptr) {
                if (p->getColor() == byColor &&
                    (p->getSymbol() == rookSym || p->getSymbol() == queenSym)) {
                    return true;
                }
                break;
            }
            r += d[0];
            c += d[1];
        }
    }

    // Diagonal rays (Bishop / Queen)
    static const int diagDirs[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    char bishopSym = byColor ? 'B' : 'b';
    for (const auto& d : diagDirs) {
        int r = row + d[0];
        int c = col + d[1];
        while (inBounds(r, c)) {
            const Piece* p = grid[r][c];
            if (p != nullptr) {
                if (p->getColor() == byColor &&
                    (p->getSymbol() == bishopSym || p->getSymbol() == queenSym)) {
                    return true;
                }
                break;
            }
            r += d[0];
            c += d[1];
        }
    }

    return false;
}

bool Board::isInCheck(bool color) const {
    return isSquareAttacked(getKingRow(color), getKingCol(color), !color);
}

bool Board::isEnPassantMove(int row1, int col1, int row2, int col2, bool color) const {
    const Piece* moving = getPiece(row1, col1);
    const Piece* dest = getPiece(row2, col2);
    if (moving == nullptr || dest != nullptr || col1 == col2) {
        return false;
    }
    char sym = moving->getSymbol();
    if (sym != 'P' && sym != 'p') {
        return false;
    }
    const Piece* adjacent = getPiece(row1, col2);
    return adjacent != nullptr && adjacent->getColor() != color &&
           (adjacent->getSymbol() == 'P' || adjacent->getSymbol() == 'p') &&
           lastDoublePawnRow == row1 && lastDoublePawnCol == col2 &&
           lastDoublePawnColor == adjacent->getColor();
}

bool Board::canEscape(int row1, int col1, int row2, int col2, bool color) const {
    Board sim(*this);
    bool dummyEP = false;
    bool dummyCastle = false;
    sim.applyMove(row1, col1, row2, col2, color, dummyEP, dummyCastle, '\0');
    return !sim.isInCheck(color);
}

std::vector<SquareCoord> Board::getLegalMoves(int row, int col, bool color) const {
    std::vector<SquareCoord> moves;
    if (!inBounds(row, col)) return moves;

    const Piece* piece = getPiece(row, col);
    if (piece == nullptr || piece->getColor() != color) {
        return moves;
    }

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (r == row && c == col) continue;
            if (piece->isValid(col, row, c, r, *this, color) && canEscape(row, col, r, c, color)) {
                moves.push_back({r, c});
            }
        }
    }
    return moves;
}

bool Board::hasAnyLegalMove(bool color) const {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            const Piece* piece = grid[i][j];
            if (piece == nullptr || piece->getColor() != color) continue;
            for (int r = 0; r < 8; r++) {
                for (int c = 0; c < 8; c++) {
                    if (r == i && c == j) continue;
                    if (piece->isValid(j, i, c, r, *this, color) && canEscape(i, j, r, c, color)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Board::isCheckmate(bool color) const {
    return isInCheck(color) && !hasAnyLegalMove(color);
}

bool Board::isStalemate(bool color) const {
    return !isInCheck(color) && !hasAnyLegalMove(color);
}

char Board::applyMove(int row1, int col1, int row2, int col2, bool color,
                      bool& outWasEnPassant, bool& outWasCastling,
                      char promotionChoice) {
    outWasEnPassant = false;
    outWasCastling = false;

    Piece* moving = grid[row1][col1];
    if (moving == nullptr) return '\0';

    char capturedSym = '\0';
    Piece* dest = grid[row2][col2];

    // Check en passant before mutating board
    if (isEnPassantMove(row1, col1, row2, col2, color)) {
        outWasEnPassant = true;
        Piece* epPawn = grid[row1][col2];
        if (epPawn != nullptr) {
            capturedSym = epPawn->getSymbol();
            delete epPawn;
            grid[row1][col2] = nullptr;
        }
    } else if (dest != nullptr) {
        capturedSym = dest->getSymbol();
        delete dest;
    }

    // Handle castling rook shift
    char sym = moving->getSymbol();
    if ((sym == 'K' || sym == 'k') && std::abs(col2 - col1) == 2 && row1 == row2) {
        outWasCastling = true;
        if (col2 == 6) {
            Piece* rook = grid[row1][7];
            grid[row1][5] = rook;
            grid[row1][7] = nullptr;
            if (rook != nullptr) rook->hasMoved = true;
        } else if (col2 == 2) {
            Piece* rook = grid[row1][0];
            grid[row1][3] = rook;
            grid[row1][0] = nullptr;
            if (rook != nullptr) rook->hasMoved = true;
        }
    }

    // Move piece
    grid[row2][col2] = moving;
    grid[row1][col1] = nullptr;
    moving->hasMoved = true;

    // Track king position
    if (sym == 'K' || sym == 'k') {
        setKingPos(color, row2, col2);
    }

    // Track en passant availability
    if ((sym == 'P' || sym == 'p') && std::abs(row2 - row1) == 2) {
        setLastDoublePawn(row2, col2, color);
    } else {
        clearLastDoublePawn();
    }

    // Handle pawn promotion if reaching the back rank
    bool isPromotionRank = (sym == 'P' && row2 == 7) || (sym == 'p' && row2 == 0);
    if (isPromotionRank && promotionChoice != '\0') {
        char choice = static_cast<char>(std::toupper(static_cast<unsigned char>(promotionChoice)));
        char newSym = color ? choice : static_cast<char>(std::tolower(static_cast<unsigned char>(choice)));
        Piece* promoted = nullptr;
        switch (choice) {
            case 'R': promoted = new Rook(newSym, color, true); break;
            case 'B': promoted = new Bishop(newSym, color, true); break;
            case 'N': promoted = new Knight(newSym, color, true); break;
            case 'Q':
            default:
                newSym = color ? 'Q' : 'q';
                promoted = new Queen(newSym, color, true);
                break;
        }
        delete grid[row2][col2];
        grid[row2][col2] = promoted;
    }

    return capturedSym;
}
