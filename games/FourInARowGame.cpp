#include "FourInARowGame.h"
#include <iostream>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int j = 0; j < columns; ++j)
        for (int i = rows - 1; i >= 0; --i)
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
                break;
            }

    return moves;
}

// only the column matters, the mark falls to the lowest empty row,
// so it always rests on the floor or right above an existing mark
bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= columns) return false;

    for (int i = rows - 1; i >= 0; --i)
        if (board[i][col] == BLANK) {
            if (i != rows - 1 && board[i + 1][col] == BLANK) return false;
            board[i][col] = symbol;
            ++n_moves;
            return true;
        }

    return false;
}

// 4 of the same symbol in a row, column or diagonal
bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            for (const auto& d : dirs) {
                int k = 0;
                while (k < 4 && in_bounds(i + d[0] * k, j + d[1] * k) && board[i + d[0] * k][j + d[1] * k] == symbol)
                    ++k;
                if (k == 4) return true;
            }

    return false;
}

// full board and nobody made 4, the engine checks is_win first
bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    // player 1 is X
    std::string n1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType t1 = prompt_player_type("Player 1 (X)");
    if (t1 == bgf::PlayerType::AI)
        std::cout << "No smart AI for Four in a Row, this player will play randomly.\n";
    std::shared_ptr<bgf::Player<char>> p1 = t1 == bgf::PlayerType::HUMAN
        ? std::make_shared<bgf::Player<char>>(n1, 'X', t1)
        : std::make_shared<bgf::RandomPlayer<char>>(n1, 'X');

    // player 2 is O
    std::string n2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType t2 = prompt_player_type("Player 2 (O)");
    if (t2 == bgf::PlayerType::AI)
        std::cout << "No smart AI for Four in a Row, this player will play randomly.\n";
    std::shared_ptr<bgf::Player<char>> p2 = t2 == bgf::PlayerType::HUMAN
        ? std::make_shared<bgf::Player<char>>(n2, 'O', t2)
        : std::make_shared<bgf::RandomPlayer<char>>(n2, 'O');

    return {p1, p2};
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter column (0-6): ";
    std::cin >> col;

    // user typed something that isn't a number
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }
    // x is ignored, the board drops the mark
    return bgf::Move<char>(0, col, player.get_symbol());
}
    // x is ignored, the board drops the mark
    return bgf::Move<char>(0, col, player.get_symbol());
}
