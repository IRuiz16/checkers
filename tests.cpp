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
    require(board.getPieceStats('R').captured == 0 && board.getPieceStats('R').kings == 0 &&
            board.getPieceStats('W').captured == 0 && board.getPieceStats('W').kings == 0,
            "Starting position must have no captures or kings");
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
    // Two-square moves require a capture; regular pieces move forward only.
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
    require(!board.movePiece(2, 1, 3, 0), "White must capture instead of making an ordinary move");
    require(board.movePiece(2, 3, 4, 1), "White must be able to take the available capture");
    require(!board.movePiece(3, 2, 4, 1), "Regular pieces cannot move backward");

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
    require(board.getPieceStats('W').captured == 1 && board.getPieceStats('R').captured == 0,
            "Capture must count against the color that lost a piece");
    require(board.getPiece(4, 1) == nullptr, "First captured piece was not removed");
    require(board.hasJump(3, 2), "Second jump was not detected");
    require(board.movePiece(3, 2, 1, 4), "Second capture failed");
    require(board.getPiece(2, 3) == nullptr, "Second captured piece was not removed");
    require(!board.hasJump(1, 4), "A backward capture cannot extend a regular piece's turn");
    require(!board.movePiece(1, 4, 3, 6), "Regular pieces cannot capture backward");
    require(board.getPiece(2, 5) != nullptr, "Rejected backward capture removed a piece");
    require(board.getPieceStats('W').captured == 2, "Each legal jump must count its capture");
    require(board.getPiece(1, 4) == red && red->getRow() == 1 && red->getCol() == 4,
            "Capturing piece ended on the wrong square");
    require(!board.hasJump(1, 4), "Completed sequence must have no further jumps");
    require(!board.movePiece(1, 4, 3, 2), "Cannot recapture an already removed piece");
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
    static void checkSelectionChanges() {
        Game game;
        game.board.initialize();
        game.makeMove(4, 1);
        require(game.selectedRow == -1 && game.currentTurn == 0,
                "An empty-square click without a selection must not change the turn");

        game.makeMove(5, 0);
        game.makeMove(5, 2);
        require(game.selectedRow == 5 && game.selectedCol == 2 && game.currentTurn == 0,
                "A player must be able to switch between movable pieces before moving");

        game.makeMove(2, 1);
        require(game.selectedRow == 5 && game.selectedCol == 2 &&
                game.statusMessage == "Red's turn. Select a Red piece.",
                "Clicking an opponent must preserve the current selection and explain ownership");

        game.makeMove(5, 2);
        require(game.selectedRow == -1 && game.selectedCol == -1 &&
                game.currentTurn == 0 && game.statusMessage == "Red's turn.",
                "Clicking the selected piece before a capture must deselect it");

        game.makeMove(5, 0);
        game.makeMove(4, 1);
        require(game.board.getPiece(4, 1) != nullptr && game.currentTurn == 1 &&
                game.selectedRow == -1 && game.selectedCol == -1,
                "A normal move must clear the selection and change turns");
    }

    static void checkForcedCaptures() {
        Game game;
        game.board.initialize();
        for (auto& row : game.board.grid) {
            for (auto& piece : row) {
                piece.reset();
            }
        }
        game.board.grid[5][0] = std::make_unique<Piece>(5, 0, 'R');
        game.board.grid[5][4] = std::make_unique<Piece>(5, 4, 'R');
        game.board.grid[4][1] = std::make_unique<Piece>(4, 1, 'W');
        game.board.grid[2][3] = std::make_unique<Piece>(2, 3, 'W');
        require(game.board.canSelectPiece(5, 0, 'R') &&
                !game.board.canSelectPiece(5, 4, 'R') &&
                !game.board.canSelectPiece(4, 1, 'R'),
                "Only a friendly capturing piece may be selected when capture is available");
        require(!game.board.isValidMove(5, 4, 4, 5) &&
                !game.board.isValidMove(5, 0, 4, 1) &&
                game.board.isValidMove(5, 0, 3, 2),
                "Mandatory capture must reject ordinary moves and allow jumps");
        game.makeMove(5, 4);
        require(game.selectedRow == -1 && game.currentTurn == 0 &&
                game.statusMessage.find("You must capture a piece if you can; choose another piece") != std::string::npos,
                "Selecting a noncapturing piece must explain that another choice is required");
        game.makeMove(5, 0);
        game.makeMove(5, 4);
        require(game.selectedRow == 5 && game.selectedCol == 0 && game.currentTurn == 0 &&
                game.statusMessage.find("You must capture a piece if you can; choose another piece") != std::string::npos,
                "A rejected piece switch must preserve the capturing piece's selection");
        game.makeMove(4, 5);
        require(game.selectedRow == 5 && game.currentTurn == 0 &&
                game.statusMessage.find("highlighted destination") != std::string::npos,
                "Rejected destinations must preserve the selection and explain legal choices");

        const sf::Font font("tuffy.ttf");
        sf::RenderTexture preview({1000, 1200});
        preview.clear(sf::Color::White);
        game.board.display(preview, game.selectedRow, game.selectedCol, false, false);
        game.drawStatus(preview, font);
        preview.display();
        require(preview.getTexture().copyToImage().saveToFile("forced-capture-preview.png"),
                "Could not save forced capture highlights for visual verification");
        game.makeMove(3, 2);
        game.makeMove(5, 4);
        require(game.mustContinueJump && game.selectedRow == 3 && game.selectedCol == 2,
                "A capture sequence must prevent switching pieces");
    }

    static void checkMoveDirections() {
        struct DirectionCase {
            char color;
            bool king;
            int toRow;
            bool allowed;
        };
        const DirectionCase cases[] = {
            {'R', false, 2, true}, {'R', false, 4, false},
            {'W', false, 2, false}, {'W', false, 4, true},
            {'R', true, 2, true}, {'R', true, 4, true},
            {'W', true, 2, true}, {'W', true, 4, true},
            {'R', false, 1, true}, {'R', false, 5, false},
            {'W', false, 1, false}, {'W', false, 5, true},
            {'R', true, 1, true}, {'R', true, 5, true},
            {'W', true, 1, true}, {'W', true, 5, true},
        };
        for (const auto& move : cases) {
            Board board;
            board.grid[3][2] = std::make_unique<Piece>(3, 2, move.color, move.king);
            const Piece* piece = board.getPiece(3, 2);
            const bool jump = std::abs(move.toRow - 3) == 2;
            const int toCol = jump ? 0 : 1;
            if (jump) {
                board.grid[(3 + move.toRow) / 2][1] =
                    std::make_unique<Piece>((3 + move.toRow) / 2, 1,
                                            move.color == 'R' ? 'W' : 'R');
                require(board.isValidJump(3, 2, move.toRow, toCol) == move.allowed &&
                        board.hasJump(3, 2) == move.allowed,
                        "Jump detection must respect regular and king directions");
            }
            require(board.movePiece(3, 2, move.toRow, toCol) == move.allowed,
                    "Regular pieces must move forward; kings may move either way");
            if (!move.allowed) {
                require(board.getPiece(3, 2) == piece && board.getPiece(move.toRow, toCol) == nullptr,
                        "Rejected backward move must preserve the board");
                if (jump) {
                    require(board.getPiece((3 + move.toRow) / 2, 1) != nullptr,
                            "Rejected backward jump must not capture a piece");
                }
            }
        }
    }

    static void checkWinner() {
        Game redWin;
        redWin.board.grid[5][0] = std::make_unique<Piece>(5, 0, 'R');
        redWin.board.grid[4][1] = std::make_unique<Piece>(4, 1, 'W');
        redWin.board.grid[2][3] = std::make_unique<Piece>(2, 3, 'W');
        redWin.makeMove(5, 0);
        redWin.makeMove(3, 2);
        require(!redWin.gameOver && redWin.mustContinueJump,
                "Winner must not be announced before a jump sequence is complete");
        redWin.makeMove(1, 4);
        require(redWin.gameOver && redWin.statusMessage == "Red wins!" &&
                redWin.selectedRow == -1 && !redWin.mustContinueJump,
                "Capturing the last opposing piece must announce Red as the winner");
        const Piece* winner = redWin.board.getPiece(1, 4);
        redWin.makeMove(1, 4);
        redWin.makeMove(0, 5);
        require(redWin.statusMessage == "Red wins!" && redWin.selectedRow == -1 &&
                redWin.board.getPiece(1, 4) == winner && redWin.board.getPiece(0, 5) == nullptr,
                "Clicks after the game ends must preserve the result and board");

        const sf::Font font("tuffy.ttf");
        sf::RenderTexture preview({1000, 200});
        preview.setView(sf::View(sf::FloatRect({0.f, 1000.f}, {1000.f, 200.f})));
        preview.clear(sf::Color::White);
        redWin.drawStatus(preview, font);
        preview.display();
        require(preview.getTexture().copyToImage().saveToFile("winner-preview.png"),
                "Could not save the winner announcement for visual verification");

        Game whiteWin;
        whiteWin.currentTurn = 1;
        whiteWin.board.grid[2][1] = std::make_unique<Piece>(2, 1, 'W');
        whiteWin.board.grid[3][2] = std::make_unique<Piece>(3, 2, 'R');
        whiteWin.makeMove(2, 1);
        whiteWin.makeMove(4, 3);
        require(whiteWin.gameOver && whiteWin.statusMessage == "White wins!",
                "White must also be announced when it captures the final opposing piece");

        Game blocked;
        blocked.board.grid[0][1] = std::make_unique<Piece>(0, 1, 'W');
        blocked.board.grid[1][0] = std::make_unique<Piece>(1, 0, 'R');
        blocked.board.grid[1][2] = std::make_unique<Piece>(1, 2, 'R');
        require(blocked.board.hasMoves('W'), "An available jump counts as a legal move");
        blocked.board.grid[2][3] = std::make_unique<Piece>(2, 3, 'R');
        blocked.board.grid[5][4] = std::make_unique<Piece>(5, 4, 'R');
        require(!blocked.board.hasMoves('W'), "Blocked pieces must have no legal moves");
        blocked.makeMove(5, 4);
        blocked.makeMove(4, 4);
        require(!blocked.gameOver, "Rejected moves must not end the game");
        blocked.makeMove(4, 5);
        require(blocked.gameOver && blocked.statusMessage == "Red wins!" &&
                blocked.board.getPiece(0, 1) != nullptr,
                "A player with pieces but no legal moves must lose");
    }

    static void checkStatusMessages() {
        Game game;
        game.board.initialize();
        require(game.statusMessage == "Red's turn.", "Initial turn must be displayed");
        game.makeMove(2, 1);
        require(game.currentTurn == 0 && game.selectedRow == -1 &&
                game.statusMessage == "Red's turn. Select a Red piece.",
                "Wrong-color click must repeat whose turn it is");
        game.makeMove(5, 0);
        game.makeMove(4, 1);
        require(game.statusMessage == "White's turn.", "Successful move must update turn display");
        game.makeMove(4, 1);
        require(game.currentTurn == 1 && game.selectedRow == -1 &&
                game.statusMessage == "White's turn. Select a White piece.",
                "Wrong-color clicks must also be rejected on White's turn");

        prepareJumpSequence(game.board);
        require(game.board.movePiece(5, 0, 3, 2) &&
                game.board.movePiece(3, 2, 1, 4), "Could not prepare promotion captures");
        // Set up promotion directly: White has a mandatory capture here, so
        // ordinary moves cannot be used to arrange this test position.
        const auto relocate = [&game](int fromRow, int fromCol, int toRow, int toCol) {
            game.board.grid[toRow][toCol] = std::move(game.board.grid[fromRow][fromCol]);
            game.board.grid[toRow][toCol]->setPosition(toRow, toCol);
        };
        relocate(2, 5, 3, 4);
        relocate(1, 6, 2, 5);
        relocate(0, 5, 1, 6);
        game.currentTurn = 0;
        game.makeMove(1, 4);
        game.makeMove(0, 5);
        require(game.board.getPiece(0, 5)->isKing() && game.board.getPieceStats('R').kings == 1,
                "Promoted piece must be counted as a king");
        require(game.promotionMessage == "Red promoted a piece to king!" &&
                game.statusMessage == "White's turn.",
                "Promotion message must appear alongside the next player's turn");
        game.makeMove(0, 5);
        require(game.statusMessage == "White's turn. Select a White piece." &&
                game.promotionMessage == "Red promoted a piece to king!",
                "Wrong-color click must preserve the promotion announcement");

        const sf::Font font("tuffy.ttf");
        sf::RenderTexture preview({1000, 200});
        preview.setView(sf::View(sf::FloatRect({0.f, 1000.f}, {1000.f, 200.f})));
        preview.clear(sf::Color::White);
        game.drawStatus(preview, font);
        preview.display();
        require(preview.getTexture().copyToImage().saveToFile("status-preview.png"),
                "Could not save the rendered status panel for visual verification");

        game.board.initialize();
        game.board.grid[5][0].reset();
        game.board.grid[3][2] = std::make_unique<Piece>(3, 2, 'R', true);
        game.board.grid[0][1].reset();
        game.board.grid[0][3].reset();
        require(game.board.movePiece(2, 1, 4, 3), "Could not capture a king");
        require(game.board.getPieceStats('R').kings == 0 &&
                game.board.getPieceStats('R').captured == 1 &&
                game.board.getPieceStats('W').captured == 2,
                "Capturing a king must update its color's capture and current king counts");
        game.board.initialize();
        checkInitialPosition(game.board);
    }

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
        require(game.currentTurn == 1 && !game.mustContinueJump &&
                game.selectedRow == -1 && game.selectedCol == -1,
                "Final jump must clear selection and change turns exactly once");
        require(game.board.getPiece(1, 4) == red &&
                game.board.getPiece(4, 1) == nullptr &&
                game.board.getPiece(2, 3) == nullptr &&
                game.board.getPiece(2, 5) != nullptr,
                "Game did not apply every capture");

        game.makeMove(1, 4);
        require(game.selectedRow == -1, "Opponent cannot select the capturing player's piece");
        game.makeMove(0, 5);
        game.makeMove(2, 3);
        require(game.currentTurn == 0 && game.board.getPiece(2, 3) != nullptr &&
                game.board.getPiece(0, 5) == nullptr && !game.mustContinueJump,
                "Opponent must take its available capture after the sequence");
    }
};

int main() {
    checkMoves();
    checkCaptures();
    GameTests::checkMoveDirections();
    GameTests::checkSelectionChanges();
    GameTests::checkForcedCaptures();
    GameTests::checkMultipleJumps();
    GameTests::checkStatusMessages();
    GameTests::checkWinner();
    checkCoordinates();
    checkPlayers();
    std::cout << "Checkers behavior tests passed\n";
}
