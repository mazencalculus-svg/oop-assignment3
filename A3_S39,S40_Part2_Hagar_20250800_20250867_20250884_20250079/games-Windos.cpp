#define NOMINMAX
#include "BoardGame_Framework.h"
#include "SusBoard.h"
#include "FourInARowGame.h"
#include "FiveByFiveGame.h"
#include "WordGame.h"
#include "MisGame.h"
#include "DiaGame.h"
#include "FBFGame.h"
#include "PyrGame.h"
#include "NumGame.h"
#include "InfGame.h"
#include "MemGame.h"
#include <array>
#include <cctype>
#include <exception>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>
#include <windows.h>

enum class GameKind {
    Sus,
    FourInARow,
    FiveByFive,
    Word,
    Misere,
    Diamond,
    FourByFour,
    Pyramid,
    Numerical,
    Infinity,
    Memory
};

constexpr int ID_GAME_BOX = 101;
constexpr int ID_NAME1_BOX = 102;
constexpr int ID_TYPE1_BOX = 103;
constexpr int ID_NAME2_BOX = 104;
constexpr int ID_TYPE2_BOX = 105;
constexpr int ID_NEW_GAME = 106;
constexpr int ID_VALUE_BOX = 107;
constexpr int ID_CELL_BASE = 1000;
constexpr int ID_AI_TIMER = 1;

constexpr int CELL_SIZE = 60;
constexpr int BOARD_TOP = 200;
constexpr int WINDOW_WIDTH = 520;
constexpr int WINDOW_HEIGHT = 650;

class Session {
public:
    virtual ~Session() = default;
    virtual int rows() const = 0;
    virtual int columns() const = 0;
    virtual bool is_hole(int row, int column) const = 0;
    virtual std::vector<std::string> cell_texts() const = 0;
    virtual bool needs_value() const = 0;
    virtual bool is_human_turn() const = 0;
    virtual bool is_over() const = 0;
    virtual void human_click(int row, int column, char typed) = 0;
    virtual void ai_turn() = 0;
    virtual std::string status() const = 0;
    virtual void set_message(const std::string& text) = 0;
};

template <typename T>
class GameSession : public Session {
private:
    GameKind kind;
    std::shared_ptr<bgf::Board<T>> board;
    std::unique_ptr<bgf::GameEngine<T>> engine;
    std::vector<std::vector<bool>> holes;
    std::string message;
    bool has_pick = false;
    int pick_row = 0;
    int pick_column = 0;

    static bool is_blank(T value) {
        return std::is_same<T, int>::value ? (value == 0) : (value == ' ');
    }

    static T value_from_typed(char typed) {
        return std::is_same<T, int>::value
            ? static_cast<T>(typed - '0')
            : static_cast<T>(std::toupper(static_cast<unsigned char>(typed)));
    }

    void finish_move(const bgf::Move<T>& move) {
        if (engine->submit_move(move)) {
            message.clear();
        }
        else {
            message = "Invalid move. Try again.";
        }
    }

public:
    GameSession(GameKind game_kind,
        std::shared_ptr<bgf::Board<T>> game_board,
        std::array<std::shared_ptr<bgf::Player<T>>, 2> players)
        : kind(game_kind),
          board(game_board),
          engine(std::make_unique<bgf::GameEngine<T>>(game_board, players)) {
        auto start = board->get_display_matrix();
        holes.assign(board->get_rows(), std::vector<bool>(board->get_columns(), false));
        for (int r = 0; r < board->get_rows(); ++r) {
            for (int c = 0; c < board->get_columns(); ++c) {
                holes[r][c] = (start[r][c] == '#');
            }
        }
    }

    int rows() const override { return board->get_rows(); }
    int columns() const override { return board->get_columns(); }
    bool is_hole(int row, int column) const override { return holes[row][column]; }

    std::vector<std::string> cell_texts() const override {
        std::vector<std::string> texts;
        auto matrix = board->get_display_matrix();
        for (int r = 0; r < board->get_rows(); ++r) {
            for (int c = 0; c < board->get_columns(); ++c) {
                if (is_blank(matrix[r][c])) {
                    texts.push_back("");
                }
                else {
                    std::ostringstream out;
                    out << matrix[r][c];
                    texts.push_back(out.str());
                }
            }
        }
        return texts;
    }

    bool needs_value() const override {
        return kind == GameKind::Word || kind == GameKind::Numerical;
    }

    bool is_human_turn() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    bool is_over() const override {
        return engine->get_status() != bgf::GameStatus::IN_PROGRESS;
    }

    void human_click(int row, int column, char typed) override {
        if (is_over()) return;

        T symbol = engine->get_current_player().get_symbol();

        if (kind == GameKind::Word) {
            if (!std::isalpha(static_cast<unsigned char>(typed))) {
                message = "Type a letter (A-Z) in the box first.";
                return;
            }
            symbol = value_from_typed(typed);
        }

        if (kind == GameKind::Numerical) {
            if (typed < '1' || typed > '9') {
                message = "Type a number (1-9) in the box first.";
                return;
            }
            symbol = value_from_typed(typed);
        }

        if (kind == GameKind::FourInARow) {
            row = 0;
        }

        if (kind == GameKind::FourByFour) {
            if (board->get_cell(row, column) == symbol) {
                has_pick = true;
                pick_row = row;
                pick_column = column;
                message = "Now click the empty cell next to it.";
                return;
            }
            if (!has_pick) {
                message = "Click one of your own tokens first.";
                return;
            }
            has_pick = false;
            finish_move(bgf::Move<T>(row, column, symbol, pick_row, pick_column));
            return;
        }

        finish_move(bgf::Move<T>(row, column, symbol));
    }

    void ai_turn() override {
        if (engine->step_ai()) {
            message.clear();
        }
    }

    std::string status() const override {
        if (!message.empty()) return message;
        if (is_over()) return engine->get_status_message();
        return "Turn: " + engine->get_current_player().get_name();
    }

    void set_message(const std::string& text) override {
        message = text;
    }
};

std::shared_ptr<bgf::Player<char>> make_char_player(GameKind kind, const std::string& name,
    char symbol, bgf::PlayerType type) {
    if (type == bgf::PlayerType::HUMAN) {
        return std::make_shared<bgf::Player<char>>(name, symbol, type);
    }
    if (type == bgf::PlayerType::AI) {
        if (kind == GameKind::FiveByFive) return std::make_shared<FiveByFiveSmartAI>(name, symbol);
        if (kind == GameKind::Word) return std::make_shared<WordSmartAI>(name, symbol);
        if (kind == GameKind::FourByFour) return std::make_shared<FBFMinimaxPlayer>(name, symbol);
        if (kind == GameKind::Pyramid) return std::make_shared<PyrMinimaxPlayer>(name, symbol);
    }
    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
}

std::shared_ptr<bgf::Player<int>> make_number_player(const std::string& name, int symbol,
    bgf::PlayerType type) {
    if (type == bgf::PlayerType::HUMAN) {
        return std::make_shared<bgf::Player<int>>(name, symbol, type);
    }
    return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
}

bool has_smart_ai(GameKind kind) {
    return kind == GameKind::FiveByFive || kind == GameKind::Word ||
        kind == GameKind::FourByFour || kind == GameKind::Pyramid;
}

template <typename BoardType>
std::unique_ptr<Session> make_char_session(GameKind kind, char symbol1, char symbol2,
    const std::string& name1, bgf::PlayerType type1,
    const std::string& name2, bgf::PlayerType type2) {
    auto board = std::make_shared<BoardType>();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {
        make_char_player(kind, name1, symbol1, type1),
        make_char_player(kind, name2, symbol2, type2)
    };
    return std::make_unique<GameSession<char>>(kind, board, players);
}

std::unique_ptr<Session> make_number_session(const std::string& name1, bgf::PlayerType type1,
    const std::string& name2, bgf::PlayerType type2) {
    auto board = std::make_shared<NumBoard>();
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players = {
        make_number_player(name1, 1, type1),
        make_number_player(name2, 2, type2)
    };
    return std::make_unique<GameSession<int>>(GameKind::Numerical, board, players);
}

std::unique_ptr<Session> create_session(GameKind kind,
    const std::string& name1, bgf::PlayerType type1,
    const std::string& name2, bgf::PlayerType type2) {
    switch (kind) {
    case GameKind::Sus:
        return make_char_session<SusBoard>(kind, 'S', 'U', name1, type1, name2, type2);
    case GameKind::FourInARow:
        return make_char_session<FourInARowBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::FiveByFive:
        return make_char_session<FiveByFiveBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::Word:
        return make_char_session<WordBoard>(kind, 'A', 'B', name1, type1, name2, type2);
    case GameKind::Misere:
        return make_char_session<MisBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::Diamond:
        return make_char_session<DiaBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::FourByFour:
        return make_char_session<FBFBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::Pyramid:
        return make_char_session<PyrBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::Numerical:
        return make_number_session(name1, type1, name2, type2);
    case GameKind::Infinity:
        return make_char_session<InfBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    case GameKind::Memory:
        return make_char_session<MemBoard>(kind, 'X', 'O', name1, type1, name2, type2);
    }
    return nullptr;
}

HINSTANCE app_instance = nullptr;
HWND main_window = nullptr;
HWND game_box = nullptr;
HWND name1_box = nullptr;
HWND type1_box = nullptr;
HWND name2_box = nullptr;
HWND type2_box = nullptr;
HWND value_box = nullptr;
HWND status_label = nullptr;
HFONT ui_font = nullptr;
HFONT cell_font = nullptr;

std::unique_ptr<Session> session;
std::vector<HWND> cell_buttons;

HWND make_control(const char* type, const char* text, DWORD style,
    int x, int y, int width, int height, int id) {
    HWND control = CreateWindowA(type, text, WS_CHILD | WS_VISIBLE | style,
        x, y, width, height, main_window,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), app_instance, nullptr);
    SendMessageA(control, WM_SETFONT, reinterpret_cast<WPARAM>(ui_font), TRUE);
    return control;
}

void add_items(HWND box, const std::vector<const char*>& items) {
    for (const char* item : items) {
        SendMessageA(box, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(item));
    }
    SendMessageA(box, CB_SETCURSEL, 0, 0);
}

std::string read_text(HWND control) {
    char buffer[256];
    GetWindowTextA(control, buffer, 256);
    return buffer;
}

bgf::PlayerType type_from_index(int index) {
    if (index == 1) return bgf::PlayerType::RANDOM;
    if (index == 2) return bgf::PlayerType::AI;
    return bgf::PlayerType::HUMAN;
}

void create_controls() {
    make_control("STATIC", "Game:", 0, 10, 14, 80, 22, 0);
    game_box = make_control("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL, 100, 10, 250, 300, ID_GAME_BOX);
    add_items(game_box, { "SUS", "Four-in-a-row", "5x5 Tic-Tac-Toe", "Word Tic-Tac-Toe",
        "Misere Tic-Tac-Toe", "Diamond Tic-Tac-Toe", "4x4 Tic-Tac-Toe", "Pyramid Tic-Tac-Toe",
        "Numerical Tic-Tac-Toe", "Infinity Tic-Tac-Toe", "Memory Tic-Tac-Toe" });

    make_control("STATIC", "Player 1:", 0, 10, 52, 80, 22, 0);
    name1_box = make_control("EDIT", "Player 1", WS_BORDER | ES_AUTOHSCROLL, 100, 48, 150, 24, ID_NAME1_BOX);
    type1_box = make_control("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL, 260, 48, 160, 200, ID_TYPE1_BOX);
    add_items(type1_box, { "Human", "Random Computer", "Smart AI" });

    make_control("STATIC", "Player 2:", 0, 10, 92, 80, 22, 0);
    name2_box = make_control("EDIT", "Player 2", WS_BORDER | ES_AUTOHSCROLL, 100, 88, 150, 24, ID_NAME2_BOX);
    type2_box = make_control("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL, 260, 88, 160, 200, ID_TYPE2_BOX);
    add_items(type2_box, { "Human", "Random Computer", "Smart AI" });

    make_control("BUTTON", "New Game", BS_PUSHBUTTON, 10, 128, 120, 30, ID_NEW_GAME);
    make_control("STATIC", "Letter / Number:", 0, 160, 134, 110, 22, 0);
    value_box = make_control("EDIT", "", WS_BORDER | ES_CENTER, 280, 130, 40, 26, ID_VALUE_BOX);
    SendMessageA(value_box, EM_LIMITTEXT, 1, 0);
    EnableWindow(value_box, FALSE);

    status_label = make_control("STATIC", "Choose a game and press New Game.", SS_LEFT, 10, 168, 490, 24, 0);
}

void clear_board() {
    for (HWND button : cell_buttons) {
        if (button) DestroyWindow(button);
    }
    cell_buttons.clear();
    InvalidateRect(main_window, nullptr, TRUE);
}

void build_board() {
    clear_board();
    int rows = session->rows();
    int columns = session->columns();
    int left = (WINDOW_WIDTH - columns * CELL_SIZE) / 2;
    cell_buttons.assign(rows * columns, nullptr);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (session->is_hole(r, c)) continue;
            HWND button = CreateWindowA("BUTTON", "", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                left + c * CELL_SIZE, BOARD_TOP + r * CELL_SIZE, CELL_SIZE, CELL_SIZE,
                main_window,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_CELL_BASE + r * columns + c)),
                app_instance, nullptr);
            SendMessageA(button, WM_SETFONT, reinterpret_cast<WPARAM>(cell_font), TRUE);
            cell_buttons[r * columns + c] = button;
        }
    }
}

void refresh_board() {
    std::vector<std::string> texts = session->cell_texts();
    for (size_t i = 0; i < cell_buttons.size(); ++i) {
        if (cell_buttons[i]) {
            SetWindowTextA(cell_buttons[i], texts[i].c_str());
        }
    }
}

void refresh_status() {
    SetWindowTextA(status_label, session->status().c_str());
}

void after_move() {
    refresh_board();
    refresh_status();
    if (session->is_over()) {
        KillTimer(main_window, ID_AI_TIMER);
        MessageBoxA(main_window, session->status().c_str(), "Game Over", MB_OK | MB_ICONINFORMATION);
    }
}

void start_new_game() {
    KillTimer(main_window, ID_AI_TIMER);

    GameKind kind = static_cast<GameKind>(static_cast<int>(SendMessageA(game_box, CB_GETCURSEL, 0, 0)));

    std::string name1 = read_text(name1_box);
    std::string name2 = read_text(name2_box);
    if (name1.empty()) name1 = "Player 1";
    if (name2.empty()) name2 = "Player 2";

    bgf::PlayerType type1 = type_from_index(static_cast<int>(SendMessageA(type1_box, CB_GETCURSEL, 0, 0)));
    bgf::PlayerType type2 = type_from_index(static_cast<int>(SendMessageA(type2_box, CB_GETCURSEL, 0, 0)));

    try {
        session = create_session(kind, name1, type1, name2, type2);
    }
    catch (const std::exception& error) {
        MessageBoxA(main_window, error.what(), "Cannot start the game", MB_OK | MB_ICONERROR);
        return;
    }

    build_board();
    EnableWindow(value_box, session->needs_value() ? TRUE : FALSE);
    SetWindowTextA(value_box, "");

    bool wants_smart_ai = (type1 == bgf::PlayerType::AI || type2 == bgf::PlayerType::AI);
    if (wants_smart_ai && !has_smart_ai(kind)) {
        session->set_message("No smart AI for this game, the computer plays randomly.");
    }

    refresh_board();
    refresh_status();
    SetTimer(main_window, ID_AI_TIMER, 500, nullptr);
}

void on_cell_click(int id) {
    if (!session || session->is_over() || !session->is_human_turn()) return;

    int index = id - ID_CELL_BASE;
    int row = index / session->columns();
    int column = index % session->columns();

    std::string typed = read_text(value_box);
    char value = typed.empty() ? '\0' : typed[0];

    session->human_click(row, column, value);
    after_move();
}

void on_timer() {
    if (!session || session->is_over()) {
        KillTimer(main_window, ID_AI_TIMER);
        return;
    }
    if (session->is_human_turn()) return;

    session->ai_turn();
    after_move();
}

LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE:
        main_window = window;
        create_controls();
        return 0;

    case WM_COMMAND: {
        int id = LOWORD(wparam);
        if (id == ID_NEW_GAME) {
            start_new_game();
        }
        else if (id >= ID_CELL_BASE) {
            on_cell_click(id);
        }
        return 0;
    }

    case WM_TIMER:
        if (wparam == ID_AI_TIMER) on_timer();
        return 0;

    case WM_DESTROY:
        KillTimer(window, ID_AI_TIMER);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show_command) {
    app_instance = instance;
    ui_font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    cell_font = CreateFontA(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");

    WNDCLASSA window_class = {};
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.lpszClassName = "BoardGamesWindow";
    window_class.hCursor = LoadCursor(nullptr, IDC_ARROW);
    window_class.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    RegisterClassA(&window_class);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT area = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    AdjustWindowRect(&area, style, FALSE);

    HWND window = CreateWindowA("BoardGamesWindow", "FCAI Board Games", style,
        CW_USEDEFAULT, CW_USEDEFAULT, area.right - area.left, area.bottom - area.top,
        nullptr, nullptr, instance, nullptr);

    ShowWindow(window, show_command);
    UpdateWindow(window);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return static_cast<int>(msg.wParam);
}