#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SusBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int s_score = 0;
    int u_score = 0;
    int lines_at(int x, int y) const;
public:
    SusBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int score(char symbol) const;
};

class SusConsoleUI : public bgf::ConsoleUI<char> {
public:
    SusConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
