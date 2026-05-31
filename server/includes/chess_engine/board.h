#ifndef BOARD_H
#define BOARD_H

#include <cstdint>
#include <memory>     
#include <vector>      
#include "types.h"
#include "piece.h"

class Board {
public:
    Board();
    virtual ~Board() = default;

    // Инициализация игрового поля
    void initBoard();

    // Поставить фигуру на клетку низкоуровневая функция которая устанавливает любую фигуру на любую клетку 
    void setPieceAt(const Point& to, std::unique_ptr<BasePiece> piece);
    void setPieceAt(const Point& from, const Point& to);

    // Получить фигуру по координатам елсли клетка пуста возвращает nullptr
    const BasePiece* getPieceAt(const Point& position) const;

    // Получить все позиции фигур определенного цвета атакующие эту клетку 
    std::vector<Point> getAttackAt(const Point& position, PieceColor color) const;

    void movePiece(const Point& from, const Point& to);

    // Проверка границ
    bool checkingBoundaries(const Point& position) const {
        return position.x >= 0 && position.x < 8 && position.y >= 0 && position.y < 8;
    }

private:
    bool gameOver;
    PieceColor currentPlayer;
    std::unique_ptr<BasePiece> grid[8][8];
};



#endif




