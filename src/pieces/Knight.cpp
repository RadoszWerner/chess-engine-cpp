#include "Knight.h"
#include <cmath>

Knight::Knight(Color color) : Piece(color) {}

char Knight::symbol() const {
    return getColor() == Color::White ? 'N' : 'n';
}

std::string Knight::name() const {
    return "Knight";
}

bool Knight::isMoveValid(int fromX, int fromY, int toX, int toY, [[maybe_unused]] bool isCapture) const {
    int dx = std::abs(toX - fromX);
    int dy = std::abs(toY - fromY);

    return (dx * dy == 2);
}