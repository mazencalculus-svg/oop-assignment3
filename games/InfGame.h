#pragma once

#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <queue>
class InfBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::queue<int> hist; //10r+c where r and c is row and col to use 4 bytes instead of 8 (there is only 3 cols and rows so pair of ints is a waste)
public:
    InfBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool simple_is_win(char symbol) const;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;


    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};