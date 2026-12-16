#pragma once
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class FourRowBoard : public bgf::Board<char> {
    static constexpr char BLANK = ' ';

    int last_row = -1, last_col = -1;
    char last_symbol = BLANK;

    int count_direction(int r, int c, int dr, int dc, char s) const;
    int landing_row(int col) const;

public:
    FourRowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char s) const override;
};

class FourRowUI : public bgf::ConsoleUI<char> {
public:
    FourRowUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};