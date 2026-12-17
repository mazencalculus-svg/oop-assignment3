#include "NumGame.h"
#include <iostream>
using namespace std;
 NumBoard::NumBoard() : bgf::Board<int>(3,3,NumBoard::BLANK),used(9,false){}

 bool NumBoard::update_board(const bgf::Move<int>& move){
        //valdition of ranges for x,y,and number before updating
        if(!in_bounds(move.get_x(),move.get_y()) || move.get_symbol() >9 || move.get_symbol()<1) return false;
        //validtion that players turn matches its symbol
        if ( n_moves % 2 == move.get_symbol() % 2 ) return false;
            //validtion that symbol can be placed
         if(board[move.get_x()][move.get_y()] != BLANK || used[move.get_symbol()-1]) return false;
        board[move.get_x()][move.get_y()] = move.get_symbol();
        used[move.get_symbol()-1] = true;
        ++n_moves;
        return true;
    }

vector<bgf::Move<int>> NumBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;
    
   

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for(int k =symbol;k<=9;k+=2){ //checks odd numbers only for first player even for second player
                if (board[i][j] == BLANK && !used[k-1]) {
                moves.push_back(bgf::Move<int>(i,j,k));
            }
            }
        }
    }
    return moves;
}


//checks for win

bool NumBoard::is_win(const bgf::Player<int>& player) const {
    //checks rows and cols
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true; }
        
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    } //diagonals
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }
    return false; }





bool NumBoard::is_draw(const bgf::Player<int>& player) const {
    if (is_win(player)) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                return false;
    } } }
    return true; }



NumConsoleUI::NumConsoleUI() : bgf::ConsoleUI<int>(3) {
}

array<shared_ptr<bgf::Player<int>>, 2> NumConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<int>>, 2> players;

    string name1 = prompt_player_name("Player 1 (odd only)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (odd only)");
    if (type1 == bgf::PlayerType::HUMAN) {
        
        players[0] = make_shared<bgf::Player<int>>(name1, 1, type1);
    }
    else {
        if (type1 == bgf::PlayerType::AI) cout << "No smart ai player for this game defaulting to random instead" << endl;
        players[0] = make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }

    string name2 = prompt_player_name("Player 2 (even only)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (even only)");
    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = make_shared<bgf::Player<int>>(name2, 2, type2);
    } else {
        if (type2 == bgf::PlayerType::AI) cout << "No smart ai player for this game defaulting to random instead" << endl;
       
        players[1] = make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }

    return players;
}

optional<bgf::Move<int>> NumConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int r, c, val;
    cout << player.get_name() << ", enter row, col, and number: ";
    cin >> r >> c >> val;
    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    return bgf::Move<int>(r, c, val);
}
