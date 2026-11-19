/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Game.h"

Game::Game() : currentTurn(0), selectedRow(-1), selectedCol(-1) {
    player[0] = Player("Red", 'R');     // owns all 'R' pieces
    player[1] = Player("White", 'W');   // owns all 'W' pieces
}

// Opens the window and keeps drawing the board until it is closed.
void Game::startGame() {
    board.initialize();

    sf::RenderWindow window(sf::VideoMode({800, 800}), "Checkers");
    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {1000.f, 1000.f})));  // image is 1000x1000

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Left click: work out which square was clicked
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    sf::Vector2f point = window.mapPixelToCoords(click->position);
                    int row, col;
                    if (Board::pointToSquare(point, row, col)) {
                        makeMove(row, col);
                    }
                }
            }
        }

        window.clear(sf::Color::White);
        board.display(window, selectedRow, selectedCol);
        window.display();
    }
}

// First click selects (highlights) a piece, second click on an empty
// dark square moves it there.
void Game::makeMove(int row, int col) {
    Piece* clicked = board.getPiece(row, col);

    if (selectedRow == -1) {                        // nothing selected yet
        if (clicked != nullptr) {
            selectedRow = row;
            selectedCol = col;
        }
    } else if (row == selectedRow && col == selectedCol) {
        selectedRow = selectedCol = -1;             // click it again to unselect
    } else if (clicked != nullptr) {
        selectedRow = row;                          // switch to another piece
        selectedCol = col;
    } else if (board.movePiece(selectedRow, selectedCol, row, col)) {
        selectedRow = selectedCol = -1;             // moved, clear highlight
    }
}

bool Game::checkWinner() {
}