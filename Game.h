/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_GAME_H
#define CHECKERS_GAME_H
#include "Board.h"
#include "Player.h"
#include <string>

class Game {
public:
    void startGame();
    void makeMove(int row, int col);
    Player players[2] = {
        Player("Red", 'R'),
        Player("White", 'W')
    };

private:
    friend class GameTests;

    Board board;
    int selectedRow = -1;   // -1 when no piece is selected
    int selectedCol = -1;
    int currentTurn = 0;
    bool mustContinueJump = false;
    bool gameOver = false;
    std::string statusMessage = "Red's turn.";
    std::string promotionMessage;

    void resetGame();
    void processEvents(sf::RenderWindow& window);
    void handleMouseClick(const sf::RenderWindow& window,
                          const sf::Event::MouseButtonPressed& click);
    void renderFrame(sf::RenderWindow& window, const sf::Font& font) const;

    bool validateClick(int row, int col);
    void selectPiece(int row, int col);
    void clearSelection();
    void moveSelectedPiece(int row, int col);
    void updatePromotionMessage(int row, int col, bool wasKing);
    void finishTurn();

    std::string turnMessage() const;
    void drawStatus(sf::RenderTarget& target, const sf::Font& font) const;
    void drawTurnMessage(sf::RenderTarget& target, const sf::Font& font) const;
    void drawPieceStats(sf::RenderTarget& target, const sf::Font& font) const;
    void drawPromotionMessage(sf::RenderTarget& target, const sf::Font& font) const;
};

#endif //CHECKERS_GAME_H
