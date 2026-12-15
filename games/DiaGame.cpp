#include "DiaGame.h"
#include <cstdlib>
#include <iostream>

using namespace std;

DiaBoard::DiaBoard() : bgf::Board<char>(7, 7, BLANK) {
    // cells too far from the center are not part of the diamond
    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {
            if (abs(r - 3) + abs(c - 3) > 3) {
                board[r][c] = OUTSIDE;
            }
        }
    }
}

bool DiaBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col)) {
        return false;
    }

    // already taken, or outside the diamond
    if (board[row][col] != BLANK) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

// looks for 'length' marks in a row going in the direction (dr, dc)
bool DiaBoard::has_line(char symbol, int length, int dr, int dc) const {
    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {
            int count = 0;
            for (int k = 0; k < length; k++) {
                int nr = r + dr * k;
                int nc = c + dc * k;
                if (in_bounds(nr, nc) && board[nr][nc] == symbol) {
                    count++;
                }
            }
            if (count == length) {
                return true;
            }
        }
    }
    return false;
}

bool DiaBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    // horizontal, vertical, diagonal, other diagonal
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    // need a line of 4 and a line of 3 in different directions
    for (int a = 0; a < 4; a++) {
        if (has_line(symbol, 4, dr[a], dc[a])) {
            for (int b = 0; b < 4; b++) {
                if (b != a && has_line(symbol, 3, dr[b], dc[b])) {
                    return true;
                }
            }
        }
    }

    return false;
}

// the diamond has 25 cells
bool DiaBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 25 && !is_win(player)) {
        return true;
    }
    return false;
}

vector<bgf::Move<char>> DiaBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {
            if (board[r][c] == BLANK) {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}

DiaConsoleUI::DiaConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> DiaConsoleUI::setup_players() {
    // player 1 is X
    string p1name = prompt_player_name("Player 1 (X)");
    bgf::PlayerType p1type = prompt_player_type("Player 1 (X)");
    shared_ptr<bgf::Player<char>> p1;
    if (p1type == bgf::PlayerType::HUMAN) {
        p1 = make_shared<bgf::Player<char>>(p1name, 'X', p1type);
    } else {
        // no smart ai for this game so it plays random
        p1 = make_shared<bgf::RandomPlayer<char>>(p1name, 'X');
    }

    // player 2 is O
    string p2name = prompt_player_name("Player 2 (O)");
    bgf::PlayerType p2type = prompt_player_type("Player 2 (O)");
    shared_ptr<bgf::Player<char>> p2;
    if (p2type == bgf::PlayerType::HUMAN) {
        p2 = make_shared<bgf::Player<char>>(p2name, 'O', p2type);
    } else {
        p2 = make_shared<bgf::RandomPlayer<char>>(p2name, 'O');
    }

    return {p1, p2};
}

optional<bgf::Move<char>> DiaConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0 to 6): ";
    cin >> row >> col;

    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
