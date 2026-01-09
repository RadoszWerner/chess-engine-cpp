#include "Bishop.h"

Bishop::Bishop(Color color) : Piece(color) {}

char Bishop::symbol() const {
    return getColor() == Color::White ? 'B' : 'b';
}

std::string Bishop::name() const {
    return "Bishop";
}

bool Bishop::isMoveValid(int fromX, int fromY, int toX, int toY, [[maybe_unused]] bool isCapture) const {
    int dx= toX - fromX;
    int dy= toY - fromY;

    if(std::abs(dx) != std::abs(dy)) {
        return false;
    }
    return true;
}
