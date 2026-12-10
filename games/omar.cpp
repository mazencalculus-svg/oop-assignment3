#include "MemGame.h"

using namespace std;

bool MemBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col)) {
        return false;
    }

    if (board[row][col] != BLANK) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

bool MemBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}
