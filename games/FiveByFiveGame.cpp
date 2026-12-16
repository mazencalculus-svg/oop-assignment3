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


/* Smart AI */

FiveByFiveSmartAI::FiveByFiveSmartAI(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFiveSmartAI::other_sym() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveSmartAI::score_board(const bgf::Board<char>& b) const {
    const FiveByFiveBoard* fbf = dynamic_cast<const FiveByFiveBoard*>(&b);
    if (!fbf) {
        return 0;
    }
// Compare 3-in-a-row counts for both players
    int my_cnt = fbf->count_lines(this->symbol);
    int opp_cnt = fbf->count_lines(other_sym());
    return my_cnt - opp_cnt;
}

int FiveByFiveSmartAI::minimax(bgf::Board<char>& b, int depth, bool is_max) const {
    if (depth == 0 || b.get_n_moves() >= 24) {
        return score_board(b);
    }

    vector<bgf::Move<char>> moves = b.get_valid_moves(is_max ? this->symbol : other_sym());
    if (moves.empty()) {
        return score_board(b);
    }

    if (is_max) {
        int best = -1000000;
        for (int i = 0; i < (int)moves.size(); ++i) {
            b.update_board(moves[i]);
            int val = minimax(b, depth - 1, false);
            b.undo_move(moves[i]);
            if (val > best) {
                best = val;
            }
        }
        return best;
    }
    else {
        int best = 1000000;
        for (int i = 0; i < (int)moves.size(); ++i) {
            b.update_board(moves[i]);
            int val = minimax(b, depth - 1, true);
            b.undo_move(moves[i]);
            if (val < best) {
                best = val;
            }
        }
        return best;
    }
}

optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    const bgf::Board<char>* ptr = this->get_board_ptr();
    if (!ptr) {
        return nullopt;
    }
// Work on a copy so the real board is untouched
    unique_ptr<bgf::Board<char>> sim = ptr->clone();
    if (!sim) {
        return nullopt;
    }

    vector<bgf::Move<char>> moves = sim->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return nullopt;
    }

    int best_val = -1000000;
    bgf::Move<char> best_move = moves[0];

    // Depth 2 to keep moves fast
    for (int i = 0; i < (int)moves.size(); ++i) {
        sim->update_board(moves[i]);
        int val = minimax(*sim, 2, false);
        sim->undo_move(moves[i]);
        if (val > best_val) {
            best_val = val;
            best_move = moves[i];
        }
    }

    return best_move;
}
// Console UI

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    // Create player object based on chosen type
    auto create_player = [this](const string& label, char sym) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<FiveByFiveSmartAI>(name, sym);
        }
        return make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and col (0-4): ";

    // Clear bad or out-of-range input
    while (!(cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        cin.clear();
        string skip_line;
        getline(cin, skip_line);
        cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    // Return valid move coordinates
    return bgf::Move<char>(r, c, player.get_symbol());
}
