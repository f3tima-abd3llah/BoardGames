#include "Word_TicTacToe.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>


const std::set<std::string>& WordBoard::load_dictionary() {

    static std::set<std::string> words;
    static bool loaded = false;

    if (loaded) {
        return words;
    }

    std::ifstream file("dic.txt");

    if (!file.is_open()) {
        std::cerr << "Error: dic.txt was not found. Check the working directory.\n";
        loaded = true;
        return words;
    }

    std::string word;

    while (std::getline(file, word)) {

        if (!word.empty() && word.back() == '\r') {
            word.pop_back();
        }

        if (word.length() == 3) {
            words.insert(word);
        }
    }

    loaded = true;

    return words;
}


WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {

    load_dictionary();
}


bool WordBoard::is_valid_word(const std::string& word) const {

    const auto& words = load_dictionary();

    return words.find(word) != words.end();
}


bool WordBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;
    n_moves++;

    return true;
}


bool WordBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;

    return true;
}


bool WordBoard::is_win(const bgf::Player<char>&) const {

    std::string word;

    for (int i = 0; i < 3; i++) {

        word = "";

        for (int j = 0; j < 3; j++) {
            word += board[i][j];
        }

        if (is_valid_word(word)) {
            return true;
        }
    }

    for (int j = 0; j < 3; j++) {

        word = "";

        for (int i = 0; i < 3; i++) {
            word += board[i][j];
        }

        if (is_valid_word(word)) {
            return true;
        }
    }

    word = "";

    for (int i = 0; i < 3; i++) {
        word += board[i][i];
    }

    if (is_valid_word(word)) {
        return true;
    }

    word = "";

    for (int i = 0; i < 3; i++) {
        word += board[i][2 - i];
    }

    if (is_valid_word(word)) {
        return true;
    }

    return false;
}


bool WordBoard::is_draw(const bgf::Player<char>&) const {

    return n_moves == 9;
}


std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {

    return std::make_unique<WordBoard>(*this);
}


std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (board[i][j] == BLANK) {

                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }

    return moves;
}


WordSmartAI::WordSmartAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}


std::optional<bgf::Move<char>> WordSmartAI::choose_move() {

    const bgf::Board<char>* current_board = get_board_ptr();

    if (current_board == nullptr) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves =
        current_board->get_valid_moves(get_symbol());

    if (moves.empty()) {
        return std::nullopt;
    }

    for (const auto& move : moves) {

        auto test_board = current_board->clone();

        test_board->update_board(move);

        if (test_board->is_win(*this)) {
            return move;
        }
    }

    char opponent_symbol = (get_symbol() == 'X') ? 'O' : 'X';

    bgf::Player<char> opponent(
        "Opponent",
        opponent_symbol,
        bgf::PlayerType::HUMAN
    );

    std::vector<bgf::Move<char>> opponent_moves =
        current_board->get_valid_moves(opponent_symbol);

    for (const auto& opponent_move : opponent_moves) {

        auto test_board = current_board->clone();

        test_board->update_board(opponent_move);

        if (test_board->is_win(opponent)) {

            for (const auto& move : moves) {

                if (move.get_x() == opponent_move.get_x() &&
                    move.get_y() == opponent_move.get_y()) {

                    return move;
                }
            }
        }
    }

    return moves[0];
}


WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordConsoleUI::setup_players() {

    auto create_player = [&](const std::string& name, char symbol) {

        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::RANDOM) {
            return std::shared_ptr<bgf::Player<char>>(
                std::make_shared<bgf::RandomPlayer<char>>(name, symbol)
            );
        }

        if (type == bgf::PlayerType::AI) {
            return std::shared_ptr<bgf::Player<char>>(
                std::make_shared<WordSmartAI>(name, symbol)
            );
        }

        return std::shared_ptr<bgf::Player<char>>(
            std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            )
        );
    };

    std::string name1 = prompt_player_name("Player 1");
    auto player1 = create_player(name1, 'X');

    std::string name2 = prompt_player_name("Player 2");
    auto player2 = create_player(name2, 'O');

    return { player1, player2 };
}


std::optional<bgf::Move<char>>
WordConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;
    char letter;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")\n";

    std::cout << "Enter row (0-2): ";

    if (!(std::cin >> x)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "Enter column (0-2): ";

    if (!(std::cin >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "Enter a letter (A-Z): ";

    if (!(std::cin >> letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter))
    );

    if (x < 0 || x > 2 || y < 0 || y > 2 ||
        letter < 'A' || letter > 'Z') {
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, letter);
}