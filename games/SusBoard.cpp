#include "SusBoard.h"
#include <iostream>

SusBoard::SusBoard() : bgf::Board<char>(3, 3, BLANK) {}

std::vector<bgf::Move<char>> SusBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);

    return moves;
}

// counts the S-U-S lines through the square just played
int SusBoard::lines_at(int x, int y) const {
    int n = 0;
    auto sus = [&](int a, int b, int c, int d, int e, int f) {
        return board[a][b] == 'S' && board[c][d] == 'U' && board[e][f] == 'S';
    };

    // row
    if (sus(x, 0, x, 1, x, 2)) ++n;

    // column             
    if (sus(0, y, 1, y, 2, y)) ++n;

    // diagonal
    if (x == y && sus(0, 0, 1, 1, 2, 2)) ++n;

    // other diagonal
    if (x + y == 2 && sus(0, 2, 1, 1, 2, 0)) ++n;

    return n;
}

bool SusBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (symbol != 'S' && symbol != 'U') return false;

    board[x][y] = symbol;
    ++n_moves;
    if (symbol == 'S') s_score += lines_at(x, y);
    else u_score += lines_at(x, y);
    return true;
}

int SusBoard::score(char symbol) const 
{
    return symbol == 'S' ? s_score : u_score;
}

// the board has to fill first
bool SusBoard::is_win(const bgf::Player<char>& player) const 
{
    char other = player.get_symbol() == 'S' ? 'U' : 'S';
    return n_moves == 9 && score(player.get_symbol()) > score(other);
}

bool SusBoard::is_lose(const bgf::Player<char>& player) const 
{
    char other = player.get_symbol() == 'S' ? 'U' : 'S';
    return n_moves == 9 && score(player.get_symbol()) < score(other);
}

bool SusBoard::is_draw(const bgf::Player<char>& player) const 
{
    char other = player.get_symbol() == 'S' ? 'U' : 'S';
    return n_moves == 9 && score(player.get_symbol()) == score(other);
}

SusConsoleUI::SusConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SusConsoleUI::setup_players() {
    // player 1 is S
    std::string n1 = prompt_player_name("Player 1 (S)");
    bgf::PlayerType t1 = prompt_player_type("Player 1 (S)");
    std::shared_ptr<bgf::Player<char>> p1 = t1 == bgf::PlayerType::HUMAN
        ? std::make_shared<bgf::Player<char>>(n1, 'S', t1)
        : std::make_shared<bgf::RandomPlayer<char>>(n1, 'S');

    // player 2 is U
    std::string n2 = prompt_player_name("Player 2 (U)");
    bgf::PlayerType t2 = prompt_player_type("Player 2 (U)");
    std::shared_ptr<bgf::Player<char>> p2 = t2 == bgf::PlayerType::HUMAN
        ? std::make_shared<bgf::Player<char>>(n2, 'U', t2)
        : std::make_shared<bgf::RandomPlayer<char>>(n2, 'U');

    // AI plays random
    if (t1 == bgf::PlayerType::AI || t2 == bgf::PlayerType::AI)
        std::cout << "no smart ai player for this game, using a random computer instead" << std::endl;

    return {p1, p2};
}

std::optional<bgf::Move<char>> SusConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    const SusBoard* b = static_cast<const SusBoard*>(player.get_board_ptr());

    std::cout << "S: " << b->score('S') << "  U: " << b->score('U') << "\n"
              << player.get_name() << " (" << player.get_symbol() << ") enter row and column: ";
    std::cin >> row >> col;

    // user typed something that isn't a number
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}
