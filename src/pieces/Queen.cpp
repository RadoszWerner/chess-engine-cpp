#include "Queen.h"

Queen::Queen(Color color) : Piece(color) {}

char Queen::symbol() const {
    return getColor() == Color::White ? 'Q' : 'q';
}

std::string Queen::name() const {
    return "Queen";
}

bool Queen::isMoveValid(int fromX, int fromY, int toX, int toY, [[maybe_unused]] bool isCapture) const {
    int dx= toX - fromX;
    int dy= toY - fromY;

    bool isStraight = (dx == 0 || dy == 0);
    bool isDiagonal = (std::abs(dx) == std::abs(dy));

    return isStraight || isDiagonal;
}
