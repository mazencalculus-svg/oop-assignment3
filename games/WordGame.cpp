#include "WordGame.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

namespace {
char to_upper_letter(char ch) {
    return static_cast<char>(toupper(static_cast<unsigned char>(ch)));
}
}

WordBoard::WordBoard(const string& dict_file) : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

void WordBoard::load_dictionary(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& c : word) {
                c = to_upper_letter(c);
            }
            if (all_of(word.begin(), word.end(), [](char c) { return c >= 'A' && c <= 'Z'; })) {
                dictionary.insert(word);
            }
        }
    }
}

bool WordBoard::is_valid_word(const string& word) const {
    if (word.size() != 3 || word.find(BLANK) != string::npos) {
        return false;
    }
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::has_winning_line() const {
    for (int i = 0; i < 3; ++i) {
        string row_w = { board[i][0], board[i][1], board[i][2] };
        string col_w = { board[0][i], board[1][i], board[2][i] };
        if (is_valid_word(row_w) || is_valid_word(col_w)) {
            return true;
        }
    }

    string diag1 = { board[0][0], board[1][1], board[2][2] };
    string diag2 = { board[0][2], board[1][1], board[2][0] };
    return is_valid_word(diag1) || is_valid_word(diag2);
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = to_upper_letter(move.get_symbol());

    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }
    if (sym < 'A' || sym > 'Z') {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == BLANK) {
        return false;
    }

    board[r][c] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return has_winning_line();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    char sym = to_upper_letter(symbol);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.push_back(bgf::Move<char>(r, c, sym));
            }
        }
    }

    return moves;
}

/* ==================== WordSmartAI ==================== */

WordSmartAI::WordSmartAI(string name, char symbol)
    : bgf::Player<char>(move(name), to_upper_letter(symbol), bgf::PlayerType::AI) {
}

char WordSmartAI::opponent_symbol() const {
    return (this->symbol == 'A') ? 'B' : 'A';
}

int WordSmartAI::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    const auto* wb = dynamic_cast<const WordBoard*>(&sim_board);
    if (!wb) return 0;

    if (wb->has_winning_line()) {
        // Whoever just played completed a valid 3-letter word
        return is_maximizing ? (-10 - depth) : (10 + depth);
    }
    if (sim_board.get_n_moves() == 9 || depth == 0) {
        return 0;
    }

    char active_sym = is_maximizing ? this->symbol : opponent_symbol();
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(active_sym);

    if (is_maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& move : moves) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> candidate(move.get_x(), move.get_y(), ch);
                sim_board.update_board(candidate);
                int score = minimax(sim_board, depth - 1, alpha, beta, false);
                sim_board.undo_move(candidate);

                best = max(best, score);
                alpha = max(alpha, best);
                if (beta <= alpha) {
                    return best;
                }
            }
        }
        return best;
    }
    else {
        int best = numeric_limits<int>::max();
        for (const auto& move : moves) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> candidate(move.get_x(), move.get_y(), ch);
                sim_board.update_board(candidate);
                int score = minimax(sim_board, depth - 1, alpha, beta, true);
                sim_board.undo_move(candidate);

                best = min(best, score);
                beta = min(beta, best);
                if (beta <= alpha) {
                    return best;
                }
            }
        }
        return best;
    }
}

optional<bgf::Move<char>> WordSmartAI::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    const auto* wb = dynamic_cast<const WordBoard*>(sim_board.get());
    if (!wb) return nullopt;

    vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return nullopt;

    // Immediate winning letter check first
    for (const auto& move : moves) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> candidate(move.get_x(), move.get_y(), ch);
            sim_board->update_board(candidate);
            bool wins_now = wb->has_winning_line();
            sim_board->undo_move(candidate);
            if (wins_now) {
                return candidate;
            }
        }
    }

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = bgf::Move<char>(moves[0].get_x(), moves[0].get_y(), 'E');

    for (const auto& move : moves) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> candidate(move.get_x(), move.get_y(), ch);
            sim_board->update_board(candidate);
            int score = minimax(*sim_board, 2, numeric_limits<int>::min(), numeric_limits<int>::max(), false);
            sim_board->undo_move(candidate);

            if (score > best_score) {
                best_score = score;
                best_move = candidate;
            }
        }
    }

    return best_move;
}

/* ==================== WordConsoleUI ==================== */

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto make_one = [this](const string& label, char default_sym) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, default_sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<WordSmartAI>(name, default_sym);
        }
        return make_shared<bgf::Player<char>>(name, default_sym, bgf::PlayerType::HUMAN);
    };

    return {
        make_one("Player 1", 'A'),
        make_one("Player 2", 'B')
    };
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
    cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";

    while (!(cin >> r >> c >> letter) || r < 0 || r > 2 || c < 0 || c > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    letter = to_upper_letter(letter);
    if (letter < 'A' || letter > 'Z') {
        return nullopt;
    }

    return bgf::Move<char>(r, c, letter);
}



