# Checkers

Final project for CSC 2210-002 by Isabella Ruiz and Sahej Kaur.

A two-player checkers game made in C++ using SFML. Players take turns on the same computer. The game shows valid moves, tracks captured pieces and kings, and announces the winner.

## How to run

You need CMake 4.3 or newer and a compiler that supports C++20. CMake downloads SFML automatically, so the first build needs an internet connection.

Open the project in CLion, let CMake finish loading, and run the `checkers` target. Set the working directory to the build folder so the game can find `board.png` and `tuffy.ttf`.

You can also build from the terminal:

```sh
cmake -S . -B build
cmake --build build --config Debug
```

Run the `checkers` executable from the folder containing it. CMake copies the image and font there.

## How to play

- Red goes first. Click your piece, then a highlighted square to move.
- If a capture is available, you must take it. Continue jumping with the same piece if another capture is available.
- Reach the opposite side to become a king. Kings can move diagonally in both directions.
- Win by leaving the other player with no pieces or no valid moves.

## Tests

After building, run:

```sh
ctest --test-dir build -C Debug --output-on-failure
```
