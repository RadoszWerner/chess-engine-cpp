#include"board.h"
#include <iostream>
#include "pieces/Pawn.h"
#include "pieces/Rook.h"
#include "pieces/Bishop.h"
#include "pieces/Queen.h"
#include "pieces/Knight.h"
#include "pieces/King.h"

Board::Board() : pieces(64) {
    // 1. PIONY
    for (int i = 0; i < 8; ++i) {
        addPiece(std::make_unique<Pawn>(Piece::Color::Black), i, 1); // Rząd 7 (indeks 1)
        addPiece(std::make_unique<Pawn>(Piece::Color::White), i, 6); // Rząd 2 (indeks 6)
    }

    addPiece(std::make_unique<Rook>(Piece::Color::Black), 0, 0);
    addPiece(std::make_unique<Knight>(Piece::Color::Black), 1, 0);
    addPiece(std::make_unique<Bishop>(Piece::Color::Black), 2, 0);
    addPiece(std::make_unique<Queen>(Piece::Color::Black), 3, 0);
    addPiece(std::make_unique<King>(Piece::Color::Black), 4, 0);
    addPiece(std::make_unique<Bishop>(Piece::Color::Black), 5, 0);
    addPiece(std::make_unique<Knight>(Piece::Color::Black), 6, 0);
    addPiece(std::make_unique<Rook>(Piece::Color::Black), 7, 0);

    addPiece(std::make_unique<Rook>(Piece::Color::White), 0, 7);
    addPiece(std::make_unique<Knight>(Piece::Color::White), 1, 7);
    addPiece(std::make_unique<Bishop>(Piece::Color::White), 2, 7);
    addPiece(std::make_unique<Queen>(Piece::Color::White), 3, 7);
    addPiece(std::make_unique<King>(Piece::Color::White), 4, 7);
    addPiece(std::make_unique<Bishop>(Piece::Color::White), 5, 7);
    addPiece(std::make_unique<Knight>(Piece::Color::White), 6, 7);
    addPiece(std::make_unique<Rook>(Piece::Color::White), 7, 7);
}

void Board::addPiece(std::unique_ptr<Piece> piece, int x, int y) {
    int index = y * 8 + x;
    pieces[index] = std::move(piece);
}

bool Board::movePiece(int fromX, int fromY, int toX, int toY, Piece::Color currentTurn) {
    int fromIndex = fromY * 8 + fromX;
    int toIndex = toY * 8 + toX;

    if(fromIndex < 0 || fromIndex >= 64 || toIndex < 0 || toIndex >= 64) {
        return false;
    }
    if(!pieces[fromIndex]) {
        return false; 
    }

    if (pieces[fromIndex]->getColor() != currentTurn) {
        std::cout << "To nie twoja figura! Czekaj na swoja kolej.\n";
        return false;
    }

    if(!pieces[fromIndex]->canJump()) {
        if(!isPathClear(fromX, fromY, toX, toY)) {
            return false;
        }
    }

    bool isCapture = false;
    if(pieces[toIndex] != nullptr) {
        if(pieces[toIndex]->getColor() != pieces[fromIndex]->getColor()){
            isCapture = true;
        }
        else {
            return false; 
        }
    }

    if(!pieces[fromIndex]->isMoveValid(fromX, fromY, toX, toY, isCapture)) {
        return false;
    }

    std::unique_ptr<Piece> capturedPiece = std::move(pieces[toIndex]);
    pieces[toIndex] = std::move(pieces[fromIndex]);
    pieces[fromIndex] = nullptr;
    if (isChecked(currentTurn)) {
        pieces[fromIndex] = std::move(pieces[toIndex]);
        pieces[toIndex] = std::move(capturedPiece);
        std::cout << "Ruch niemozliwy! Krol bylby w szachu.\n";
        return false;
    }
    return true;
}

void Board::print() const {
    std::cout << "  a b c d e f g h\n";
    for (int y = 0; y < 8; ++y) {
        std::cout << (8 - y) << " ";
        for (int x = 0; x < 8; ++x) {
            int index = y * 8 + x;
            if (pieces[index]) {
                std::cout << pieces[index]->symbol() << " ";
            } else {
                std::cout << ". ";
            }
        }
        std::cout << (8 - y) << "\n";
    }
    std::cout << "  a b c d e f g h\n";
}

bool Board::isPathClear(int fromX, int fromY, int toX, int toY) const {
    int dx = (toX - fromX) == 0 ? 0 : (toX - fromX) / std::abs(toX - fromX);
    int dy = (toY - fromY) == 0 ? 0 : (toY - fromY) / std::abs(toY - fromY);

    int x = fromX + dx;
    int y = fromY + dy;

    while(x != toX || y != toY) {
        int index = y*8+x;
        if(pieces[index] != nullptr) {
            return false;
        }
        x += dx;
        y += dy;
    }
    return true;
}


bool Board::whereIsKing(Piece::Color color, int& kX, int& kY) const {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            int index = y * 8 + x;
            if (pieces[index] && pieces[index]->getColor() == color && pieces[index]->name() == "King") {
                kX = x;
                kY = y;
                return true;
            }
        }
    }
    return false;
}

bool Board::isChecked(Piece::Color color) const {
    int kX, kY;
    if (!whereIsKing(color, kX, kY)) {
        return false;
    }
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            int index = y * 8 + x;
            if(pieces[index] && pieces[index]->getColor() != color) {
                if(pieces[index]->isMoveValid(x, y, kX, kY, true)) {
                    if(pieces[index]->canJump() || isPathClear(x, y, kX, kY)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}


bool Board::isCheckmated(Piece::Color color) {
    for (int fy = 0; fy < 8; ++fy) {
        for (int fx = 0; fx < 8; ++fx) {
            int fromIndex = fy * 8 + fx;
            
            if (!pieces[fromIndex] || pieces[fromIndex]->getColor() != color) continue;

            for (int ty = 0; ty < 8; ++ty) {
                for (int tx = 0; tx < 8; ++tx) {
                    int toIndex = ty * 8 + tx;
                    if (pieces[toIndex] && pieces[toIndex]->getColor() == color) continue;
                    bool isCapture = (pieces[toIndex] != nullptr);
                    if (!pieces[fromIndex]->isMoveValid(fx, fy, tx, ty, isCapture)) continue;
                    if (!pieces[fromIndex]->canJump()) {
                         if (!isPathClear(fx, fy, tx, ty)) continue;
                    }
                    std::unique_ptr<Piece> captured = std::move(pieces[toIndex]);
                    pieces[toIndex] = std::move(pieces[fromIndex]);

                    bool kingSafe = !isChecked(color);
                    pieces[fromIndex] = std::move(pieces[toIndex]);
                    pieces[toIndex] = std::move(captured);

                    if (kingSafe) {
                        std::cout << ">>> RATUNEK ZNALEZIONY! <<<\n";
                        std::cout << "Ruch: (" << fx << "," << fy << ") -> (" << tx << "," << ty << ")\n";
                        
                        // --- DODAJ TO: RYSOWANIE PLANSZY W KONSOLI ---
                        std::cout << "   0 1 2 3 4 5 6 7\n";
                        for(int y=0; y<8; ++y) {
                            std::cout << y << "  ";
                            for(int x=0; x<8; ++x) {
                                int idx = y*8+x;
                                if(!pieces[idx]) std::cout << ". ";
                                else {
                                    // Skrót nazwy: P - Pion, Q - Hetman, K - Król
                                    char n = pieces[idx]->name()[0]; 
                                    // Mała litera dla białych, duża dla czarnych (dla odróżnienia)
                                    if(pieces[idx]->getColor() == Piece::Color::White) n = std::tolower(n);
                                    std::cout << n << " ";
                                }
                            }
                            std::cout << "\n";
                        }
                        
                        return true; 
                    }
                }
            }
        }
        
    }
    return false;
}

//metody do testów jednostkowych
void Board::clear() {
    for (auto& piece : pieces) {
        piece.reset();
    }
}

void Board::setPiece(int x, int y, std::unique_ptr<Piece> piece) {
    if (x >= 0 && x < 8 && y >= 0 && y < 8) {
        pieces[y * 8 + x] = std::move(piece);
    }
}