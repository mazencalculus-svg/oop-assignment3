#include "FiveByFiveGame.h"
#include <iostream>

using namespace std;

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();
// Check bounds and make sure cell is empty
    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == BLANK) {
        return false;
    }

    board[r][c] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveBoard::count_lines(char sym) const {
    int total = 0;
// Rows
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                ++total;
            }
        }
    }
// Columns
    for (int c = 0; c < 5; ++c) {
        for (int r = 0; r <= 2; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                ++total;
            }
        }
    }
// Diagonals inside 3x3 blocks
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                ++total;
            }
            if (board[r][c + 2] == sym && board[r + 1][c + 1] == sym && board[r + 2][c] == sym) {
                ++total;
            }
        }
    }

    return total;
}


bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    // Winner is decided after 24 moves
    if (n_moves < 24) {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_lines(me) > count_lines(opp);
}


bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_lines(me) == count_lines(opp);
}

unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return make_unique<FiveByFiveBoard>(*this);
}

vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}
