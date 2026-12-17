#include "MisGame.h"
#include <iostream>

using namespace std;

MisBoard::MisBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {}

bool MisBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col)) {
        return false;
    }

    // cell is already taken
    if (board[row][col] != BLANK) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

// true if this symbol has 3 in a row anywhere on the board
bool MisBoard::has_three(char symbol) const {
        auto has_line = [this, symbol](int r1, int c1, int r2, int c2, int r3, int c3) {
        return board[r1][c1] == symbol && board[r2][c2] == symbol && board[r3][c3] == symbol;
    };

    for (int i = 0; i < SIZE; i++) {
        if (has_line(i, 0, i, 1, i, 2) || has_line(0, i, 1, i, 2, i)) {
            return true;
        }
    }

    return has_line(0, 0, 1, 1, 2, 2) || has_line(0, 2, 1, 1, 2, 0);
}

// making 3 in a row is a loss
bool MisBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

// draw when the board is full and nobody made a line
bool MisBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == CELL_COUNT && !has_three(player.get_symbol());
}

vector<bgf::Move<char>> MisBoard::get_valid_moves(char symbol) const {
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

MisConsoleUI::MisConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> MisConsoleUI::setup_players() {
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

optional<bgf::Move<char>> MisConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0 to 2): ";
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
