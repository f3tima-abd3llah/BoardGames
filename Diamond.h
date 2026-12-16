#pragma once

#include "BoardGame_Framework.h"
#include <cmath>

class DiamondBoard : public bgf::Board<char> {

private:

    struct Segment {
        std::vector<std::pair<int, int>> cells;
        int direction;
    };

    std::vector<Segment> get_segments(char symbol, int length) const;

public:

    DiamondBoard();

    bool is_valid_position(int x, int y) const;

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>>
        get_valid_moves(char symbol) const override;
};


class DiamondUI : public bgf::ConsoleUI<char> {

public:

    DiamondUI();

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};


