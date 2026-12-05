#include "NumGame.h"
#include <iostream>


bool NumBoard::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true; }
        
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }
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
