#include "WordGame.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;
constexpr int SIZE = 3;
constexpr int LETTERS = 26;

WordBoard::WordBoard(const string& filename) : bgf::Board<char>(SIZE, SIZE, BLANK) {
    load_words(filename); }

void WordBoard::load_words(const string& filename) {
    ifstream in(filename);
    if (!in) {
        throw runtime_error("cannot open dictionary: " + filename); }
    auto loaded = make_shared<set<string>>();
    string w;
    while (in >> w) {
        if (w.size() == SIZE) {
            for (char& ch : w) {
                if (ch >= 'a' && ch <= 'z') {
                    ch = char(ch - 'a' + 'A'); } }
            loaded->insert(w); } }
    if (loaded->empty()) {
        throw runtime_error("no usable words in: " + filename); }
    words = loaded; }

bool WordBoard::check_word(const string& s) const {
    if (s.size() != SIZE) {
        return false; }
    // skip if there is an empty cell
    for (int i = 0; i < SIZE; ++i) {
        if (s[i] == BLANK) {
            return false;
        
    } }
    return words->count(s) > 0; }

bool WordBoard::has_word_line() const {
    static constexpr int LINES[8][SIZE] = {
        {0,1,2}, {3,4,5}, {6,7,8},
        {0,3,6}, {1,4,7}, {2,5,8},
        {0,4,8}, {2,4,6} };
    string s(SIZE, BLANK);
    for (const auto& line : LINES) {
        for (int i = 0; i < SIZE; ++i) {
            s[i] = board[line[i] / SIZE][line[i] % SIZE]; }
        if (check_word(s)) {
            return true; } }
    return false; }

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char ch = move.get_symbol();

    if (ch >= 'a' && ch <= 'z') {
        ch = ch - 'a' + 'A' ; }

    // check cell and letter
    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false; } 
   
    if (ch < 'A' || ch > 'Z') {
        return false;    }
    

    board[r][c] = ch;
    ++n_moves;
    return true; }

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    // clear cell
    if (!in_bounds(r, c) || board[r][c] == BLANK) {
        return false; }
   
    board[r][c] = BLANK;
    --n_moves;
    return true; }

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    // win if a valid word is made
    return has_word_line(); }


bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    // board is full and no word
    return n_moves == SIZE * SIZE && !is_win(player); }


unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this); }


vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> res;

    // every letter in every empty cell
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    res.push_back(bgf::Move<char>(r, c, ch)); } }
        }
    }
    return res; }
// smart ai
WordSmartAI::WordSmartAI(string name, char symbol)
    : bgf::Player<char>(move(name),
      (symbol >= 'a' && symbol <= 'z') ? char(symbol - 'a' + 'A') : symbol,
      bgf::PlayerType::AI) {}

int WordSmartAI::minimax(bgf::Board<char>& b, int depth, bool is_max, int alpha, int beta) const {
    WordBoard* wb = dynamic_cast<WordBoard*>(&b);
    if (!wb) {
        return 0; }

    // stop if game ended or depth is 0
    if (wb->has_word_line()) {
        return is_max ? (-10 - depth) : (10 + depth); }

    if (b.get_n_moves() == SIZE * SIZE || depth == 0) {
        return 0; }

    vector<bgf::Move<char>> cells = b.get_valid_moves(this->symbol);
    int best = is_max ? -1000000 : 1000000;
    for (size_t i = 0; i < cells.size(); i += LETTERS) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
            b.update_board(m);
            int val = minimax(b, depth - 1, !is_max, alpha, beta);
            b.undo_move(m);
            if (is_max) {
                best = max(best, val);
                alpha = max(alpha, best); }
            else {
                best = min(best, val);
                beta = min(beta, best); }
            // alpha-beta pruning
            if (alpha >= beta) {
                return best; }
        }
    }
    return best; }

optional<bgf::Move<char>> WordSmartAI::choose_move() {
    const bgf::Board<char>* ptr = this->get_board_ptr();
    if (!ptr) {
        return nullopt; }
    

    unique_ptr<bgf::Board<char>> sim = ptr->clone();
    WordBoard* wb = dynamic_cast<WordBoard*>(sim.get());
    if (!sim || !wb) {
        return nullopt; }
    

    vector<bgf::Move<char>> cells = sim->get_valid_moves(this->symbol);
    if (cells.empty()) {
        return nullopt; }
    

    // win now if possible
    for (size_t i = 0; i < cells.size(); i += LETTERS) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
            sim->update_board(m);
            bool win_now = wb->has_word_line();
            sim->undo_move(m);
            if (win_now) {
                return m; }
        }
    }

       int best_val = -1000000;
    vector<bgf::Move<char>> best_moves;

    // try moves with depth 1
    for (size_t i = 0; i < cells.size(); i += LETTERS) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> m(cells[i].get_x(), cells[i].get_y(), ch);
            sim->update_board(m);
            // best_val - 1 keeps the scores of tied moves exact
            int val = minimax(*sim, 1, false, best_val - 1, 1000000);
            sim->undo_move(m);
            if (val > best_val) {
                best_val = val;
                best_moves.clear(); }
            if (val == best_val) {
                best_moves.push_back(m); }
        }
    }

    // pick randomly between equally good moves
    static mt19937 rng{ random_device{}() };
    uniform_int_distribution<size_t> pick(0, best_moves.size() - 1);
    return best_moves[pick(rng)]; }

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    // player 1
    string p1name = prompt_player_name("Player 1");
    bgf::PlayerType p1type = prompt_player_type("Player 1");
    shared_ptr<bgf::Player<char>> p1;
    if (p1type == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(p1name, 'A'); }
    else if (p1type == bgf::PlayerType::HUMAN) {
        p1 = make_shared<bgf::Player<char>>(p1name, 'A', p1type); }
    else {
        p1 = make_shared<WordSmartAI>(p1name, 'A'); }

    // player 2
    string p2name = prompt_player_name("Player 2");
    bgf::PlayerType p2type = prompt_player_type("Player 2");
    shared_ptr<bgf::Player<char>> p2;
    if (p2type == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(p2name, 'B'); }
    else if (p2type == bgf::PlayerType::HUMAN) {
        p2 = make_shared<bgf::Player<char>>(p2name, 'B', p2type); }
    else {
        p2 = make_shared<WordSmartAI>(p2name, 'B'); }

    return { p1, p2 }; }

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
        cout << "\n" << player.get_name() << ", enter row (0-" << SIZE - 1 << "), col (0-" << SIZE - 1 << "), and letter (A-Z): ";
    cin >> r >> c >> letter;
    // wrong input
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt; }
     if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) {
        return nullopt;  }
    // make small letter capital
    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 'a' + 'A'; }
    
    if (letter < 'A' || letter > 'Z') {
        return nullopt; }
    
    return bgf::Move<char>(r, c, letter); }
