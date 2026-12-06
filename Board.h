/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_BOARD_H
#define CHECKERS_BOARD_H

#include <SFML/Graphics.hpp>
#include <memory>
#include "Piece.h"

class Board {
public:
    struct PieceStats {
        int captured = 0;
        int kings = 0;
    };

    void initialize();
    void display(sf::RenderTarget& window, int selectedRow, int selectedCol,
                 bool mustContinueJump, bool gameOver) const;
    bool canSelectPiece(int row, int col, char color) const;
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isValidJump(int fromRow, int fromCol, int toRow, int toCol) const;
    bool hasJump(int row, int col) const;
    bool hasMoves(char color) const;
    bool movePiece(int fromRow, int fromCol, int toRow, int toCol);

    const Piece* getPiece(int row, int col) const;
    PieceStats getPieceStats(char color) const;

    // Converts a point on the board image into a row/col. Returns false
    // if the point is outside the 8x8 squares.
    static bool pointToSquare(sf::Vector2f point, int& row, int& col);

private:
    friend class GameTests;

    static constexpr int boardSize = 8;
    static constexpr int startingPiecesPerPlayer = 12;
    std::unique_ptr<Piece> grid[boardSize][boardSize];
    sf::Texture boardTexture;

    static bool isDiagonal(int fromRow, int fromCol, int toRow, int toCol);
    bool isDarkSquare(int row, int col) const;
    bool isValidSpaceToMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool mustTakePiece(char color) const;
    void loadBoardTexture();
    void initializePieces();
    void drawBoard(sf::RenderTarget& window) const;
    void drawHighlight(sf::RenderTarget& window, int selectedRow, int selectedCol,
        bool mustContinueJump, bool gameOver) const;
    void drawPieces(sf::RenderTarget& window, int selectedRow, int selectedCol) const;
    void drawPiece(sf::RenderTarget& window, const Piece* piece, bool isSelected) const;
    void setPieceAppearance(sf::CircleShape& circle, char color, bool isSelected) const;
};

#endif //CHECKERS_BOARD_H
