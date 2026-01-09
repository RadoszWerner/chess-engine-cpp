#include <iostream>
#include <cassert>
#include "Board.h"
#include "pieces/Pawn.h"
#include "pieces/Rook.h"
#include "pieces/King.h"

// Makro pomocnicze, żeby testy ładnie wyglądały
#define ASSERT_TRUE(condition) \
    if (!(condition)) { std::cerr << "FAIL: " << #condition << "\n"; std::abort(); } \
    else { std::cout << "OK: " << #condition << "\n"; }

void testPawnMove() {
    std::cout << "Test: Ruch Piona\n";
    Board b;
    b.clear();
    
    // Ustawiamy piona na e2 (4, 6)
    b.setPiece(4, 6, std::make_unique<Pawn>(Piece::Color::White));

    // Ruch o 1 pole (e2 -> e3)
    ASSERT_TRUE(b.movePiece(4, 6, 4, 5, Piece::Color::White) == true);
    
    // Ruch o 2 pola (e3 -> e5)
    b.setPiece(4, 5, std::make_unique<Pawn>(Piece::Color::White));
}

void testCheckDetection() {
    std::cout << "Test: Wykrywanie Szacha\n";
    Board b;
    b.clear();

    b.setPiece(4, 7, std::make_unique<King>(Piece::Color::White));
    b.setPiece(4, 0, std::make_unique<Rook>(Piece::Color::Black));
    ASSERT_TRUE(b.isChecked(Piece::Color::White) == true);
    b.setPiece(4, 6, std::make_unique<Pawn>(Piece::Color::White));
    ASSERT_TRUE(b.isChecked(Piece::Color::White) == false);
}

void testFoolMate() {
    std::cout << "Test: Mat w 2 ruchach\n";
    Board b; 
    
    b.movePiece(5, 6, 5, 5, Piece::Color::White);
    b.movePiece(4, 1, 4, 3, Piece::Color::Black);
    b.movePiece(6, 6, 6, 4, Piece::Color::White);
    
    // Sprawdzamy czy czarne dają szacha
    ASSERT_TRUE(b.isCheckmated(Piece::Color::White) == true);
    b.movePiece(3, 0, 7, 4, Piece::Color::Black);

    // Sprawdzanie mata
    ASSERT_TRUE(b.isChecked(Piece::Color::White) == true);
    ASSERT_TRUE(b.isCheckmated(Piece::Color::White) == true);
}

int main() {
    testPawnMove();
    testCheckDetection();
    testFoolMate();
    return 0;
}