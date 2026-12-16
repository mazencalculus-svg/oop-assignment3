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
    if (s.size() != 3) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        if (s[i] == BLANK) {
            return false;
        }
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


// Smart AI

WordSmartAI::WordSmartAI(string name, char symbol)
    : bgf::Player<char>(move(name),
      (symbol >= 'a' && symbol <= 'z') ? char(symbol - 'a' + 'A') : symbol,
      bgf::PlayerType::AI) {
}

int WordSmartAI::minimax(bgf::Board<char>& b, int depth, bool is_max) const {
    WordBoard* wb = dynamic_cast<WordBoard*>(&b);
    if (!wb) {
        return 0;
    }
// Base cases: winning line formed, board full, or depth limit reached
    if (wb->has_word_line()) {
        return is_max ? (-10 - depth) : (10 + depth);
    }
    if (b.get_n_moves() == 9 || depth == 0) {
        return 0;
    }

    vector<bgf::Move<char>> cells = b.get_valid_moves(this->symbol);
    if (is_max) {
        int best = -1000000;
        for (int i = 0; i < (int)cells.size(); ++i) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
                b.update_board(m);
                int val = minimax(b, depth - 1, false);
                b.undo_move(m);
                if (val > best) {
                    best = val;
                }
            }
        }
        return best;
    }
    else {
        int best = 1000000;
        for (int i = 0; i < (int)cells.size(); ++i) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
                b.update_board(m);
                int val = minimax(b, depth - 1, true);
                b.undo_move(m);
                if (val < best) {
                    best = val;
                }
            }
        }
        return best;
    }
}

optional<bgf::Move<char>> WordSmartAI::choose_move() {
    const bgf::Board<char>* ptr = this->get_board_ptr();
    if (!ptr) {
        return nullopt;
    }
// Simulate moves on a cloned board
    unique_ptr<bgf::Board<char>> sim = ptr->clone();
    WordBoard* wb = dynamic_cast<WordBoard*>(sim.get());
    if (!sim || !wb) {
        return nullopt;
    }

    vector<bgf::Move<char>> cells = sim->get_valid_moves(this->symbol);
    if (cells.empty()) {
        return nullopt;
    }

    // Take an immediate winning move if available
    for (int i = 0; i < (int)cells.size(); ++i) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
            sim->update_board(m);
            bool win_now = wb->has_word_line();
            sim->undo_move(m);
            if (win_now) {
                return m;
            }
        }
    }

    int best_val = -1000000;
    bgf::Move<char> best_move(cells[0].get_x(), cells[0].get_y(), 'A');
// Evaluate remaining moves using shallow minimax
    for (int i = 0; i < (int)cells.size(); ++i) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
            sim->update_board(m);
            int val = minimax(*sim, 1, false);
            sim->undo_move(m);
            if (val > best_val) {
                best_val = val;
                best_move = m;
            }
        }
    }

    return best_move;
}



// Console UI

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char def_sym) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, def_sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<WordSmartAI>(name, def_sym);
        }
        return make_shared<bgf::Player<char>>(name, def_sym, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", 'A'),
        create_player("Player 2", 'B')
    };
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
    cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";

    // Clear invalid input and discard the rest of the line
    while (!(cin >> r >> c >> letter) || r < 0 || r > 2 || c < 0 || c > 2) {
        cin.clear();
        string skip_line;
        getline(cin, skip_line);
        cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    if (letter >= 'a' && letter <= 'z') {
        letter = char(letter - 'a' + 'A');
    }
    if (letter < 'A' || letter > 'Z') {
        return nullopt;
    }

    return bgf::Move<char>(r, c, letter);
}
