#include "FiveByFiveGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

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

int FiveByFiveBoard::count_three_in_a_row(char symbol) const {
    int cnt = 0;

    // Horizontal 3-in-a-row windows
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == symbol && board[r][c + 1] == symbol && board[r][c + 2] == symbol) {
                ++cnt;
            }
        }
    }

    // Vertical 3-in-a-row windows
    for (int c = 0; c < 5; ++c) {
        for (int r = 0; r <= 2; ++r) {
            if (board[r][c] == symbol && board[r + 1][c] == symbol && board[r + 2][c] == symbol) {
                ++cnt;
            }
        }
    }

    // Main and anti-diagonal 3x3 subgrid diagonals
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c + 2] == symbol) {
                ++cnt;
            }
            if (board[r][c + 2] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c] == symbol) {
                ++cnt;
            }
        }
    }

    return cnt;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    // Game resolves after 24 moves (one cell remains empty)
    if (n_moves < 24) {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    return count_three_in_a_row(me) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    return count_three_in_a_row(me) == count_three_in_a_row(opp);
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

/* ==================== FiveByFiveSmartAI ==================== */

FiveByFiveSmartAI::FiveByFiveSmartAI(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFiveSmartAI::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveSmartAI::evaluate_board(const bgf::Board<char>& sim_board) const {
    const auto* fbf = dynamic_cast<const FiveByFiveBoard*>(&sim_board);
    if (!fbf) return 0;

    int my_lines = fbf->count_three_in_a_row(this->symbol);
    int opp_lines = fbf->count_three_in_a_row(opponent_symbol());

    if (sim_board.get_n_moves() >= 24) {
        if (my_lines > opp_lines) return 10000 + (my_lines - opp_lines) * 100;
        if (opp_lines > my_lines) return -10000 - (opp_lines - my_lines) * 100;
        return 0;
    }

    return (my_lines - opp_lines) * 100;
}

int FiveByFiveSmartAI::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    if (depth == 0 || sim_board.get_n_moves() >= 24) {
        return evaluate_board(sim_board);
    }

    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(is_maximizing ? this->symbol : opponent_symbol());
    if (moves.empty()) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth - 1, alpha, beta, false);
            sim_board.undo_move(move);

            best = max(best, score);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth - 1, alpha, beta, true);
            sim_board.undo_move(move);

            best = min(best, score);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return nullopt;

    // Depth limit keeps response fast on a 5x5 grid
    int max_depth = 3;
    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = moves[0];

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, max_depth - 1, numeric_limits<int>::min(), numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

/* ==================== FiveByFiveConsoleUI ==================== */

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto make_one = [this](const string& label, char sym) -> shared_ptr<bgf::Player<char>> {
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
        make_one("Player 1 (X)", 'X'),
        make_one("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and col (0-4): ";

    while (!(cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}
