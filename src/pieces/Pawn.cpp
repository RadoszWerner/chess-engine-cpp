#include "Pawn.h"

Pawn::Pawn(Color color) : Piece(color) {}

char Pawn::symbol() const {
    return getColor() == Color::White ? 'P' : 'p';
}

std::string Pawn::name() const {
    return "Pawn";
}

bool Pawn::isMoveValid(int fromX, int fromY, int toX, int toY, bool isCapture) const {
    int direction  = (getColor() == Color::White) ? -1 : 1;
    int startRow  = (getColor() == Color::White) ? 6 : 1;
    int dx= toX - fromX;
    int dy= toY - fromY;

    if(dy*direction <=0) {
        return false;
    }
    if(!isCapture) {
        if(dx != 0) {
            return false;
        }
        if(dy == direction) {
            return true;
        }
        if(dy == 2*direction && fromY == startRow) {
            return true;
        }
        return false;
    }
    else{
        if (std::abs(dx) ==1 && dy == direction) {
            return true;
        }
    }
    return false;
}
