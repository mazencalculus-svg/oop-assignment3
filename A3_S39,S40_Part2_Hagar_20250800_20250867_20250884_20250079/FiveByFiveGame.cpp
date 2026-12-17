#include "FiveByFiveGame.h"
#include <iostream>

using namespace std;

constexpr int SIZE = 5;
constexpr int MAX_MOVES = SIZE * SIZE - 1;

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();
    
    if (sym != 'X' && sym != 'O') {
        return false; }
    // check if move is inside and cell is empty
    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;}

    board[r][c] = sym;
    ++n_moves;
    return true; }

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    // make cell empty again
       if (!in_bounds(r, c) || board[r][c] == BLANK || board[r][c] != move.get_symbol()) {
        return false; }

    board[r][c] = BLANK;
    --n_moves;
    return true; }

int FiveByFiveBoard::count_lines(char sym) const {
    int total = 0;

    // rows
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c <= SIZE - 3; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                ++total; } }
    }

    // cols
    for (int c = 0; c < SIZE; ++c) {
        for (int r = 0; r <= SIZE - 3; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                ++total; } }
    }
    // diagonals
    for (int r = 0; r <= SIZE - 3; ++r) {
        for (int c = 0; c <= SIZE - 3; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                ++total; }
            if (board[r][c + 2] == sym && board[r + 1][c + 1] == sym && board[r + 2][c] == sym) {
                ++total; } }
    }
    return total; }

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    // wait until 24 moves
    if (n_moves < MAX_MOVES) {
        return false; }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_lines(me) > count_lines(opp); }

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false; }
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_lines(me) < count_lines(opp); }

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false; }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    // same score means draw
    return count_lines(me) == count_lines(opp); }

unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return make_unique<FiveByFiveBoard>(*this); }

vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    // get all empty cells
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.push_back(bgf::Move<char>(r, c, symbol)); } }
    }
    return moves; }

FiveByFiveSmartAI::FiveByFiveSmartAI(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {}

char FiveByFiveSmartAI::other_sym() const {
    return (this->symbol == 'X') ? 'O' : 'X'; }

int FiveByFiveSmartAI::score_board(const bgf::Board<char>& b) const {
    const FiveByFiveBoard* fbf = dynamic_cast<const FiveByFiveBoard*>(&b);
    if (!fbf) {
        return 0; }

    // my lines minus other player lines
    int my_cnt = fbf->count_lines(this->symbol);
    int opp_cnt = fbf->count_lines(other_sym());
    return my_cnt - opp_cnt; }

int FiveByFiveSmartAI::minimax(bgf::Board<char>& b, int depth, bool is_max) const {
    if (depth == 0 || b.get_n_moves() >= MAX_MOVES) {
        return score_board(b); }

    vector<bgf::Move<char>> moves = b.get_valid_moves(is_max ? this->symbol : other_sym());
    if (moves.empty()) {
        return score_board(b); }

    if (is_max) {
        int best = -1000000;
        for (size_t i = 0; i < moves.size(); ++i) {
            b.update_board(moves[i]);
            int val = minimax(b, depth - 1, false);
            b.undo_move(moves[i]);
            if (val > best) {
                best = val; }
        }
        return best; }
        
    else {
        int best = 1000000;
        for (size_t i = 0; i < moves.size(); ++i) {
            b.update_board(moves[i]);
            int val = minimax(b, depth - 1, true);
            b.undo_move(moves[i]);
            if (val < best) {
                best = val; }
        }
        return best; }  }

optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    const bgf::Board<char>* ptr = this->get_board_ptr();
    if (!ptr) {
        return nullopt; }

    // copy board for testing moves
    unique_ptr<bgf::Board<char>> sim = ptr->clone();
    if (!sim) {
        return nullopt; }

    vector<bgf::Move<char>> moves = sim->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return nullopt; }

    int best_val = -1000000;
    bgf::Move<char> best_move = moves[0];

    // depth 2 so it is fast
    for (size_t i = 0; i < moves.size(); ++i) {
        sim->update_board(moves[i]);
        int val = minimax(*sim, 2, false);
        sim->undo_move(moves[i]);
        if (val > best_val) {
            best_val = val;
            best_move = moves[i]; }
    }

    return best_move; }

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    // player 1 is X
    string p1name = prompt_player_name("Player 1 (X)");
    bgf::PlayerType p1type = prompt_player_type("Player 1 (X)");
    shared_ptr<bgf::Player<char>> p1;
    if (p1type == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(p1name, 'X'); }
    else if (p1type == bgf::PlayerType::HUMAN) {
        p1 = make_shared<bgf::Player<char>>(p1name, 'X', p1type); }
    else {
        p1 = make_shared<FiveByFiveSmartAI>(p1name, 'X'); }

    // player 2 is O
    string p2name = prompt_player_name("Player 2 (O)");
    bgf::PlayerType p2type = prompt_player_type("Player 2 (O)");
    shared_ptr<bgf::Player<char>> p2;
    if (p2type == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(p2name, 'O'); }
    else if (p2type == bgf::PlayerType::HUMAN) {
        p2 = make_shared<bgf::Player<char>>(p2name, 'O', p2type); }
    else {
        p2 = make_shared<FiveByFiveSmartAI>(p2name, 'O'); }

    return { p1, p2 }; }

optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
        auto b = dynamic_cast<const FiveByFiveBoard*>(player.get_board_ptr());
    if (b) {
        cout << "Lines - X: " << b->count_lines('X') << "  O: " << b->count_lines('O') << "\n"; }
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter row and col (0-" << SIZE - 1 << "): ";
    cin >> r >> c;
    // wrong input
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt; }
      if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) {
        return nullopt; }
    return bgf::Move<char>(r, c, player.get_symbol()); }
