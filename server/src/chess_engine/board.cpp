#include "chess_engine/board.h"
#include "chess_engine/piece.h"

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
    grid[7][0] = std::unique_ptr<BasePiece>(new RookPiece(White, Point(0, 7)));
    grid[7][1] = std::unique_ptr<BasePiece>(new KnightPiece(White, Point(1, 7)));
    grid[7][2] = std::unique_ptr<BasePiece>(new BishopPiece(White, Point(2, 7)));
    grid[7][3] = std::unique_ptr<BasePiece>(new QueenPiece(White, Point(3, 7)));
    grid[7][4] = std::unique_ptr<BasePiece>(new KingPiece(White, Point(4, 7)));
    grid[7][5] = std::unique_ptr<BasePiece>(new BishopPiece(White, Point(5, 7)));
    grid[7][6] = std::unique_ptr<BasePiece>(new KnightPiece(White, Point(6, 7)));
    grid[7][7] = std::unique_ptr<BasePiece>(new RookPiece(White, Point(7, 7)));
    for (int i = 0; i < 8; i++) {
        grid[6][i] = std::unique_ptr<BasePiece>(new PawnPiece(White, Point(i, 6)));
    }
    grid[0][0] = std::unique_ptr<BasePiece>(new RookPiece(Black, Point(0, 0)));
    grid[0][1] = std::unique_ptr<BasePiece>(new KnightPiece(Black, Point(1, 0)));
    grid[0][2] = std::unique_ptr<BasePiece>(new BishopPiece(Black, Point(2, 0)));
    grid[0][3] = std::unique_ptr<BasePiece>(new QueenPiece(Black, Point(3, 0)));
    grid[0][4] = std::unique_ptr<BasePiece>(new KingPiece(Black, Point(4, 0)));
    grid[0][5] = std::unique_ptr<BasePiece>(new BishopPiece(Black, Point(5, 0)));
    grid[0][6] = std::unique_ptr<BasePiece>(new KnightPiece(Black, Point(6, 0)));
    grid[0][7] = std::unique_ptr<BasePiece>(new RookPiece(Black, Point(7, 0)));
    for (int i = 0; i < 8; i++) {
        grid[1][i] = std::unique_ptr<BasePiece>(new PawnPiece(Black, Point(i, 1)));
    }
}

// Поставить фигуру на клетку низкоуровневая функция которая устанавливает любую фигуру на любую клетку 
void Board::setPieceAt(const Point& to, std::unique_ptr<BasePiece> piece) {
    if (!piece) return;
    if (!checkingBoundaries(to)) return;
    piece->setPosition(to);
    grid[to.y][to.x] = std::move(piece);
}

void Board::setPieceAt(const Point& from, const Point& to){
    auto piece = std::move(grid[from.y][from.x]);
    if (piece) {
        setPieceAt(to, std::move(piece));
    }
}

// Получить фигуру по координатам елсли клетка пуста возвращает nullptr
const BasePiece* Board::getPieceAt(const Point& position) const {
    if (!checkingBoundaries(position)) return nullptr;
    return grid[position.y][position.x].get();
}

// Получить все позиции фигур определенного цвета атакующие эту клетку 
std::vector<Point> Board::getAttackAt(const Point& position, PieceColor color) const {
    std::vector<Point> attacks;
    for(int y = 0; y < 8; y++){
        for(int x = 0; x < 8; x++){
            Point currentPosition(x, y);
            const BasePiece* current = getPieceAt(currentPosition);
            if(current && current->getColor() == color && current->canMove(position, *this)){
                attacks.push_back(currentPosition);
            }
        }
    }
    return attacks;
}


void Board::movePiece(const Point& from, const Point& to) {
    const BasePiece* piece = getPieceAt(from);
    if (!piece) return;
    if (!piece->canMove(to, *this)) return;
    setPieceAt(from, to);
}


