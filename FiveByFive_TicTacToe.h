
#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <vector>
#include <string>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int count_lines(char symbol) const;

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


// ==================== Smart AI ====================

class FiveByFiveSmartAI : public bgf::Player<char> {
private:
    char opponent_symbol() const;

    int count_lines(const bgf::Board<char>& sim_board, char symbol) const;

    int evaluate_board(const bgf::Board<char>& sim_board) const;

    int minimax(bgf::Board<char>& sim_board, int depth, bool maximizing, int alpha, int beta) const;

public:
    FiveByFiveSmartAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
