#ifndef BOARD_H
#define BOARD_H

#include <cstdint>
#include <QPoint>
#include "piece.h"


class Board {
public:
    Board();
    virtual ~Board() = default;

    // Инициализация игрового поля
    void initBoard();

    // Поставить фигуру на клетку низкоуровневая функция которая устанавливает любую фигуру на любую клетку 
    void setPieceAt(const QPoint& to, std::unique_ptr<BasePiece> piece);
    void setPieceAt(const QPoint& from, const QPoint& to);

    // Получить фигуру по координатам елсли клетка пуста возвращает nullptr
    void getPieceAt(const QPoint& position) const;

    // Получить все позиции фигур определенного цвета атакующие эту клетку 
    QVector<Qpoint> getAttackAt(const QPoint& position, PieceColor color) const;

    // Проверка границ
    bool checkingBoundaries(const QPoint& position) const {
        return position.x() >= 0 && position.x() < 8 && position.y() >= 0 && position.y() < 8;
    }

private:
    bool gameOver;
    PieceColor currentPlayer;
    std::unique_ptr<BasePiece> grid[8][8];
};



#endif




