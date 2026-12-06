/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/
#include "Board.h"
#include "Game.h"
#include <iostream>

namespace {
constexpr float boardLeft = 123.0f;
constexpr float squareSize = 94.25f;

void drawKingMarker(sf::RenderTarget& target, const sf::CircleShape& piece) {
    const float markerRadius = piece.getRadius() * 0.55f;
    sf::CircleShape kingMarker(markerRadius);
    kingMarker.setOrigin({markerRadius, markerRadius});
    kingMarker.setPosition(piece.getPosition());
    kingMarker.setFillColor(sf::Color::Transparent);
    kingMarker.setOutlineThickness(4.0f);
    kingMarker.setOutlineColor(sf::Color(255, 200, 0));
    target.draw(kingMarker);
}

void drawStatusBackground(sf::RenderTarget& target) {
    sf::RectangleShape panel({1000.f, 200.f});
    panel.setPosition({0.f, 1000.f});
    panel.setFillColor(sf::Color(28, 32, 42));
    target.draw(panel);
}
}

void Board::loadBoardTexture() {
    if (!boardTexture.loadFromFile("board.png")) {
        std::cerr << "Could not load board.png\n";
    }
}

void Board::display(sf::RenderTarget& window, int selectedRow, int selectedCol,
                    bool mustContinueJump, bool gameOver) const {
    drawBoard(window);
    drawHighlight(window, selectedRow, selectedCol, mustContinueJump, gameOver);
    drawPieces(window, selectedRow, selectedCol);
}

void Board::drawBoard(sf::RenderTarget& window) const {
    sf::Sprite boardSprite(boardTexture);
    window.draw(boardSprite);
}

void Board::drawHighlight(sf::RenderTarget& window, int selectedRow, int selectedCol,
                          bool mustContinueJump, bool gameOver) const {
    if (gameOver) {
        return;
    }
    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            const bool destination = selectedRow >= 0 &&
                isValidMove(selectedRow, selectedCol, row, col) &&
                (!mustContinueJump || isValidJump(selectedRow, selectedCol, row, col));
            if (!destination) {
                continue;
            }
            sf::RectangleShape highlight({squareSize, squareSize});
            highlight.setPosition({boardLeft + col * squareSize, boardLeft + row * squareSize});
            highlight.setFillColor(sf::Color(70, 210, 120, 150));
            window.draw(highlight);
        }
    }
    if (selectedRow >= 0 && selectedCol >= 0) {
        sf::RectangleShape highlight({squareSize, squareSize});

        highlight.setPosition({
            boardLeft + selectedCol * squareSize,
            boardLeft + selectedRow * squareSize
        });

        highlight.setFillColor(sf::Color(255, 215, 0, 140));
        window.draw(highlight);
    }
}

void Board::drawPieces(sf::RenderTarget& window, int selectedRow, int selectedCol) const {
    for (int r = 0; r < boardSize; r++) {
        for (int c = 0; c < boardSize; c++) {
            const Piece* piece = grid[r][c].get();

            if (piece != nullptr) {
                bool isSelected = (r == selectedRow && c == selectedCol);
                drawPiece(window, piece, isSelected);
            }
        }
    }
}

void Board::drawPiece(sf::RenderTarget& window, const Piece* piece, bool isSelected) const {
    const float radius = squareSize * 0.4f;

    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});

    circle.setPosition({
        boardLeft + (piece->getCol() + 0.5f) * squareSize,
        boardLeft + (piece->getRow() + 0.5f) * squareSize
    });

    setPieceAppearance(circle, piece->getColor(), isSelected);

    window.draw(circle);

    if (piece->isKing()) {
        drawKingMarker(window, circle);
    }
}

void Board::setPieceAppearance(sf::CircleShape& circle, char color, bool isSelected) const {
    circle.setOutlineThickness(3.0f);

    if (color == 'R') {
        circle.setFillColor(sf::Color(200, 30, 30));
        circle.setOutlineColor(sf::Color(120, 0, 0));
    } else {
        circle.setFillColor(sf::Color(245, 245, 245));
        circle.setOutlineColor(sf::Color(150, 150, 150));
    }

    if (isSelected) {
        circle.setOutlineThickness(7.0f);
        circle.setOutlineColor(sf::Color(255, 200, 0));
    }
}

bool Board::pointToSquare(sf::Vector2f point, int& row, int& col) {
    const float x = point.x - boardLeft;
    const float y = point.y - boardLeft;
    if (x < 0 || y < 0 || x >= boardSize * squareSize || y >= boardSize * squareSize) {
        return false;
    }
    col = static_cast<int>(x / squareSize);
    row = static_cast<int>(y / squareSize);
    return true;
}

void Game::drawStatus(sf::RenderTarget& target, const sf::Font& font) const {
    drawStatusBackground(target);
    drawTurnMessage(target, font);
    drawPieceStats(target, font);
    drawPromotionMessage(target, font);
}

void Game::drawTurnMessage(sf::RenderTarget& target, const sf::Font& font) const {
    const auto instruction = statusMessage.find(". ");
    sf::Text turn(font, instruction == std::string::npos ? statusMessage
                                                       : statusMessage.substr(0, instruction + 1), 26);
    turn.setPosition({32.f, 1014.f});
    turn.setFillColor(gameOver ? sf::Color(255, 210, 80) : sf::Color::White);
    target.draw(turn);
    if (instruction != std::string::npos) {
        const std::string message = statusMessage.substr(instruction + 2);
        sf::Text warning(font, message, 26);
        warning.setPosition({32.f, 1046.f});
        warning.setFillColor(sf::Color::White);
        if (message == "You must capture a piece if you can; choose another piece") {
            warning.setStyle(sf::Text::Bold);
            warning.setFillColor(sf::Color::Red);
        }
        target.draw(warning);
    }
}

void Game::drawPieceStats(sf::RenderTarget& target, const sf::Font& font) const {
    const auto red = board.getPieceStats('R');
    sf::Text redStats(font, "Red pieces taken: " + std::to_string(red.captured) +
                     "    Kings: " + std::to_string(red.kings), 24);
    redStats.setPosition({32.f, 1090.f});
    redStats.setFillColor(sf::Color(255, 130, 130));
    target.draw(redStats);

    const auto white = board.getPieceStats('W');
    sf::Text whiteStats(font, "White pieces taken: " + std::to_string(white.captured) +
                       "    Kings: " + std::to_string(white.kings), 24);
    whiteStats.setPosition({520.f, 1090.f});
    whiteStats.setFillColor(sf::Color::White);
    target.draw(whiteStats);
}

void Game::drawPromotionMessage(sf::RenderTarget& target, const sf::Font& font) const {
    sf::Text promotion(font, promotionMessage, 24);
    promotion.setPosition({32.f, 1140.f});
    promotion.setFillColor(sf::Color(255, 210, 80));
    target.draw(promotion);
}
