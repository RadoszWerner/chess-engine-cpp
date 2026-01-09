#pragma once

#include "Piece.h"

class Knight : public Piece {
public:
    Knight(Color color);
    char symbol() const override;
    std::string name() const override;
    bool isMoveValid(int fromX, int fromY, int toX, int toY, bool isCapture) const override;
    bool canJump() const override { return true; } 
};