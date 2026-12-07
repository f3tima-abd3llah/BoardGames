#include "BoardGame_Framework.h"
#include "NumericalXO.h"
#include "Memory_TicTacToe.h"

#include <iostream>
#include <limits>
#include <memory>

// ---------- Numerical Tic-Tac-Toe (Game 9 - Hagar) ----------
void play_numerical() {
    auto ui = std::make_shared<NumericalXOUI>();
    auto board = std::make_shared<NumericalXOBoard>();
    auto players = ui->setup_players();   // Human / Random chosen here

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

// ---------- Memory Tic-Tac-Toe (Game 13 - Rawda) ----------
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();   // Human / Random chosen here

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ---------- Main Menu ----------
int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Numerical Tic-Tac-Toe (Game 9)\n"
                  << "2. Memory Tic-Tac-Toe (Game 13)\n"
                  << "3. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            play_numerical();
        }
        else if (choice == 2) {
            play_memory();
        }
        else if (choice == 3) {
            std::cout << "Goodbye!\n";
            return 0;
        }
        else {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
