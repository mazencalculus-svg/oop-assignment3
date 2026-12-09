#include "PyrGame.h"
#include <iostream>

using namespace std;



PyrBoard::PyrBoard() : bgf::Board<char>(3, 5, '#') {
    for (int i = 0; i < rows; ++i)
        for (int j = 2-i; j <= 2+i; ++j) //loop over pyramide shape only
           board[i][j]= BLANK;
}
// returns true if this player has 3 in a row
bool PyrBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    
        //bottom row
        for (int j = 2; j < 5; j++) {
        if(board[2][j] ==board[2][j-1] && board[2][j] ==board[2][j-2] && board[2][j]  ==sym) return true;
    }
    //middle row
    if(board[1][1] ==board[1][2] && board[1][3] ==board[1][1] && board[1][1]  ==sym) return true;
    //column
    if(board[0][2] ==board[1][2] && board[0][2] ==board[2][2] && board[0][2]  ==sym) return true;
   
    // diagonals
    if ( board[2][0] == sym&& board[1][1] == sym&& board[0][2] == sym) {
        return true;
    }
    if (board[0][2] == sym && board[1][3] == sym&& board[2][4] == sym) {
        return true;
    }

    return false;
}


bool PyrBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves==9 && !is_win(player));
}


bool PyrBoard::update_board(const bgf::Move<char>& move) {


    int x = move.get_x();
    int y = move.get_y();
    //valides it is in range in in pyramide shape only(y is between 2-x and x+2)
    if (!in_bounds(x, y) || y<2-x || y>x+2 || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
   
    ++n_moves;
    return true;
}

std::vector<bgf::Move<char>> PyrBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 2-i; j <= 2+i; ++j) //loop over pyramide shape only
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);

    return moves;
}

PyrConsoleUI::PyrConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> PyrConsoleUI::setup_players() {
    // player 1 is X
    string p1name = prompt_player_name("Player 1 (X)");
    bgf::PlayerType p1type = prompt_player_type("Player 1 (X)");
    shared_ptr<bgf::Player<char>> p1;
    if (p1type == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(p1name, 'X');
    } else if(p1type == bgf::PlayerType::HUMAN ) {
        p1 = make_shared<bgf::Player<char>>(p1name, 'X', p1type);
    }
    else{
        p1 = make_shared<PyrMinimaxPlayer>(p1name, 'X');
    }

    // player 2 is O
    string p2name = prompt_player_name("Player 2 (O)");
    bgf::PlayerType p2type = prompt_player_type("Player 2 (O)");
    shared_ptr<bgf::Player<char>> p2;
    if (p2type == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(p2name, 'O');
    } else if(p2type == bgf::PlayerType::HUMAN ) {
        p2 = make_shared<bgf::Player<char>>(p2name, 'O', p2type);
    }
    else{
        p2 = make_shared<PyrMinimaxPlayer>(p2name, 'O');
    }

    return {p1, p2};
}

optional<bgf::Move<char>> PyrConsoleUI::get_human_move(const bgf::Player<char>& player) {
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
bool PyrBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> PyrBoard::clone() const {
    return std::make_unique<PyrBoard>(*this);
}







//smartai

PyrMinimaxPlayer::PyrMinimaxPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int PyrMinimaxPlayer::minimax(bgf::Board<char>& simBoard, int depth, bool isMaximizing, int alpha, int beta) const {
    char aiSym = get_symbol();
    char oppSym = (aiSym == 'X') ? 'O' : 'X';

    bgf::Player<char> aiDummy("AI", aiSym, bgf::PlayerType::AI);
    bgf::Player<char> oppDummy("Opp", oppSym, bgf::PlayerType::HUMAN);

    // Base cases: prefer faster wins (+10 - depth) and slower losses (-10 + depth)
    if (simBoard.is_win(aiDummy))  return 10 - depth;
    if (simBoard.is_win(oppDummy)) return depth - 10;
    if (simBoard.is_draw(aiDummy)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (const auto& move : simBoard.get_valid_moves(aiSym)) {
            simBoard.update_board(move);
            int score = minimax(simBoard, depth + 1, false, alpha, beta);
            simBoard.undo_move(move);

            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) break; // Beta cutoff
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (const auto& move : simBoard.get_valid_moves(oppSym)) {
            simBoard.update_board(move);
            int score = minimax(simBoard, depth + 1, true, alpha, beta);
            simBoard.undo_move(move);

            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) break; // Alpha cutoff
        }
        return bestScore;
    }
}

std::optional<bgf::Move<char>> PyrMinimaxPlayer::choose_move() {
    auto validMoves = boardPtr->get_valid_moves(get_symbol());
    if (validMoves.empty()) return std::nullopt;

    // Clone the live board so AI simulation never touches real game state
    auto simBoard = boardPtr->clone();

    int bestScore = -1000;
    bgf::Move<char> bestMove = validMoves[0];

    for (const auto& move : validMoves) {
        simBoard->update_board(move);
        int score = minimax(*simBoard, 0, false, -1000, 1000);
        simBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}