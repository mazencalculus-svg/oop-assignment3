#include "MemGame.h"
#include <iostream>
using namespace std;
MemConsoleUI::MemConsoleUI() : bgf::ConsoleUI<char>(3) {
}
//overriden to dispaly places of hidden cells not their symbol
vector<vector<char>> MemBoard::get_display_matrix() const{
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
