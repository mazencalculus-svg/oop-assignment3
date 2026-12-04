class InfBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    queue<int> hist; //10r+c where r and c is row and col
public:
    NumBoard();

    bool update_board(const bgf::Move<char>& move) override;
    
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;


    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
