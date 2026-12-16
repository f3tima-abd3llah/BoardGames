#include "BoardGame_Framework.h"
#include "Diamond.h"
#include <iostream>
#include <limits>
#include <string>
#include <cmath>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, ' ') {
}

// Check valid diamond position
bool DiamondBoard::is_valid_position(int x, int y) const {

    if (!in_bounds(x, y))
        return false;

    return std::abs(x - 3) + std::abs(y - 3) <= 3;
}

// ==================== Update Board ====================

bool DiamondBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_position(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    ++n_moves;

    return true;
}

// ==================== Get Segments ====================

std::vector<DiamondBoard::Segment>
DiamondBoard::get_segments(char symbol, int length) const {

    std::vector<Segment> segments;

    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};

    for (int direction = 0; direction < 4; direction++) {

        for (int i = 0; i < 7; i++) {
            for (int j = 0; j < 7; j++) {

                Segment segment;
                segment.direction = direction;

                bool valid = true;

                for (int k = 0; k < length; k++) {

                    int x = i + k * dx[direction];
                    int y = j + k * dy[direction];

                    if (!is_valid_position(x, y) ||
                        board[x][y] != symbol) {

                        valid = false;
                        break;
                    }

                    segment.cells.push_back({x, y});
                }

                if (valid)
                    segments.push_back(segment);
            }
        }
    }

    return segments;
}

// ==================== Check Win ====================

bool DiamondBoard::is_win(
    const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    auto three_lines = get_segments(symbol, 3);
    auto four_lines = get_segments(symbol, 4);

    for (const auto& line3 : three_lines) {
        for (const auto& line4 : four_lines) {

            if (line3.direction == line4.direction)
                continue;

            for (const auto& cell3 : line3.cells) {
                for (const auto& cell4 : line4.cells) {

                    if (cell3 == cell4)
                        return true;
                }
            }
        }
    }

    return false;
}

// ==================== Check Draw ====================

bool DiamondBoard::is_draw(
    const bgf::Player<char>& player) const {

    return n_moves == 25;
}

// ==================== Get Valid Moves ====================

std::vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {

            if (is_valid_position(i, j) &&
                board[i][j] == ' ') {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== DiamondUI ====================

DiamondUI::DiamondUI()
    : bgf::ConsoleUI<char>(3) {
}

// Display Board

void DiamondUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    std::cout << "\n======= DIAMOND TIC TAC TOE =======\n\n";

    std::cout << "     ";

    for (int j = 0; j < 7; j++)
        std::cout << j << "   ";

    std::cout << "\n\n";

    for (int i = 0; i < 7; i++) {

        std::cout << i << "    ";

        for (int j = 0; j < 7; j++) {

            if (std::abs(i - 3) + std::abs(j - 3) <= 3) {
                std::cout << "[" << matrix[i][j] << "] ";
            }
            else {
                std::cout << "    ";
            }
        }

        std::cout << "\n\n";
    }
}

// ==================== Setup Players ====================

std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string name;

        std::cout << "Enter Player " << i + 1 << " name: ";
        std::getline(std::cin >> std::ws, name);

        int choice;

        std::cout << "\nChoose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "Your choice: ";

        while (!(std::cin >> choice) ||
            choice < 1 || choice > 2) {

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        char symbol = (i == 0) ? 'X' : 'O';

        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
    }

    return players;
}

// ==================== Human Move ====================

std::optional<bgf::Move<char>>
DiamondUI::get_human_move(
    const bgf::Player<char>& player) {

    int x, y;

    std::cout << player.get_name()
        << " (" << player.get_symbol() << ")";

    std::cout << "\nEnter row and column: ";

    if (!(std::cin >> x >> y)) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(
        x, y, player.get_symbol()
    );
}