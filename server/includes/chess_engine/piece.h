#ifndef BOARD_H
#define BOARD_H

#include <cstdint>
#include <QPoint>


class Board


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


class BasePiece {
    // Базовый класс фигуры, абстрактный класс
public:

    PieceType type;
    PieceColor color;
    QPoint position;

    BasePiece(PieceType type, PieceColor color, QPoint init_position) 
    : type{type}, color{color}, position{init_position}{}

    virtual ~BasePiece() = default;

    PieceColor getColor() const { return color }
    PieceType getType() const { return color }
    QPoint getPosition() const { return position }

    // метод для проверки чистоты пути от точки A до точки B
    bool isPathClear(const QPoint& to, const Board& board) const;

    // Метод для проверки может ли теоретически фигура попасть в данную точку
    virtual bool canMove(const QPoint& to, const Board& board) const; 

    // Установить позицию служит не для перемещения фигуры !!!
    void setPosition(const QPoint& position) {this->position = position}
 
private:
    PieceType type;
    PieceColor color;
    QPoint position;
};


class RookPiece : public BasePiece {
public:
    RookPiece(PieceColor color, const QPoint& init_pos) : BasePiece(PieceType::Rook, color, init_pos) {}
    bool canMove(const QPoint& to, const Board& board) const override;
};


class KnightPiece : public BasePiece {
public:
    KnightPiece(PieceColor color, const QPoint& init_pos) : BasePiece(PieceType::Knight, color, init_pos) {}
    bool canMove(const QPoint& to, const Board& board) const override;
};


class BishopPiece : public BasePiece {
public:
    BishopPiece(PieceColor color, const QPoint& init_pos) : BasePiece(PieceType::Bishop, color, init_pos) {}
    bool canMove(const QPoint& to, const Board& board) const override;
};


class QueenPiece : public BasePiece {
public:
    QueenPiece(PieceColor color, const QPoint& init_pos) : BasePiece(PieceType::Queen, color, init_pos) {}
    bool canMove(const QPoint& to, const Board& board) const override;
};


class KingPiece : public BasePiece {
public:
    KingPiece(PieceColor color, const QPoint& init_pos) : BasePiece(PieceType::King, color, init_pos) {}
    bool canMove(const QPoint& to, const Board& board) const override;
};


class PawnPiece : public BasePiece {
public:
    PawnPiece(PieceColor color, const QPoint& init_pos) : BasePiece(PieceType::Pawn, color, init_pos), firstMove(true) {}
    bool canMove(const QPoint& to, const Board& board) const override;
    
private:
    mutable bool firstMove;
};


#endif