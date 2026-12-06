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

    resetGame();

    sf::RenderWindow window(sf::VideoMode({800, 960}), "Checkers");
    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {1000.f, 1200.f})));

    while (window.isOpen()) {
        processEvents(window);
        if (window.isOpen()) {
            renderFrame(window, font);
        }
    }
}

void Game::resetGame() {
    board.initialize();
    clearSelection();
    currentTurn = 0;
    mustContinueJump = false;
    gameOver = false;
    statusMessage = turnMessage();
    promotionMessage.clear();
}

void Game::processEvents(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            break;
        }
        if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            handleMouseClick(window, *click);
        }
    }
}

void Game::handleMouseClick(const sf::RenderWindow& window, const sf::Event::MouseButtonPressed& click) {
    const sf::Vector2f point = window.mapPixelToCoords(click.position);
    int row = 0;
    int col = 0;
    if (Board::pointToSquare(point, row, col)) {
        makeMove(row, col);
    }
}

void Game::renderFrame(sf::RenderWindow& window, const sf::Font& font) const {
    window.clear(sf::Color::White);
    board.display(window, selectedRow, selectedCol, mustContinueJump, gameOver);
    drawStatus(window, font);
    window.display();
}

std::string Game::turnMessage() const {
    return players[currentTurn].getName() + "'s turn.";
}

void Game::makeMove(int row, int col) {
    if (gameOver || !validateClick(row, col)) {
        return;
    }

    if (row == selectedRow && col == selectedCol) {
        clearSelection();
        statusMessage = turnMessage();
    } else if (board.getPiece(row, col) != nullptr) {
        selectPiece(row, col);
    } else if (selectedRow != -1) {
        moveSelectedPiece(row, col);
    }
}

bool Game::validateClick(int row, int col) {
    const Piece* clicked = board.getPiece(row, col);
    const Player& currentPlayer = players[currentTurn];
    bool allowed = true;

    if (clicked != nullptr && !currentPlayer.owns(clicked)) {
        statusMessage = turnMessage() + " Select a " + currentPlayer.getName() + " piece.";
        allowed = false;
    } else if (mustContinueJump && !board.isValidJump(selectedRow, selectedCol, row, col)) {
        statusMessage = turnMessage() + " Continue jumping with the selected piece.";
        allowed = false;
    }
    return allowed;
}

void Game::selectPiece(int row, int col) {
    if (board.canSelectPiece(row, col, players[currentTurn].getColor())) {
        selectedRow = row;
        selectedCol = col;
        statusMessage = turnMessage();
    } else {
        statusMessage = turnMessage() + " You must capture a piece if you can; choose another piece";
    }
}

void Game::clearSelection() {
    selectedRow = -1;
    selectedCol = -1;
}

void Game::moveSelectedPiece(int row, int col) {
    const bool isJump = board.isValidJump(selectedRow, selectedCol, row, col);
    const bool wasKing = board.getPiece(selectedRow, selectedCol)->isKing();
    if (!board.movePiece(selectedRow, selectedCol, row, col)) {
        statusMessage = turnMessage() + " Choose a highlighted destination; capture if available.";
        return;
    }

    updatePromotionMessage(row, col, wasKing);

    if (isJump && board.hasJump(row, col)) {
        selectedRow = row;
        selectedCol = col;
        mustContinueJump = true;
        statusMessage = turnMessage() + " Continue jumping with the selected piece.";
    } else {
        finishTurn();
    }
}

void Game::updatePromotionMessage(int row, int col, bool wasKing) {
    promotionMessage.clear();
    if (!wasKing && board.getPiece(row, col)->isKing()) {
        promotionMessage = players[currentTurn].getName() + " promoted a piece to king!";
    }
}

void Game::finishTurn() {
    clearSelection();
    mustContinueJump = false;
    const int nextTurn = 1 - currentTurn;
    if (!board.hasMoves(players[nextTurn].getColor())) {
        gameOver = true;
        statusMessage = players[currentTurn].getName() + " wins!";
    } else {
        currentTurn = nextTurn;
        statusMessage = turnMessage();
    }
}
