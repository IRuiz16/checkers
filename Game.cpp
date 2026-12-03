/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Game.h"
#include <iostream>
#include <optional>

void Game::startGame() {
    sf::Font font;
    if (!font.openFromFile("tuffy.ttf")) {
        std::cerr << "Could not load tuffy.ttf\n";
        return;
    }

    board.initialize();
    selectedRow = selectedCol = -1;
    currentTurn = 0;
    mustContinueJump = false;
    gameOver = false;
    statusMessage = turnMessage();
    promotionMessage.clear();

    sf::RenderWindow window(sf::VideoMode({800, 960}), "Checkers");
    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {1000.f, 1200.f})));

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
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
            break;
        }

        window.clear(sf::Color::White);
        board.display(window, selectedRow, selectedCol);
        drawStatus(window, font);
        window.display();
    }
}

std::string Game::turnMessage() const {
    return players[currentTurn].getName() + "'s turn.";
}

// Keep the capturing piece selected until its jump sequence is complete.
void Game::makeMove(int row, int col) {
    if (gameOver) {
        return;
    }

    const Piece* clicked = board.getPiece(row, col);
    const Player& currentPlayer = players[currentTurn];

    if (clicked != nullptr && !currentPlayer.owns(clicked)) {
        statusMessage = turnMessage() + " Select a " + currentPlayer.getName() + " piece.";
        return;
    }

    if (selectedRow == -1) {
        if (clicked != nullptr && currentPlayer.owns(clicked)) {
            selectedRow = row;
            selectedCol = col;
            statusMessage = turnMessage();
        }
        return;
    }

    const bool isJump = board.isValidJump(selectedRow, selectedCol, row, col);
    if (mustContinueJump && !isJump) {
        statusMessage = turnMessage() + " Continue jumping with the selected piece.";
        return;
    }

    if (row == selectedRow && col == selectedCol) {
        selectedRow = selectedCol = -1;
        statusMessage = turnMessage();
        return;
    }

    const bool wasKing = board.getPiece(selectedRow, selectedCol)->isKing();
    if (!board.movePiece(selectedRow, selectedCol, row, col)) {
        statusMessage = turnMessage() + " Choose a valid move.";
        return;
    }

    promotionMessage.clear();
    if (!wasKing && board.getPiece(row, col)->isKing()) {
        promotionMessage = currentPlayer.getName() + " promoted a piece to king!";
    }

    if (isJump && board.hasJump(row, col)) {
        selectedRow = row;
        selectedCol = col;
        mustContinueJump = true;
        statusMessage = turnMessage() + " Continue jumping with the selected piece.";
        return;
    }

    selectedRow = selectedCol = -1;
    mustContinueJump = false;
    const int nextTurn = 1 - currentTurn;
    if (!board.hasMoves(players[nextTurn].getColor())) {
        gameOver = true;
        statusMessage = currentPlayer.getName() + " wins!";
        return;
    }

    currentTurn = nextTurn;
    statusMessage = turnMessage();
}
