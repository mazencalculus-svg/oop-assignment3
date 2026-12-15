#include "FBFGame.h"
#include <iostream>
using namespace std;

vector<bgf::Move<char>> FBFBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                for(int k = 0;k<4;k++){
                    //first two chang  i dir others change j dir,odd k -> -ve sign +ve otherwise
                    int a = i + (k<2)*(1-2*(k % 2)), b = j + (k>=2)*(1-2*(k % 2));
                
                if(in_bounds( a,b) && board[a][b]==BLANK){
                    
                    moves.push_back(bgf::Move<char>(a, b, symbol,i,j));
                  
                   
                }
                }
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
        p1 = make_shared<FBFMinimaxPlayer>(p1name, 'X');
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
        p2 = make_shared<FBFMinimaxPlayer>(p2name, 'O');
    }

    return {p1, p2};
}

optional<bgf::Move<char>> FBFConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r1, c1,r2, c2;
    cout << player.get_name() << ", enter row, col of token to  be moved";
    cin >> r1 >> c1;
    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    cout << player.get_name() << ", enter row, col where it is going to move";
    cin >> r2 >> c2;
    // user typed something that isn't a number
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    return bgf::Move<char>(r2, c2, player.get_symbol(), r1,c1);
}


bool FBFBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    int frow = move.get_from_x().value();
    int fcol = move.get_from_y().value();
    if (!in_bounds(row, col) || !in_bounds(frow, fcol)) {
        return false;
    }
    //not blank,same symbol and diff in x + diff in y must be 1 or less(diag moves arent allowed)
    if (board[row][col] != BLANK || abs(frow-row) + abs(fcol-col) > 1 || board[frow][fcol] != move.get_symbol()) {
        return false;
    }

    board[row][col] = move.get_symbol();
    board[frow][fcol] = BLANK;
    n_moves++;
    return true;
}

bool FBFBoard::is_draw(const bgf::Player<char>& player) const {
    
    return false; // drawing is immpossiable
}
std::unique_ptr<bgf::Board<char>> FBFBoard::clone() const {
    return std::make_unique<FBFBoard>(*this);
}
bool FBFBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    if (!in_bounds(fx,fy) || !in_bounds(x, y) || board[x][y] == BLANK || board[fx][fy] != BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    board[fx][fy] = move.get_symbol();
    --n_moves;
    return true;
}




FBFMinimaxPlayer::FBFMinimaxPlayer(const std::string& name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      max_depth(depth),
      opponent("Opp", symbol == 'X' ? 'O' : 'X', bgf::PlayerType::HUMAN) {}

// Heuristic score of a non-finished position from THIS player's point of view.
// Looks at every possible line of 3 cells on the 4x4 board (24 lines).
//  - a line containing no opponent token is "alive" for me: worth mine^2 (1 token = 1, 2 tokens = 4)
//  - a line containing no token of mine is "alive" for the opponent: costs theirs^2
//  - mixed lines are dead and worth nothing
int FBFMinimaxPlayer::evaluate(const bgf::Board<char>& b) const {
    const char me = get_symbol();
    const char opp = opponent.get_symbol();
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} }; // right, down, diag, anti-diag

    int score = 0;
    for (int r = 0; r < b.get_rows(); ++r) {
        for (int c = 0; c < b.get_columns(); ++c) {
            for (const auto& d : dirs) {
                // the line is (r,c), (r+dr,c+dc), (r+2dr,c+2dc); skip it if it leaves the board
                if (!b.in_bounds(r + 2 * d[0], c + 2 * d[1])) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 3; ++k) {
                    char cell = b.get_cell(r + k * d[0], c + k * d[1]);
                    if (cell == me) ++mine;
                    else if (cell == opp) ++theirs;
                }
                if (theirs == 0) score += mine * mine;
                else if (mine == 0) score -= theirs * theirs;
            }
        }
    }
    return score;
}

// depth = number of plies already played in the simulation.
int FBFMinimaxPlayer::minimax(bgf::Board<char>& simBoard, int depth, bool isMaximizing, int alpha, int beta) const {
    // Terminal states: prefer faster wins and slower losses
    if (simBoard.is_win(*this))     return WIN_SCORE - depth;
    if (simBoard.is_win(opponent))  return depth - WIN_SCORE;

    // Search horizon reached: estimate instead of searching on
    if (depth >= max_depth) return evaluate(simBoard);

    char mover = isMaximizing ? get_symbol() : opponent.get_symbol();
    auto moves = simBoard.get_valid_moves(mover);
    if (moves.empty()) return evaluate(simBoard); // blocked player: just evaluate

    if (isMaximizing) {
        int bestScore = -INF;
        for (const auto& move : moves) {
            simBoard.update_board(move);
            int score = minimax(simBoard, depth + 1, false, alpha, beta);
            simBoard.undo_move(move);

            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) break; // beta cutoff
        }
        return bestScore;
    }
    else {
        int bestScore = INF;
        for (const auto& move : moves) {
            simBoard.update_board(move);
            int score = minimax(simBoard, depth + 1, true, alpha, beta);
            simBoard.undo_move(move);

            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) break; // alpha cutoff
        }
        return bestScore;
    }
}

std::optional<bgf::Move<char>> FBFMinimaxPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;

    auto validMoves = boardPtr->get_valid_moves(get_symbol());
    if (validMoves.empty()) return std::nullopt;

    // Search on a private copy so the real game state is never touched
    auto simBoard = boardPtr->clone();

    // Every root move gets a full (-INF, INF) window so its score is exact.
    // That lets us collect ALL equally good moves and pick one at random,
    // which stops the AI from shuffling the same token back and forth.
    int bestScore = -INF;
    std::vector<bgf::Move<char>> bestMoves;
    for (const auto& move : validMoves) {
        simBoard->update_board(move);
        int score = minimax(*simBoard, 1, false, -INF, INF);
        simBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMoves.clear();
        }
        if (score == bestScore) bestMoves.push_back(move);
    }

    std::uniform_int_distribution<int> dist(0, static_cast<int>(bestMoves.size()) - 1);
    return bestMoves[dist(rng)];
}
