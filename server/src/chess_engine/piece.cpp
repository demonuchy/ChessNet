#include "piece.h"


bool BasePiece::isPathClear(const QPoint& to, const Board& board) const {
    QPoint from = position;
    if(!board.checkingBoundaries(to)) {
        return false;
    }
    int dRow = (to.y() - from.y()) == 0 ? 0 : (to.y() - from.y()) / abs(to.y() - from.y());
    int dCol = (to.x() - from.x()) == 0 ? 0 : (to.x() - from.x()) / abs(to.x() - from.x());
    int row = from.y() + dRow;
    int col = from.x() + dCol;
    while (row != to.y() || col != to.x()) {
        if (board.getPieceAt(QPoint(col, row)) != nullptr) {
            return false;
        }
        row += dRow;
        col += dCol;
    }
    const BasePiece* target = board.getPieceAt(to);
    if (target &&  target->getColor() == this->getColor()){
        return false;
    }
    return true;
}


bool RookPiece::canMove(const QPoint& to, const Board& board) const {
    if (getX() == to.x() || getY() == to.y()) {
        return isPathClear(to, board);
    }
    return false;
}


bool BishopPiece::canMove(const QPoint& to, const Board& board) const {
    if (abs(to.x() - getX()) == abs(to.y() - getY())) {
        return isPathClear(to, board);
    }
    return false;
}


bool QueenPiece::canMove(const QPoint& to, const Board& board) const {
    if (getX() == to.x() || getY() == to.y() || 
        abs(to.x() - getX()) == abs(to.y() - getY())) {
        return isPathClear(to, board);
    }
    return false;
}


bool KnightPiece::canMove(const QPoint& to, const Board& board) const {
    int dx = abs(to.x() - getX());
    int dy = abs(to.y() - getY());
    if ((dx == 2 && dy == 1) || (dx == 1 && dy == 2)){
        const BasePiece* target = board.getPieceAt(to);
        if (target && target->getColor() == getColor()) return false;
        return true;
    }
    return false;
}


bool KingPiece::canMove(const QPoint& to, const Board& board) const {
    int dx = abs(to.x() - getX());
    int dy = abs(to.y() - getY());
    if (dx <= 1 && dy <= 1) {
        const BasePiece* target = board.getPieceAt(to);
        if (target && target->getColor() == getColor()) return false;
        return true;
    }
    return false;
}


bool PawnPiece::canMove(const QPoint& to, const Board& board) const {
    int direction = (getColor() == White) ? -1 : 1;
    int dx = to.x() - getX();
    int dy = to.y() - getY();
    const BasePiece* target = board.getPieceAt(to);
    if (dx == 0 && dy == direction) {
        return target == nullptr;
    }
    if (firstMove && dx == 0 && dy == 2 * direction) {
        int midY = getY() + direction;
        return target == nullptr && board.getPieceAt(QPoint(getX(), midY)) == nullptr;
    }
    if (abs(dx) == 1 && dy == direction) {
        return target != nullptr && target->getColor() != getColor();
    }
    
    return false;
}