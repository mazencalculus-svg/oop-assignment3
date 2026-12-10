#include "MemGame.h"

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
