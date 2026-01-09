#pragma once

#include <memory>
#include <vector>
#include "pieces/Piece.h"
#include "pieces/Rook.h"

class Board {
public:
    Board();
    void addPiece(std::unique_ptr<Piece> piece, int x, int y);
    bool movePiece(int fromX, int fromY, int toX, int toY, Piece::Color currentTurn);
    void print() const;
    bool isPathClear(int fromX, int fromY, int toX, int toY) const;
    bool whereIsKing(Piece::Color color, int& x, int& y) const;
    bool isChecked(Piece::Color color) const;
    bool isCheckmated(Piece::Color color);
    //metody do testów jednostkowych
    void clear();
    void setPiece(int x, int y, std::unique_ptr<Piece> piece);
private:
    std::vector<std::unique_ptr<Piece>> pieces;
};
