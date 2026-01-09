#pragma once
#include "Board.h"
#include "pieces/Piece.h"

class Game {
private:
    Board board;
    Piece::Color currentTurn;
    bool parsePosition(std::string input, int& x, int& y);

public:
    Game();
    void start();
    
private:
    void switchTurn();
};