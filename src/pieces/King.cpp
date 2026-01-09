#include "King.h"

King::King(Color color) : Piece(color) {}

char King::symbol() const {
    return getColor() == Color::White ? 'K' : 'k';
}

std::string King::name() const {
    return "King";
}

bool King::isMoveValid(int fromX, int fromY, int toX, int toY, [[maybe_unused]] bool isCapture) const {
    int dx = std::abs(toX - fromX);
    int dy = std::abs(toY - fromY);

    return (dx <= 1 && dy <= 1) && (dx + dy > 0);
}
