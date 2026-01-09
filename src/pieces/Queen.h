#pragma once

#include "Piece.h"

class Queen : public Piece {
public:

    Queen(Color color);
    
    char symbol() const override;
    std::string name() const override;
    bool isMoveValid(int fromX, int fromY, int toX, int toY, bool isCapture) const override;
};
