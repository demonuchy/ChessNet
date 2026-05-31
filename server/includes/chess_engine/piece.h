#ifndef PIECE_H
#define PIECE_H

#include <cmath>  
#include "types.h"  
#include "piece.h"  


class Board;



class BasePiece {
    // Базовый класс фигуры, абстрактный класс
public:
    BasePiece(PieceType type, PieceColor color, Point init_position) 
    : type{type}, color{color}, position{init_position}{}

    virtual ~BasePiece() = default;

    PieceColor getColor() const { return color; }
    PieceType getType() const { return type; }
    Point getPosition() const { return position; }
    int getX() const { return position.x; }
    int getY() const { return position.y; }

    // метод для проверки чистоты пути от точки A до точки B
    bool isPathClear(const Point& to, const Board& board) const;

    // Метод для проверки может ли теоретически фигура попасть в данную точку
    virtual bool canMove(const Point& to, const Board& board) const = 0; 

    // Установить позицию служит не для перемещения фигуры !!!
    void setPosition(const Point& position) { this->position = position; }
 
private:
    PieceType type;
    PieceColor color;
    Point position;
};


class RookPiece : public BasePiece {
public:
    RookPiece(PieceColor color, const Point& init_pos) : BasePiece(PieceType::Rook, color, init_pos) {}
    bool canMove(const Point& to, const Board& board) const override;
};


class KnightPiece : public BasePiece {
public:
    KnightPiece(PieceColor color, const Point& init_pos) : BasePiece(PieceType::Knight, color, init_pos) {}
    bool canMove(const Point& to, const Board& board) const override;
};


class BishopPiece : public BasePiece {
public:
    BishopPiece(PieceColor color, const Point& init_pos) : BasePiece(PieceType::Bishop, color, init_pos) {}
    bool canMove(const Point& to, const Board& board) const override;
};


class QueenPiece : public BasePiece {
public:
    QueenPiece(PieceColor color, const Point& init_pos) : BasePiece(PieceType::Queen, color, init_pos) {}
    bool canMove(const Point& to, const Board& board) const override;
};


class KingPiece : public BasePiece {
public:
    KingPiece(PieceColor color, const Point& init_pos) : BasePiece(PieceType::King, color, init_pos) {}
    bool canMove(const Point& to, const Board& board) const override;
};


class PawnPiece : public BasePiece {
public:
    PawnPiece(PieceColor color, const Point& init_pos) : BasePiece(PieceType::Pawn, color, init_pos), firstMove(true) {}
    bool canMove(const Point& to, const Board& board) const override;
    
private:
    mutable bool firstMove;
};


#endif