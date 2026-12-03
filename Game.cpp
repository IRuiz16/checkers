/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Game.h"
#include <optional>

void Game::startGame() {
    bool done = false;
    board.initialize();
    selectedRow = selectedCol = -1;
    currentTurn = 0;
    mustContinueJump = false;

    sf::RenderWindow window(sf::VideoMode({800, 800}), "Checkers");
    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {1000.f, 1000.f})));  // image is 1000x1000

    while (window.isOpen() && !done) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                done = true;
            }

            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f point = window.mapPixelToCoords(click->position);
                    int row = 0;
                    int col = 0;
                    if (Board::pointToSquare(point, row, col)) {
                        makeMove(row, col);
                    }
                }
            }
        }

        if (!window.isOpen()) {
            done = true;
        }

        window.clear(sf::Color::White);
        board.display(window, selectedRow, selectedCol);
        window.display();
    }
}
// Keep the capturing piece selected until its jump sequence is complete.
void Game::makeMove(int row, int col) {
    const Piece* clicked = board.getPiece(row, col);
    const Player& currentPlayer = players[currentTurn];

    if (selectedRow == -1) {
        if (clicked != nullptr && currentPlayer.owns(clicked)) {
            selectedRow = row;
            selectedCol = col;
        }
        return;
    }

    const bool isJump = board.isValidJump(selectedRow, selectedCol, row, col);
    if (mustContinueJump && !isJump) {
        return;
    }

    if (row == selectedRow && col == selectedCol) {
        selectedRow = selectedCol = -1;
        return;
    }

    if (!board.movePiece(selectedRow, selectedCol, row, col)) {
        return;
    }

    if (isJump && board.hasJump(row, col)) {
        selectedRow = row;
        selectedCol = col;
        mustContinueJump = true;
        return;
    }

    selectedRow = selectedCol = -1;
    mustContinueJump = false;
    currentTurn = 1 - currentTurn;
}
