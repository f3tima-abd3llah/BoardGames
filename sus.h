#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
    static constexpr char BLANK = ' ';
    int scores[2] = { 0, 0 };

    int count_sus() const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(int i) const {
        return scores[i];
    }
};

class SUSUI : public bgf::ConsoleUI<char> {
    const SUSBoard* board = nullptr;
    std::string names[2];

public:
    SUSUI();

    void set_board(const SUSBoard* b) {
        board = b;
    }

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};