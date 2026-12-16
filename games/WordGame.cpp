#include "WordGame.h"
#include <fstream>
#include <iostream>

using namespace std;

WordBoard::WordBoard(const string& filename) : bgf::Board<char>(3, 3, BLANK) {
    load_words(filename);
}

void WordBoard::load_words(const string& filename) {
    // Load 3-letter words from dictionary file
    ifstream in(filename);
    if (!in.is_open()) {
        return;
    }

    string w;
    while (in >> w) {
        if (w.size() == 3) {
            for (int i = 0; i < 3; ++i) {
                if (w[i] >= 'a' && w[i] <= 'z') {
                    w[i] = char(w[i] - 'a' + 'A');
                }
            }
            words.insert(w);
        }
    }
}

bool WordBoard::check_word(const string& s) const {
    if (s.size() != 3 || s.find(BLANK) != string::npos) {
        return false;
    }
    return words.count(s) > 0;
}

bool WordBoard::has_word_line() const {
    // Check rows and columns
    for (int i = 0; i < 3; ++i) {
        string row_str = "";
        row_str += board[i][0];
        row_str += board[i][1];
        row_str += board[i][2];

        string col_str = "";
        col_str += board[0][i];
        col_str += board[1][i];
        col_str += board[2][i];

        if (check_word(row_str) || check_word(col_str)) {
            return true;
        }
    }

    // Check main and secondary diagonals
    string d1 = "";
    d1 += board[0][0];
    d1 += board[1][1];
    d1 += board[2][2];

    string d2 = "";
    d2 += board[0][2];
    d2 += board[1][1];
    d2 += board[2][0];

    return check_word(d1) || check_word(d2);
}


bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char ch = move.get_symbol();
// Convert lowercase letter to uppercase
    if (ch >= 'a' && ch <= 'z') {
        ch = char(ch - 'a' + 'A');
    }
// Make sure cell is inside the grid and empty
    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }
    if (ch < 'A' || ch > 'Z') {
        return false;
    }

    board[r][c] = ch;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
// Clear the cell if it is valid and not already empty
    if (!in_bounds(r, c) || board[r][c] == BLANK) {
        return false;
    }

    board[r][c] = BLANK;
    --n_moves;
    return true;


bool WordBoard::is_win(const bgf::Player<char>& player) const {
  // Player wins if the last move formed a valid 3-letter word
    (void)player;
    return has_word_line();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
   // Draw if all 9 cells are full without forming a valid word
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const {
// Return a copy of the board for AI simulation
    return make_unique<WordBoard>(*this);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> res;
    char ch = symbol;
    if (ch >= 'a' && ch <= 'z') {
        ch = char(ch - 'a' + 'A');
    }
// Collect all empty cells on the 3x3 grid
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                res.push_back(bgf::Move<char>(r, c, ch));
            }
        }
    }
    return res;
}
