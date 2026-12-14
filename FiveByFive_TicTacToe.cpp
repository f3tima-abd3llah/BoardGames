
#include "FiveByFive_TicTacToe.h"

#include <iostream>
#include <limits>
#include <string>
#include <algorithm>


// ==================== FiveByFiveBoard ====================

// Constructor
FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}


// Update Board
bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (n_moves >= 24)
        return false;

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}


// Count Lines
int FiveByFiveBoard::count_lines(char symbol) const {

    int count = 0;

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int end_x = i + 2 * dx;
                int end_y = j + 2 * dy;

                if (!in_bounds(end_x, end_y))
                    continue;

                if (board[i][j] == symbol &&
                    board[i + dx][j + dy] == symbol &&
                    board[end_x][end_y] == symbol) {

                    count++;
                }
            }
        }
    }

    return count;
}


// Check Win
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_lines(symbol) > count_lines(opponent);
}


// Check Lose
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_lines(symbol) < count_lines(opponent);
}


// Check Draw
bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_lines(symbol) == count_lines(opponent);
}


// Undo Move
bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}


// Clone Board
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {

    return std::make_unique<FiveByFiveBoard>(*this);
}


// Get Valid Moves
std::vector<bgf::Move<char>>
FiveByFiveBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            if (board[i][j] == BLANK) {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}


// ==================== Smart AI ====================

// Constructor
FiveByFiveSmartAI::FiveByFiveSmartAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}


// Get Opponent Symbol
char FiveByFiveSmartAI::opponent_symbol() const {

    return (this->symbol == 'X') ? 'O' : 'X';
}


// Count Lines on Simulated Board
int FiveByFiveSmartAI::count_lines(
    const bgf::Board<char>& sim_board,
    char symbol
) const {

    int count = 0;

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < sim_board.get_rows(); i++) {

        for (int j = 0; j < sim_board.get_columns(); j++) {

            for (int d = 0; d < 4; d++) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int end_x = i + 2 * dx;
                int end_y = j + 2 * dy;

                if (!sim_board.in_bounds(end_x, end_y))
                    continue;

                if (sim_board.get_cell(i, j) == symbol &&
                    sim_board.get_cell(i + dx, j + dy) == symbol &&
                    sim_board.get_cell(end_x, end_y) == symbol) {

                    count++;
                }
            }
        }
    }

    return count;
}


// Evaluate Board
int FiveByFiveSmartAI::evaluate_board(
    const bgf::Board<char>& sim_board
) const {

    char ai = this->symbol;
    char opponent = opponent_symbol();

    if (sim_board.get_n_moves() >= 24) {

        return 1000 * (
            count_lines(sim_board, ai) -
            count_lines(sim_board, opponent)
        );
    }

    int score = 0;

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < sim_board.get_rows(); i++) {

        for (int j = 0; j < sim_board.get_columns(); j++) {

            for (int d = 0; d < 4; d++) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int end_x = i + 2 * dx;
                int end_y = j + 2 * dy;

                if (!sim_board.in_bounds(end_x, end_y))
                    continue;

                int ai_count = 0;
                int opponent_count = 0;

                for (int k = 0; k < 3; k++) {

                    char cell = sim_board.get_cell(
                        i + k * dx,
                        j + k * dy
                    );

                    if (cell == ai)
                        ai_count++;

                    else if (cell == opponent)
                        opponent_count++;
                }

                if (opponent_count == 0) {

                    if (ai_count == 3)
                        score += 100;

                    else if (ai_count == 2)
                        score += 8;

                    else if (ai_count == 1)
                        score += 2;
                }

                else if (ai_count == 0) {

                    if (opponent_count == 3)
                        score -= 100;

                    else if (opponent_count == 2)
                        score -= 9;

                    else if (opponent_count == 1)
                        score -= 2;
                }
            }
        }
    }

    return score;
}


// Minimax Algorithm with Alpha-Beta Pruning
int FiveByFiveSmartAI::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool maximizing,
    int alpha,
    int beta
) const {

    if (depth == 0 || sim_board.get_n_moves() >= 24)
        return evaluate_board(sim_board);

    char current_symbol = maximizing ? this->symbol : opponent_symbol();

    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate_board(sim_board);

    int best_score;

    if (maximizing) {

        best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth - 1, false, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }
    }

    else {

        best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth - 1, true, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }
    }

    return best_score;
}


// Choose Best Move
std::optional<bgf::Move<char>>
FiveByFiveSmartAI::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {

        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board,
            2,
            false,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max()
        );

        sim_board->undo_move(move);

        if (score > best_score) {

            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


// ==================== FiveByFiveConsoleUI ====================

// Constructor
FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


// Setup Players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players() {

    auto create_player = [](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name;

        std::cout << "\nEnter " << label << " name: ";
        std::getline(std::cin >> std::ws, name);

        int choice;

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "3. Smart AI\n";
        std::cout << "Your choice: ";

        while (!(std::cin >> choice) || (choice != 1 && choice != 2 && choice != 3)) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid choice. Enter 1, 2 or 3: ";
        }

        if (choice == 2) {

            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        if (choice == 3) {

            return std::make_shared<FiveByFiveSmartAI>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    players[0] = create_player("Player 1 (X)", 'X');

    players[1] = create_player("Player 2 (O)", 'O');

    return players;
}


// Get Human Move
std::optional<bgf::Move<char>>
FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    while (true) {

        std::cout << "\n" << player.get_name()
                  << " (" << player.get_symbol() << ")\n";

        std::cout << "Enter row (0-4): ";

        if (!(std::cin >> x)) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input. Enter a number.\n";

            continue;
        }

        std::cout << "Enter column (0-4): ";

        if (!(std::cin >> y)) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input. Enter a number.\n";

            continue;
        }

        if (x < 0 || x >= 5 || y < 0 || y >= 5) {

            std::cout << "Invalid position. Choose between 0 and 4.\n";

            continue;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}
