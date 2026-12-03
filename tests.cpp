#include "Board.h"
#include "Player.h"

#include <cstdlib>
#include <iostream>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void checkInitialPosition(const Board& board) {
    int redCount = 0;
    int whiteCount = 0;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const Piece* piece = board.getPiece(row, col);
            const bool occupied = (row + col) % 2 == 1 && (row < 3 || row >= 5);
            require((piece != nullptr) == occupied, "Incorrect starting square occupancy");
            if (piece == nullptr) {
                continue;
            }
            require(piece->getRow() == row && piece->getCol() == col,
                    "Piece position does not match its square");
            require(piece->getColor() == (row < 3 ? 'W' : 'R'), "Incorrect starting color");
            redCount += piece->getColor() == 'R';
            whiteCount += piece->getColor() == 'W';
        }
    }
    require(redCount == 12 && whiteCount == 12, "Expected 12 pieces per color");
}

void checkMoves() {
    Board board;
    require(board.getPiece(0, 1) == nullptr, "Uninitialized board must be empty");
    require(!board.movePiece(0, 1, 3, 0), "Cannot move from an empty board");
    board.initialize();
    checkInitialPosition(board);

    struct MoveCase {
        int fromRow;
        int fromCol;
        int toRow;
        int toCol;
        bool valid;
    };
    // Preserve the current free movement, including long and backward moves.
    const MoveCase cases[] = {
        {5, 0, 4, 1, true},
        {5, 0, 3, 2, true},
        {0, 1, 4, 3, true},
        {2, 1, 3, 0, true},
        {5, 0, 5, 0, false},
        {5, 0, 4, 0, false},
        {5, 0, 0, 1, false},
        {3, 0, 4, 1, false},
        {-1, 0, 4, 1, false},
        {8, 0, 4, 1, false},
        {5, -1, 4, 1, false},
        {5, 8, 4, 1, false},
        {5, 0, -1, 0, false},
        {5, 0, 8, 1, false},
        {5, 0, 4, -1, false},
        {5, 0, 4, 8, false},
    };
    for (const auto& move : cases) {
        require(board.isValidMove(move.fromRow, move.fromCol, move.toRow, move.toCol) == move.valid,
                "Move validation changed existing behavior");
    }

    const Piece* red = board.getPiece(5, 0);
    require(!board.movePiece(5, 0, 4, 0), "Cannot move onto a light square");
    require(!board.movePiece(5, 0, 0, 1), "Cannot overwrite another piece");
    require(!board.movePiece(5, 0, 8, 1), "Cannot move outside the board");
    require(board.getPiece(5, 0) == red, "Rejected move changed the starting square");
    require(board.movePiece(5, 0, 3, 2), "Existing long-distance move must remain valid");
    require(board.getPiece(5, 0) == nullptr && board.getPiece(3, 2) == red,
            "Move did not transfer the piece");
    require(red->getRow() == 3 && red->getCol() == 2 && red->getColor() == 'R',
            "Move corrupted piece state");
    require(board.movePiece(0, 1, 4, 3), "White pieces must also remain movable");
    require(board.movePiece(3, 2, 4, 1), "Backward moves must remain valid");

    board.initialize();
    checkInitialPosition(board);
}

void checkCoordinates() {
    int row = -1;
    int col = -1;
    require(!Board::pointToSquare({122.f, 123.f}, row, col), "Left margin is outside board");
    require(!Board::pointToSquare({123.f, 122.f}, row, col), "Top margin is outside board");
    require(!Board::pointToSquare({877.f, 123.f}, row, col), "Right edge is outside board");
    require(!Board::pointToSquare({123.f, 877.f}, row, col), "Bottom edge is outside board");
    require(row == -1 && col == -1, "Outside click must leave coordinates unchanged");
    require(Board::pointToSquare({123.f, 123.f}, row, col) && row == 0 && col == 0,
            "Top-left square mapping failed");
    require(Board::pointToSquare({876.99f, 876.99f}, row, col) && row == 7 && col == 7,
            "Bottom-right square mapping failed");
    for (int expectedRow = 0; expectedRow < 8; ++expectedRow) {
        for (int expectedCol = 0; expectedCol < 8; ++expectedCol) {
            const sf::Vector2f center{123.f + (expectedCol + 0.5f) * 94.25f,
                                      123.f + (expectedRow + 0.5f) * 94.25f};
            require(Board::pointToSquare(center, row, col) &&
                    row == expectedRow && col == expectedCol, "Square center mapping failed");
        }
    }
}

void checkPlayers() {
    const Player red("Red", 'R');
    const Player white("White", 'W');
    const Player unnamed;
    const Piece redPiece(5, 0, 'R');
    const Piece whitePiece(0, 1, 'W');
    require(red.getName() == "Red" && red.getColor() == 'R', "Player properties changed");
    require(unnamed.getName().empty() && unnamed.getColor() == ' ', "Default player changed");
    require(red.owns(&redPiece) && !red.owns(&whitePiece) && !red.owns(nullptr),
            "Red piece ownership failed");
    require(white.owns(&whitePiece) && !white.owns(&redPiece) && !white.owns(nullptr),
            "White piece ownership failed");
}
}

int main() {
    checkMoves();
    checkCoordinates();
    checkPlayers();
    std::cout << "Checkers behavior tests passed\n";
}
