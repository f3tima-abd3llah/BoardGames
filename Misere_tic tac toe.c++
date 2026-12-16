#include "Misere_TicTacToe.h"
#include <iostream>
#include <limits>

// ==================== MisereBoard ====================

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// Check if a symbol has three marks in a row
bool MisereBoard::has_three_in_a_row(char symbol) const {

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol) {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    // Check secondary diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    return false;
}

// Update board
bool MisereBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || (sym != 'X' && sym != 'O')) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    return true;
}

// In Misere, completing a line does not mean winning
bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

// The player loses if they make three in a row
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {

    return has_three_in_a_row(player.get_symbol());
}

// Draw if board is full and nobody made three in a row
bool MisereBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves == 9 &&
           !has_three_in_a_row('X') &&
           !has_three_in_a_row('O');
}


// ==================== MiserePlayer ====================

MiserePlayer::MiserePlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::HUMAN) {
}


// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// Setup the two players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::cout << "=== Misere Tic-Tac-Toe ===\n";
    std::cout << "The player who makes three in a row loses!\n\n";

    std::string name1 = prompt_player_name("Player 1");
    players[0] = std::make_shared<MiserePlayer>(name1, 'X');

    std::string name2 = prompt_player_name("Player 2");
    players[1] = std::make_shared<MiserePlayer>(name2, 'O');

    return players;
}

// Get human player's move
std::optional<bgf::Move<char>>
MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;

    std::cout << player.get_name() << " ("
              << player.get_symbol()
              << "), enter row and column (0-2): ";

    while (!(std::cin >> row >> col)) {

        std::cout << "Invalid input. Enter two numbers (0-2): ";

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}