#include "board.h"
#include "piece.h"

Board::Board() : gameOver{false}, currentPlayer{White} {
    initBoard();
}

// Инициализация игрового поля
void Board::initBoard() {
    for(int y = 0; y < 8; y++){
        for(int x = 0; x < 8; x++){
            grid[y][x] = nullptr;
        }
    }
    grid[7][0] = std::unique_ptr<BasePiece>(new RookPiece(White, QPoint(0, 7)));
    grid[7][1] = std::unique_ptr<BasePiece>(new KnightPiece(White, QPoint(1, 7)));
    grid[7][2] = std::unique_ptr<BasePiece>(new BishopPiece(White, QPoint(2, 7)));
    grid[7][3] = std::unique_ptr<BasePiece>(new QueenPiece(White, QPoint(3, 7)));
    grid[7][4] = std::unique_ptr<BasePiece>(new KingPiece(White, QPoint(4, 7)));
    grid[7][5] = std::unique_ptr<BasePiece>(new BishopPiece(White, QPoint(5, 7)));
    grid[7][6] = std::unique_ptr<BasePiece>(new KnightPiece(White, QPoint(6, 7)));
    grid[7][7] = std::unique_ptr<BasePiece>(new RookPiece(White, QPoint(7, 7)));
    for (int i = 0; i < 8; i++) {
        grid[6][i] = std::unique_ptr<BasePiece>(new PawnPiece(White, QPoint(i, 6)));
    }
    grid[0][0] = std::unique_ptr<BasePiece>(new RookPiece(Black, QPoint(0, 0)));
    grid[0][1] = std::unique_ptr<BasePiece>(new KnightPiece(Black, QPoint(1, 0)));
    grid[0][2] = std::unique_ptr<BasePiece>(new BishopPiece(Black, QPoint(2, 0)));
    grid[0][3] = std::unique_ptr<BasePiece>(new QueenPiece(Black, QPoint(3, 0)));
    grid[0][4] = std::unique_ptr<BasePiece>(new KingPiece(Black, QPoint(4, 0)));
    grid[0][5] = std::unique_ptr<BasePiece>(new BishopPiece(Black, QPoint(5, 0)));
    grid[0][6] = std::unique_ptr<BasePiece>(new KnightPiece(Black, QPoint(6, 0)));
    grid[0][7] = std::unique_ptr<BasePiece>(new RookPiece(Black, QPoint(7, 0)));
    for (int i = 0; i < 8; i++) {
        grid[1][i] = std::unique_ptr<BasePiece>(new PawnPiece(Black, QPoint(i, 1)));
    }
}

// Поставить фигуру на клетку низкоуровневая функция которая устанавливает любую фигуру на любую клетку 
void Board::setPieceAt(const QPoint& to, std::unique_ptr<BasePiece> piece) {
    if (!piece) return;
    if (!checkingBoundaries(to)) return;
    piece->setPosition(to);
    grid[to.y()][to.x()] = std::move(piece);
}

void Board::setPieceAt(const QPoint& from, const QPoint& to){
    auto piece = std::move(grid[from.y()][from.x()]);
    if (piece) {
        setPieceAt(to, std::move(piece));
    }
}

// Получить фигуру по координатам елсли клетка пуста возвращает nullptr
const BasePiece* Board::getPieceAt(const QPoint& position) const {
    if (!checkingBoundaries(position)) return nullptr;
    return grid[position.y()][position.x()].get();
}

// Получить все позиции фигур определенного цвета атакующие эту клетку 
QVector<QPoint> Board::getAttackAt(const QPoint& position, PieceColor color) const {
    QVector<QPoint> attacks;
    for(int y = 0; y < 8; y++){
        for(int x = 0; x < 8; x++){
            QPoint currentPosition(x,y);
            const BasePiece* current = getPieceAt(currentPosition);
            if(current && current->getColor() == color && current->canMove(position, *this)){
                attacks.append(currentPosition);
            }
        }
    }
    return attacks;
}

// Двинуть фигуру потом реализую
void movePiece() {

}


