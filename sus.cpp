#include "sus.h"
#include <iostream>
#include <cctype>
#include <limits>

bool is_sus(char a, char b, char c) {
    return a == 'S' && b == 'U' && c == 'S';
}

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus() const {
    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (is_sus(board[i][0], board[i][1], board[i][2]))
            count++;

        if (is_sus(board[0][i], board[1][i], board[2][i]))
            count++;
    }

    if (is_sus(board[0][0], board[1][1], board[2][2]))
        count++;

    if (is_sus(board[0][2], board[1][1], board[2][0]))
        count++;

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = std::toupper((unsigned char)move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    if (letter != 'S' && letter != 'U')
        return false;

    int player = n_moves % 2;
    int old = count_sus();

    board[x][y] = letter;
    n_moves++;

    scores[player] += count_sus() - old;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>&) const {
    return n_moves == 9 && scores[0] > scores[1];
}

bool SUSBoard::is_lose(const bgf::Player<char>&) const {
    return n_moves == 9 && scores[1] > scores[0];
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && scores[0] == scores[1];
}

std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, 'S');
                moves.emplace_back(i, j, 'U');
            }
        }
    }

    return moves;
}

SUSUI::SUSUI() : bgf::ConsoleUI<char>(3) {}

void SUSUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    bgf::ConsoleUI<char>::display_board_matrix(matrix);

    if (board != nullptr) {
        std::cout << "Score: " << names[0] << " = "
            << board->get_score(0) << " | "
            << names[1] << " = "
            << board->get_score(1) << "\n";
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        names[i] = prompt_player_name(i == 0 ? "Player 1" : "Player 2");

        int choice;

        std::cout << "1. Human\n2. Random Computer\nChoice: ";

        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Choose 1 or 2: ";
        }

        char symbol = (i == 0) ? '1' : '2';

        if (choice == 1)
            players[i] = std::make_shared<bgf::Player<char>>(
                names[i], symbol, bgf::PlayerType::HUMAN);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                names[i], symbol);
    }

    return players;
}

std::optional<bgf::Move<char>>
SUSUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    char letter;

    std::cout << player.get_name()
        << " enter row, column and letter (S/U): ";

    if (!(std::cin >> row >> col >> letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, letter);
}