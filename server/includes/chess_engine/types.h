#ifndef TYPES_H
#define TYPES_H

#include <cstdint>

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
};


enum PieceType : uint8_t {
    NoPiece   = 0,
    Pawn      = 1,
    Knight    = 2,
    Bishop    = 3,
    Rook      = 4,
    Queen     = 5,
    King      = 6
};


enum PieceColor : uint8_t {
    White = 0,
    Black = 1
};

#endif