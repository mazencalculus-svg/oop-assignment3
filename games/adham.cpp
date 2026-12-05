
InfBoard::InfBoard() : bgf::Board<char>(3, 3, ' ') {}

std::vector<bgf::Move<char>> InfBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);

    return moves;
}


bool InfBoard::update_board(const bgf::Move<char>& move) {

    if (hist.size() > 6) {
        int oldest = hist.front();
        hist.pop();
        board[oldest / 10][oldest % 10] = BLANK;
    }

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    hist.push(10 * x + y);
    ++n_moves;
    return true;
}


    return bgf::Move<char>(x, y, player.get_symbol());
