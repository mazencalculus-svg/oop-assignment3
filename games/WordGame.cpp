#include "WordGame.h"
#include <fstream>
#include <iostream>

using namespace std;

WordBoard::WordBoard(const string& filename) : bgf::Board<char>(3, 3, BLANK) {
    load_words(filename);
}

void WordBoard::load_words(const string& filename) {
    // read 3-letter words from file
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
    // skip if there is an empty cell
    for (int i = 0; i < 3; ++i) {
        if (s[i] == BLANK) {
            return false;
        }
    }
    return words.count(s) > 0;
}

bool WordBoard::has_word_line() const {
    // rows and cols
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

    // diagonals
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

    if (ch >= 'a' && ch <= 'z') {
        ch = char(ch - 'a' + 'A');
    }

    // check cell and letter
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

    // clear cell
    if (!in_bounds(r, c) || board[r][c] == BLANK) {
        return false;
    }

    board[r][c] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    // win if a valid word is made
    return has_word_line();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    // board is full and no word
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> res;
    char ch = symbol;
    if (ch >= 'a' && ch <= 'z') {
        ch = char(ch - 'a' + 'A');
    }

    // empty cells
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                res.push_back(bgf::Move<char>(r, c, ch));
            }
        }
    }
    return res;
}
// smart ai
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

    // stop if game ended or depth is 0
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

    unique_ptr<bgf::Board<char>> sim = ptr->clone();
    WordBoard* wb = dynamic_cast<WordBoard*>(sim.get());
    if (!sim || !wb) {
        return nullopt;
    }

    vector<bgf::Move<char>> cells = sim->get_valid_moves(this->symbol);
    if (cells.empty()) {
        return nullopt;
    }

    // win now if possible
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

    // try moves with depth 1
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

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    // player 1
    string p1name = prompt_player_name("Player 1");
    bgf::PlayerType p1type = prompt_player_type("Player 1");
    shared_ptr<bgf::Player<char>> p1;
    if (p1type == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(p1name, 'A');
    }
    else if (p1type == bgf::PlayerType::HUMAN) {
        p1 = make_shared<bgf::Player<char>>(p1name, 'A', p1type);
    }
    else {
        p1 = make_shared<WordSmartAI>(p1name, 'A');
    }

    // player 2
    string p2name = prompt_player_name("Player 2");
    bgf::PlayerType p2type = prompt_player_type("Player 2");
    shared_ptr<bgf::Player<char>> p2;
    if (p2type == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(p2name, 'B');
    }
    else if (p2type == bgf::PlayerType::HUMAN) {
        p2 = make_shared<bgf::Player<char>>(p2name, 'B', p2type);
    }
    else {
        p2 = make_shared<WordSmartAI>(p2name, 'B');
    }

    return { p1, p2 };
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
    cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
    cin >> r >> c >> letter;
    // wrong input
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    if (r < 0 || r > 2 || c < 0 || c > 2) {
        return nullopt;
    }
    // make small letter capital
    if (letter >= 'a' && letter <= 'z') {
        letter = char(letter - 'a' + 'A');
    }
    if (letter < 'A' || letter > 'Z') {
        return nullopt;
    }
    return bgf::Move<char>(r, c, letter);
}
