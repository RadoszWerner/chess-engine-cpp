#pragma once
#include <string>

class Piece {
public:
    enum class Color {
        White,
        Black
    };
    explicit Piece(Color color) : color(color) {};

    virtual ~Piece() = default;

    Color getColor() const { return color; }

    virtual char symbol() const = 0;
    virtual std::string name() const = 0;
    virtual bool isMoveValid(int fromX, int fromY, int toX, int toY, bool isCapture) const = 0;
    virtual bool canJump() const { return false; }

private:
    Color color;
};