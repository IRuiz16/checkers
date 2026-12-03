#include "Board.h"
#include "Game.h"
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
    // Two-square moves require a capture; ordinary moves remain bidirectional.
    const MoveCase cases[] = {
        {5, 0, 4, 1, true},
        {5, 0, 3, 2, false},
        {0, 1, 4, 3, false},
        {2, 1, 4, 3, false},
        {5, 6, 3, 4, false},
        {6, 3, 4, 1, false},
        {5, 0, 3, 0, false},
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
    require(!board.movePiece(5, 0, 3, 2), "Cannot jump over an empty square");
    require(!board.movePiece(6, 3, 4, 1), "Cannot jump over a friendly piece");
    require(board.movePiece(5, 0, 4, 1), "Red piece must be movable");
    require(board.movePiece(4, 1, 3, 2), "Red piece must remain movable");
    require(board.getPiece(5, 0) == nullptr && board.getPiece(3, 2) == red,
            "Move did not transfer the piece");
    require(red->getRow() == 3 && red->getCol() == 2 && red->getColor() == 'R',
            "Move corrupted piece state");
    require(!board.movePiece(0, 1, 4, 3), "Cannot move along a non-diagonal path");
    require(board.movePiece(2, 1, 3, 0), "White pieces must also remain movable");
    require(board.movePiece(3, 2, 4, 1), "Backward moves must remain valid");

    board.initialize();
    checkInitialPosition(board);
}

void prepareJumpSequence(Board& board) {
    board.initialize();
    require(board.movePiece(2, 1, 3, 0), "Could not prepare first captured piece");
    require(board.movePiece(3, 0, 4, 1), "Could not position first captured piece");
    require(board.movePiece(2, 5, 3, 6), "Could not clear promotion-row exit");
    require(board.movePiece(1, 4, 2, 5), "Could not clear second jump landing");
    require(board.movePiece(3, 6, 4, 7), "Could not clear third jump landing");
}

void checkCaptures() {
    Board board;
    require(!board.hasJump(-1, 0) && !board.hasJump(8, 0),
            "Out-of-bounds squares cannot have jumps");
    prepareJumpSequence(board);
    const Piece* red = board.getPiece(5, 0);
    require(board.hasJump(5, 0), "First jump was not detected");
    require(board.isValidJump(5, 0, 3, 2), "First capture should be valid");
    require(board.movePiece(5, 0, 3, 2), "First capture failed");
    require(board.getPiece(4, 1) == nullptr, "First captured piece was not removed");
    require(board.hasJump(3, 2), "Second jump was not detected");
    require(board.movePiece(3, 2, 1, 4), "Second capture failed");
    require(board.getPiece(2, 3) == nullptr, "Second captured piece was not removed");
    require(board.hasJump(1, 4), "Third jump was not detected");
    require(board.movePiece(1, 4, 3, 6), "Third capture failed");
    require(board.getPiece(2, 5) == nullptr, "Third captured piece was not removed");
    require(board.getPiece(3, 6) == red && red->getRow() == 3 && red->getCol() == 6,
            "Capturing piece ended on the wrong square");
    require(!board.hasJump(3, 6), "Completed sequence must have no further jumps");
    require(!board.movePiece(3, 6, 1, 4), "Cannot recapture an already removed piece");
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

class GameTests {
public:
    static void checkMultipleJumps() {
        Game game;
        prepareJumpSequence(game.board);
        const Piece* red = game.board.getPiece(5, 0);

        game.makeMove(5, 0);
        game.makeMove(3, 2);
        require(game.currentTurn == 0 && game.mustContinueJump,
                "First jump must keep the same turn");
        require(game.selectedRow == 3 && game.selectedCol == 2,
                "Capturing piece must stay selected at its new position");

        const sf::Vector2i invalidClicks[] = {
            {2, 3}, // Selected piece: cannot deselect during a sequence.
            {2, 5}, // Another friendly piece.
            {1, 2}, // Ordinary move.
            {3, 2}, // Opponent's piece.
            {0, 1}, // Jump over an empty square.
            {8, -1}, // Outside the board.
        };
        for (const auto& click : invalidClicks) {
            game.makeMove(click.y, click.x);
            require(game.selectedRow == 3 && game.selectedCol == 2 &&
                    game.currentTurn == 0 && game.mustContinueJump,
                    "Invalid click interrupted a capture sequence");
            require(game.board.getPiece(3, 2) == red,
                    "Invalid click moved the capturing piece");
        }

        game.makeMove(1, 4);
        require(game.currentTurn == 0 && game.mustContinueJump &&
                game.selectedRow == 1 && game.selectedCol == 4,
                "Second jump must continue the sequence");
        game.makeMove(3, 2);
        require(game.board.getPiece(1, 4) == red && game.mustContinueJump,
                "Cannot jump back over an already captured piece");
        game.makeMove(3, 6);
        require(game.currentTurn == 1 && !game.mustContinueJump &&
                game.selectedRow == -1 && game.selectedCol == -1,
                "Final jump must clear selection and change turns exactly once");
        require(game.board.getPiece(3, 6) == red &&
                game.board.getPiece(4, 1) == nullptr &&
                game.board.getPiece(2, 3) == nullptr &&
                game.board.getPiece(2, 5) == nullptr,
                "Game did not apply every capture");

        game.makeMove(3, 6);
        require(game.selectedRow == -1, "Opponent cannot select the capturing player's piece");
        game.makeMove(1, 0);
        game.makeMove(2, 1);
        require(game.currentTurn == 0 && game.board.getPiece(2, 1) != nullptr &&
                game.board.getPiece(1, 0) == nullptr && !game.mustContinueJump,
                "Opponent must be able to take a normal turn after the sequence");
    }
};

int main() {
    checkMoves();
    checkCaptures();
    GameTests::checkMultipleJumps();
    checkCoordinates();
    checkPlayers();
    std::cout << "Checkers behavior tests passed\n";
}
