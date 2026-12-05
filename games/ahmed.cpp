#include "NumGame.h"
#include <iostream>
using namespace std;

bool NumBoard::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true; }
        
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }
    return false; }





bool NumBoard::is_draw(const bgf::Player<int>& player) const {
    if (is_win(player)) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                return false;
    } } }
    return true; }



NumConsoleUI::NumConsoleUI() : bgf::ConsoleUI<int>(3) {
}

array<shared_ptr<bgf::Player<int>>, 2> NumConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<int>>, 2> players;

    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    if (type1 == bgf::PlayerType::RANDOM) {
        players[0] = make_shared<bgf::RandomPlayer<int>>(name1, 1);
    } else {
        players[0] = make_shared<bgf::Player<int>>(name1, 1, type1);
    }

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    if (type2 == bgf::PlayerType::RANDOM) {
        players[1] = make_shared<bgf::RandomPlayer<int>>(name2, 2);
    } else {
        players[1] = make_shared<bgf::Player<int>>(name2, 2, type2);
    }

    return players;
}

optional<bgf::Move<int>> NumConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int r, c, val;
    cout << player.get_name() << ", enter row, col, and number: ";
    cin >> r >> c >> val;
    return bgf::Move<int>(r, c, val);
}
