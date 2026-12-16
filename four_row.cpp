#include "four_row.h"
#include <iostream>
#include <limits>

FourRowBoard::FourRowBoard() : bgf::Board<char>(6, 7, BLANK) {}

int FourRowBoard::landing_row(int col) const {
    for (int r = rows - 1; r >= 0; r--) {
        if (board[r][col] == BLANK)
            return r;
    }
    return -1;
}

bool FourRowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= columns || symbol == BLANK)
        return false;

    int row = landing_row(col);

    if (row == -1)
        return false;

    board[row][col] = symbol;
    n_moves++;

    last_row = row;
    last_col = col;
    last_symbol = symbol;

    return true;
}

int FourRowBoard::count_direction(
    int r, int c, int dr, int dc, char s) const {

    int count = 0;
    r += dr;
    c += dc;

    while (in_bounds(r, c) && board[r][c] == s) {
        count++;
        r += dr;
        c += dc;
    }

    return count;
}

bool FourRowBoard::is_win(const bgf::Player<char>& player) const {
    if (last_row == -1 || player.get_symbol() != last_symbol)
        return false;

    int directions[4][2] = {
        { 0, 1 },{ 1, 0 },{ 1, 1 },{ 1, -1 }
    };

    for (auto& d : directions) {
        int total = 1
            + count_direction(last_row, last_col, d[0], d[1], last_symbol)
            + count_direction(last_row, last_col, -d[0], -d[1], last_symbol);

        if (total >= 4)
            return true;
    }

    return false;
}

bool FourRowBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == rows * columns;
}

std::vector<bgf::Move<char>>
FourRowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int col = 0; col < columns; col++) {
        int row = landing_row(col);

        if (row != -1)
            moves.emplace_back(row, col, symbol);
    }

    return moves;
}

FourRowUI::FourRowUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourRowUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string name = prompt_player_name(
            i == 0 ? "Player X" : "Player O");

        int choice;

        std::cout << "1. Human\n2. Random Computer\nChoice: ";

        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Choose 1 or 2: ";
        }

        if (choice == 1)
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol);
    }

    return players;
}

std::optional<bgf::Move<char>>
FourRowUI::get_human_move(const bgf::Player<char>& player) {
    int col;

    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), choose column (0-6): ";

    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}