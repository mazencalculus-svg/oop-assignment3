#include "MisGame.h"
#include <iostream>

using namespace std;

MisBoard::MisBoard() : bgf::Board<char>(3, 3, BLANK) {}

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
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) {
            return true;
        }
    }

    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }

    return false;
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
    if (n_moves == 9 && !has_three(player.get_symbol())) {
        return true;
    }
    return false;
}

vector<bgf::Move<char>> MisBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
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

    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column: ";
    cin >> row >> col;

    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
