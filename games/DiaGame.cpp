#include "DiaGame.h"
#include <cstdlib>
#include <iostream>

using namespace std;

DiaBoard::DiaBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {
    // cells too far from the center are not part of the diamond
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (abs(r - CENTER) + abs(c - CENTER) > RADIUS) {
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
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            int count = 0;
            for (int k = 0; k < length; k++) {
                int nr = r + dr * k;
                int nc = c + dc * k;
                if (!in_bounds(nr, nc) || board[nr][nc] != symbol) {
                    break;
                }
                count++;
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
    const array<pair<int, int>, 4> directions = {{{0, 1}, {1, 0}, {1, 1}, {1, -1}}};

    // need a line of 4 and a line of 3 in different directions
    for (size_t a = 0; a < directions.size(); a++) {
        if (has_line(symbol, 4, directions[a].first, directions[a].second)) {
            for (size_t b = 0; b < directions.size(); b++) {
                if (b != a && has_line(symbol, 3, directions[b].first, directions[b].second)) {
                    return true;
                }
            }
        }
    }

    return false;
}

// the diamond has 25 cells
bool DiaBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == CELL_COUNT && !is_win(player);
}

vector<bgf::Move<char>> DiaBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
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
        if (cin.eof()) {
            return nullopt;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return bgf::Move<char>(row, col, player.get_symbol());
}
