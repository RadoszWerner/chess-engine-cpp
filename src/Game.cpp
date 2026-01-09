#include "Game.h"
#include <iostream>

Game::Game() : currentTurn(Piece::Color::White) {}

bool Game::parsePosition(std::string input, int& x, int& y) {
    if (input.length() != 2) return false;

    x=std::tolower(input[0]) - 'a';
    y = 8 - (input[1] - '0');

    return (x >= 0 && x < 8 && y >= 0 && y < 8);
}

void Game::switchTurn() {
    currentTurn = (currentTurn == Piece::Color::White) ? Piece::Color::Black : Piece::Color::White;
}

void Game::start() {
    std::string fromStr, toStr;
    int fx, fy, tx, ty;

    while (true) {
        std::cout << "\n--- SZACHOWNICA ---\n";
        board.print();
        std::cout << (currentTurn == Piece::Color::White ? "Bialy" : "Czarny") << " na ruchu.\n";
        std::cout << "Podaj ruch (np. a2 a3): ";
        
        if (!(std::cin >> fromStr >> toStr)) {
            break;
        }

        if (!parsePosition(fromStr, fx, fy) || !parsePosition(toStr, tx, ty)) {
            std::cout << "Nieprawidlowy format pola! Uzyj np. a2\n";
            continue; 
        }

        if (board.movePiece(fx, fy, tx, ty, currentTurn)) {
            std::cout << "Ruch wykonany!\n";
            switchTurn(); 
            
            if (board.isChecked(currentTurn)) {
                std::cout << "\n!!! SZACH !!!\n";
                
                if (!board.isCheckmated(currentTurn)) {
                    board.print();
                    std::cout << "\n-----------------------------------\n";
                    std::cout << " SZACH MAT! Wygrywaja " 
                              << (currentTurn == Piece::Color::White ? "Czarne" : "Biale") << "!\n";
                    std::cout << "-----------------------------------\n";
                    break;
                }
            }
            else {
                if (!board.isCheckmated(currentTurn)) {
                    board.print();
                    std::cout << "\n-----------------------------------\n";
                    std::cout << " PAT! Remis (Brak legalnych ruchow).\n";
                    std::cout << "-----------------------------------\n";
                    break; 
                }
            }

        } else {
            std::cout << "Ruch niemozliwy! (Zla figura, blokada lub krol bylby w szachu)\n";
        }
    }
}