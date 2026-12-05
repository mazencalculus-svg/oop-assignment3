#include "NumGame.h"

 NumBoard::NumBoard() : bgf::Board<int>(3,3,NumBoard::BLANK),used(9,false){}

 bool NumBoard::update_board(const bgf::Move<int>& move){

        if( n_moves % 2 == move.get_symbol() % 2 || !in_bounds(move.get_x(),move.get_y()) || board[move.get_x()][move.get_y()] != BLANK || move.get_symbol() >9 || move.get_symbol()<1 || used[move.get_symbol()-1]) return false;
        board[move.get_x()][move.get_y()] = move.get_symbol();
        used[move.get_symbol()-1] = true;
        ++n_moves;
        return true;
    }

std::vector<bgf::Move<int>> NumBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    
   

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for(int k =symbol;k<=9;k+=2){
                if (board[i][j] == BLANK && !used[k-1]) {
                moves.push_back(bgf::Move<int>(i,j,k));
            }
            }
        }
    }
    return moves;
}