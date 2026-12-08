#include "NumericalXO.h"

// ===============================
// NumericalXOBoard
// ===============================

// Constructor
NumericalXOBoard::NumericalXOBoard()
    : bgf::Board<int>(3, 3, 0) {
}

// Update Board
bool NumericalXOBoard::update_board(
    const bgf::Move<int>& move) {

    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != 0)
        return false;

    if (number < 1 || number > 9)
        return false;

    if (used[number])
        return false;

    // Check odd/even turn
    if (n_moves % 2 == 0 && number % 2 == 0)
        return false;

    if (n_moves % 2 == 1 && number % 2 != 0)
        return false;

    board[x][y] = number;
    used[number] = true;

    last_number = number;
    last_x = x;
    last_y = y;

    n_moves++;

    return true;
}

// Check winning line
bool NumericalXOBoard::check_line(int x, int y) const {

    int sum = 0;

    // Row
    for (int j = 0; j < 3; j++)
        sum += board[x][j];

    if (sum == 15)
        return true;

    // Column
    sum = 0;

    for (int i = 0; i < 3; i++)
        sum += board[i][y];

    if (sum == 15)
        return true;

    // Main diagonal
    if (x == y) {
        sum = 0;

        for (int i = 0; i < 3; i++)
            sum += board[i][i];

        if (sum == 15)
            return true;
    }

    // Secondary diagonal
    if (x + y == 2) {
        sum = 0;

        for (int i = 0; i < 3; i++)
            sum += board[i][2 - i];

        if (sum == 15)
            return true;
    }

    return false;
}

// Check Win
bool NumericalXOBoard::is_win(
    const bgf::Player<int>& player) const {

    if (last_number == 0)
        return false;

    if (player.get_symbol() != last_number % 2)
        return false;

    return check_line(last_x, last_y);
}

// Check Draw
bool NumericalXOBoard::is_draw(
    const bgf::Player<int>& player) const {

    return n_moves == 9;
}

// Get Valid Moves
std::vector<bgf::Move<int>>
NumericalXOBoard::get_valid_moves(int symbol) const {

    std::vector<bgf::Move<int>> moves;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 0)
                continue;

            for (int number = 1; number <= 9; number++) {

                if (used[number])
                    continue;

                if (symbol == 1 && number % 2 == 1)
                    moves.emplace_back(i, j, number);

                if (symbol == 0 && number % 2 == 0)
                    moves.emplace_back(i, j, number);
            }
        }
    }

    return moves;
}


// ===============================
// NumericalXOUI
// ===============================

// Constructor
NumericalXOUI::NumericalXOUI()
    : bgf::ConsoleUI<int>(3) {
}

// Setup Players
std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalXOUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string name = prompt_player_name(
            i == 0 ? "Odd Player" : "Even Player"
        );

        bgf::PlayerType type = prompt_player_type(name);

        int symbol = (i == 0) ? 1 : 0;

        if (type == bgf::PlayerType::HUMAN) {

            players[i] = std::make_shared<bgf::Player<int>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else {

            players[i] = std::make_shared<bgf::RandomPlayer<int>>(
                name, symbol
            );
        }
    }

    return players;
}

// Get Human Move
std::optional<bgf::Move<int>>
NumericalXOUI::get_human_move(
    const bgf::Player<int>& player) {

    int number, row, col;

    std::cout << "\n" << player.get_name();

    if (player.get_symbol() == 1)
        std::cout << " (Odd numbers: 1, 3, 5, 7, 9)";
    else
        std::cout << " (Even numbers: 2, 4, 6, 8)";

    std::cout << "\nEnter your number: ";
    std::cin >> number;

    std::cout << "Enter row: ";
    std::cin >> row;

    std::cout << "Enter column: ";
    std::cin >> col;

    return bgf::Move<int>(row, col, number);
}