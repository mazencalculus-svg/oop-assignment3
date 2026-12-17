#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class MisBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int SIZE = 3;
    static constexpr int CELL_COUNT = 9;
    bool has_three(char symbol) const;

public:
    MisBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MisConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
