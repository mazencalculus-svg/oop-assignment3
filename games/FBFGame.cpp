#include "FBFGame.h"
#include <iostream>
using namespace std;

vector<bgf::Move<char>> FBFBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            
    }}}

    return moves;
}


// Constructor
FBFBoard::FBFBoard() : bgf::Board<char>(4, 4, BLANK) {
    for(int i = 0;i<4;i++){
        if(i%2==0){
            board[0][i] = 'O';
            board[3][i] = 'X';
        }
        else{
            board[0][i] = 'X';
            board[3][i] = 'O';
        }
    }
}

bool FBFBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

        //looping over all 4 3*3 sqaures
        for(int k = 0;k<4;k++){ 
           //coordinate shift acording to which square is tested
            int a = k % 2,b=k/2;
            // rows and columns
        for (int i = 0; i < 3; ++i) {
            //rows
        if (this->board[i+a][0+b] == s && this->board[i+a][1+b] == s && this->board[i+a][2+b] == s)
            return true;
            //cols
        if (this->board[0+a][i+b] == s && this->board[1+a][i+b] == s && this->board[2+a][i+b] == s)
            return true;
    }

    // diagonals
    if (this->board[0+a][0+b] == s && this->board[1+a][1+b] == s && this->board[2+a][2+b] == s)
        return true;
    if (this->board[0+a][2+b] == s && this->board[1+a][1+b] == s && this->board[2+a][0+b] == s)
        return true;
    }
    return false;
}


FBFConsoleUI::FBFConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FBFConsoleUI::setup_players() {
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

optional<bgf::Move<char>> FBFConsoleUI::get_human_move(const bgf::Player<char>& player) {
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


bool FBFBoard::update_board(const bgf::Move<char>& move) {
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

bool FBFBoard::is_draw(const bgf::Player<char>& player) const {
    
    return false; // drawing is immpossiable
}