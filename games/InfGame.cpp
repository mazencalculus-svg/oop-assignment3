#include "InfGame.h"
#include <iostream>

using namespace std;

InfBoard::InfBoard() : bgf::Board<char>(3, 3, ' ') {}
bool InfBoard::simple_is_win(char symbol) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) {
            return true;
        }
    }

    // diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }

    return false;
}
std::vector<bgf::Move<char>> InfBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);

    return moves;
}


bool InfBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    
    ++n_moves;
    if (simple_is_win(move.get_symbol())) return true;
    if (hist.size() == 6) {
        int oldest = hist.front();
        hist.pop();
        board[oldest / 10][oldest % 10] = BLANK;
    }
    hist.push(10 * x + y);
return true;
}



// returns true if this player has 3 in a row
bool InfBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    return simple_is_win(symbol);
   
}

// no draws in this game, marks keep disappearing
bool InfBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

InfConsoleUI::InfConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> InfConsoleUI::setup_players() {
    // player 1 is X
    string p1name = prompt_player_name("Player 1 (X)");
    bgf::PlayerType p1type = prompt_player_type("Player 1 (X)");
    shared_ptr<bgf::Player<char>> p1;
    if (p1type == bgf::PlayerType::HUMAN) {
        p1 = make_shared<bgf::Player<char>>(p1name, 'X', p1type);
      
    } else {
        if (p1type == bgf::PlayerType::AI) cout << "No smart ai for this game defaulting to random player instead" << endl;
        p1 = make_shared<bgf::RandomPlayer<char>>(p1name, 'X');
    }

    // player 2 is O
    string p2name = prompt_player_name("Player 2 (O)");
    bgf::PlayerType p2type = prompt_player_type("Player 2 (O)");
    shared_ptr<bgf::Player<char>> p2;
    
    if (p2type == bgf::PlayerType::HUMAN) {
        p2 = make_shared<bgf::Player<char>>(p2name, 'O', p2type);

    }
    else {
        if (p2type == bgf::PlayerType::AI) cout << "No smart ai for this game defaulting to random player instead" << endl;
        p2 = make_shared<bgf::RandomPlayer<char>>(p2name, 'O');
    }

    return {p1, p2};
}

optional<bgf::Move<char>> InfConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column: ";
    cin >> row >> col;

    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
