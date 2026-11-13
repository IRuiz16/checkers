/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Game.h"

Game::Game() : currentTurn(0) {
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
        }

        window.clear(sf::Color::White);
        board.display(window);
        window.display();
    }
}

void Game::makeMove() {
}

bool Game::checkWinner() {
}
