#include "BoardGame_Framework.h"

#include "Diamond.h"
#include "FiveByFive_TicTacToe.h"
#include "four in raw.h"
#include "FourByFour_Game.h"
#include "Infinity_TicTacToe.h"
#include "Memory_TicTacToe.h"
#include "Misere_tic tac toe.h"
#include "numerical tic tac toe.h"
#include "Pyramid_Game.h"
#include "Word_TicTacToe.h"

#include <iostream>
#include <memory>
#include <limits>

// ================= PLAY FUNCTIONS =================

void play_diamond() {
    auto ui = std::make_shared<DiamondUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourRowUI>();
    auto board = std::make_shared<FourRowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalXOUI>();
    auto board = std::make_shared<NumericalXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ================= MAIN =================

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "       FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Diamond Tic-Tac-Toe\n"
            << "2. 5x5 Tic Tac Toe\n"
            << "3. Four-in-a-row\n"
            << "4. 4x4 Tic Tac Toe\n"
            << "5. Infinity Tic-Tac-Toe\n"
            << "6. Memory Tic-Tac-Toe\n"
            << "7. Misere Tic Tac Toe\n"
            << "8. Numerical Tic-Tac-Toe\n"
            << "9. Pyramid Tic-Tac-Toe\n"
            << "10. Word Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (choice == 0) {
            std::cout << "Exiting...\n";
            break;
        }

        switch (choice) {
        case 1:
            play_diamond();
            break;

        case 2:
            play_5x5();
            break;

        case 3:
            play_four_in_a_row();
            break;

        case 4:
            play_4x4();
            break;

        case 5:
            play_infinity();
            break;

        case 6:
            play_memory();
            break;

        case 7:
            play_misere();
            break;

        case 8:
            play_numerical();
            break;

        case 9:
            play_pyramid();
            break;

        case 10:
            play_word();
            break;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}