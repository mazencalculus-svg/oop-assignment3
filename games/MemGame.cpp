#include "MemGame.h"
#include <iostream>
using namespace std;

vector<bgf::Move<char>> MemBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            
    }}}

    return moves;
}


// Constructor
MemBoard::MemBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MemBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // rows and columns
    for (int i = 0; i < 3; ++i) {
        if (this->board[i][0] == s && this->board[i][1] == s && this->board[i][2] == s)
            return true;
        if (this->board[0][i] == s && this->board[1][i] == s && this->board[2][i] == s)
            return true;
    }

    // diagonals
    if (this->board[0][0] == s && this->board[1][1] == s && this->board[2][2] == s)
        return true;
    if (this->board[0][2] == s && this->board[1][1] == s && this->board[2][0] == s)
        return true;

    return false;
}


MemConsoleUI::MemConsoleUI() : bgf::ConsoleUI<char>(3) {
}
//overriden to dispaly places of hidden cells not their symbol
vector<vector<char>> MemBoard::get_display_matrix() const{
    {// dummy players to find if a draw or win has happened
    bgf::Player<char> tmp_p1("",'X',bgf::PlayerType::HUMAN);
    bgf::Player<char> tmp_p2("",'O',bgf::PlayerType::HUMAN);
    if(is_draw(tmp_p1) || is_win(tmp_p1) || is_draw(tmp_p2) || is_win(tmp_p2)) return board;
    }
    vector<vector<char>> ans(3,vector<char>(3,BLANK));
    for(int i =0;i<3;i++){
        for(int j =0;j<3;j++){
        if(board[i][j]!=BLANK) ans[i][j] = '?';
    }
    }
    return ans;
}
array<shared_ptr<bgf::Player<char>>, 2> MemConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1(X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1(X)");
    if (type1 == bgf::PlayerType::HUMAN) {
        
        players[0] = make_shared<bgf::Player<char>>(name1, 'X', type1);
    }
    else {
        if (type1 == bgf::PlayerType::AI) cout << "No smart ai player for this game defaulting to random instead" << endl;
        players[0] = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");
    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = make_shared<bgf::Player<char>>(name2, 'O', type2);
    } else {
        if (type2 == bgf::PlayerType::AI) cout << "No smart ai player for this game defaulting to random instead" << endl;
       
        players[1] = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }

    return players;
}

optional<bgf::Move<char>> MemConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << player.get_name() << ", enter row, col";
    cin >> r >> c;
    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}


bool MemBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col)) {
        return false;
    }

    if (board[row][col] != BLANK) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

bool MemBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}