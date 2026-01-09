#include "Rook.h"

Rook::Rook(Color color) : Piece(color) {}

char Rook::symbol() const {
    return getColor() == Color::White ? 'R' : 'r';
}

std::string Rook::name() const {
    return "Rook";
}

bool Rook::isMoveValid(int fromX, int fromY, int toX, int toY, [[maybe_unused]] bool isCapture) const {
    int dx= toX - fromX;
    int dy= toY - fromY;

    return (dx == 0 || dy == 0);
}
