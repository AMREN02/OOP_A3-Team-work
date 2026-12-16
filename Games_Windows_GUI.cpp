#define NOMINMAX
#include <windows.h>
#include <array>
#include <cctype>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "five_Game.h"
#include "WordXO_Game.h"
#include "InverseXO.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Numerical.h"
#include "Memory_Game.h"
#include "Infinity_XO.h"

namespace {

enum class GameKind {
    CLASSIC_XO = 0,
    SUS_GAME,
    FOUR_IN_A_ROW,
    FIVE_BY_FIVE,
    WORD_XO,
    MISERE_XO,
    DIAMOND_XO,
    FOUR_BY_FOUR,
    PYRAMID_XO,
    NUMERICAL_XO,
    MEMORY_XO,
    INFINITY_XO
};

enum class ModeKind {
    HUMAN_VS_AI = 0,
    HUMAN_VS_HUMAN
};

constexpr int NUM_GAMES = 12;
constexpr int ID_GAME_COMBO = 10;
constexpr int ID_MODE_AI = 11;
constexpr int ID_MODE_HUMAN = 12;
constexpr int ID_NEW_GAME = 13;
constexpr int ID_RESET_BOARD = 14;
constexpr int ID_LETTER_EDIT = 15;
constexpr int ID_NUM_EDIT = 16;
constexpr int ID_CELL_BASE = 1000;

struct AppState {
    GameKind game = GameKind::CLASSIC_XO;
    ModeKind mode = ModeKind::HUMAN_VS_AI;

    std::shared_ptr<bgf::Board<char>> charBoard;
    std::unique_ptr<bgf::GameEngine<char>> charEngine;

    std::shared_ptr<bgf::Board<int>> intBoard;
    std::unique_ptr<bgf::GameEngine<int>> intEngine;

    bool hasSelectedOrigin = false;
    int originRow = -1;
    int originCol = -1;

    bool gameOverPopupShown = false;
    std::vector<HWND> cellButtons;
};

AppState g_state;
HWND g_mainWnd = nullptr;
HWND g_gameCombo = nullptr;
HWND g_modeAiBtn = nullptr;
HWND g_modeHumanBtn = nullptr;
HWND g_newGameBtn = nullptr;
HWND g_resetBtn = nullptr;
HWND g_statusLabel = nullptr;
HWND g_hintLabel = nullptr;
HWND g_inputLabel = nullptr;
HWND g_letterEdit = nullptr;
HWND g_numEdit = nullptr;
HFONT g_titleFont = nullptr;
HFONT g_uiFont = nullptr;
HFONT g_cellFont = nullptr;

const char* game_title(GameKind g) {
    switch (g) {
        case GameKind::CLASSIC_XO: return "1. Classic XO (3x3)";
        case GameKind::SUS_GAME: return "2. SUS Game (3x3)";
        case GameKind::FOUR_IN_A_ROW: return "3. Four-in-a-Row (6x7)";
        case GameKind::FIVE_BY_FIVE: return "4. 5x5 Tic-Tac-Toe";
        case GameKind::WORD_XO: return "5. Word Tic-Tac-Toe (3x3)";
        case GameKind::MISERE_XO: return "6. Misere Tic-Tac-Toe (3x3)";
        case GameKind::DIAMOND_XO: return "7. Diamond Tic-Tac-Toe (7x7)";
        case GameKind::FOUR_BY_FOUR: return "8. 4x4 Moving Tic-Tac-Toe";
        case GameKind::PYRAMID_XO: return "9. Pyramid Tic-Tac-Toe (3x5)";
        case GameKind::NUMERICAL_XO: return "10. Numerical Tic-Tac-Toe (3x3)";
        case GameKind::MEMORY_XO: return "11. Memory Tic-Tac-Toe (3x3)";
        case GameKind::INFINITY_XO: return "12. Infinity Tic-Tac-Toe (3x3)";
    }
    return "Board Game";
}

const char* game_hint(GameKind g) {
    switch (g) {
        case GameKind::CLASSIC_XO:
            return "Click an empty cell to place X or O. Get 3 in a row to win.";
        case GameKind::SUS_GAME:
            return "P1 plays 'S', P2 plays 'U'. Form 'S-U-S' sequences; most at full board wins.";
        case GameKind::FOUR_IN_A_ROW:
            return "Click any column to drop a piece to the lowest empty row. Connect 4 to win.";
        case GameKind::FIVE_BY_FIVE:
            return "Fill 24 moves on 5x5 grid. Player with most 3-in-a-row sequences wins.";
        case GameKind::WORD_XO:
            return "Type a letter in the box (or leave blank for random letter) and click a cell to form a 3-letter word from dic.txt.";
        case GameKind::MISERE_XO:
            return "Avoid making 3 in a row! Forming 3 in a row makes you lose.";
        case GameKind::DIAMOND_XO:
            return "Complete both a line of 3 and a line of 4 in different directions to win.";
        case GameKind::FOUR_BY_FOUR:
            return "Click one of your tokens to select it, then click an adjacent empty cell (up/down/left/right) to move.";
        case GameKind::PYRAMID_XO:
            return "Click valid pyramid cells (# are blocked walls). Align 3 in a row/column/diagonal.";
        case GameKind::NUMERICAL_XO:
            return "Enter a number (1..9) in the box: P1 uses odd (1,3,5,7,9), P2 uses even (2,4,6,8). Sum = 15 wins.";
        case GameKind::MEMORY_XO:
            return "Placed marks hide as '#' after placement. Remember positions and align 3 to win!";
        case GameKind::INFINITY_XO:
            return "Board keeps at most 6 marks; the oldest move disappears every 7th move. Align 3 to win.";
    }
    return "";
}

int board_rows(GameKind g) {
    switch (g) {
        case GameKind::FOUR_IN_A_ROW: return 6;
        case GameKind::FIVE_BY_FIVE: return 5;
        case GameKind::DIAMOND_XO: return 7;
        case GameKind::FOUR_BY_FOUR: return 4;
        case GameKind::PYRAMID_XO: return 3;
        default: return 3;
    }
}

int board_cols(GameKind g) {
    switch (g) {
        case GameKind::FOUR_IN_A_ROW: return 7;
        case GameKind::FIVE_BY_FIVE: return 5;
        case GameKind::DIAMOND_XO: return 7;
        case GameKind::FOUR_BY_FOUR: return 4;
        case GameKind::PYRAMID_XO: return 5;
        default: return 3;
    }
}

bool is_numerical_game(GameKind g) {
    return g == GameKind::NUMERICAL_XO;
}

std::shared_ptr<bgf::Player<char>> make_char_ai(GameKind g, char sym, char opp) {
    switch (g) {
        case GameKind::CLASSIC_XO:
            return std::make_shared<XOMinimaxPlayer>("Smart AI", sym);
        case GameKind::SUS_GAME:
            return std::make_shared<sus_game::SUS_SmartAI_Player>("Smart AI", sym, opp, 5);
        case GameKind::FOUR_IN_A_ROW:
            return std::make_shared<four_in_a_row::FourInARow_SmartAI_Player>("Smart AI", sym, opp, 4);
        case GameKind::MISERE_XO:
            return std::make_shared<inverseXOMinimaxPlayer>("Smart AI", sym);
        case GameKind::DIAMOND_XO:
            return std::make_shared<DiamondMinimaxPlayer>("Smart AI", sym);
        case GameKind::MEMORY_XO:
            return std::make_shared<bgf::RandomPlayer<char>>("Computer", sym);
        case GameKind::INFINITY_XO: {
            auto ai = std::make_shared<infinityXOMinimaxPlayer>("Smart AI", sym);
            ai->set_level(5);
            return ai;
        }
        default:
            return std::make_shared<bgf::RandomPlayer<char>>("Random Bot", sym);
    }
}

void destroy_cell_buttons() {
    for (HWND btn : g_state.cellButtons) {
        if (btn && IsWindow(btn)) {
            DestroyWindow(btn);
        }
    }
    g_state.cellButtons.clear();
}

void build_cell_buttons(HWND parent) {
    destroy_cell_buttons();

    int rCount = board_rows(g_state.game);
    int cCount = board_cols(g_state.game);

    const int areaLeft = 24;
    const int areaTop = 152;
    const int areaWidth = 652;
    const int areaHeight = 365;
    const int gap = 6;

    int cellW = (areaWidth - gap * (cCount - 1)) / cCount;
    int cellH = (areaHeight - gap * (rCount - 1)) / rCount;
    int cellSize = (cellW < cellH) ? cellW : cellH;
    if (cellSize < 34) cellSize = 34;

    int totalW = cellSize * cCount + gap * (cCount - 1);
    int totalH = cellSize * rCount + gap * (rCount - 1);
    int startX = areaLeft + (areaWidth - totalW) / 2;
    int startY = areaTop + (areaHeight - totalH) / 2;

    int fontHeight = cellSize / 2;
    if (fontHeight < 14) fontHeight = 14;
    if (fontHeight > 44) fontHeight = 44;

    if (g_cellFont) {
        DeleteObject(g_cellFont);
        g_cellFont = nullptr;
    }
    g_cellFont = CreateFontA(fontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

    g_state.cellButtons.reserve(static_cast<size_t>(rCount * cCount));

    for (int r = 0; r < rCount; ++r) {
        for (int c = 0; c < cCount; ++c) {
            int id = ID_CELL_BASE + (r * cCount + c);
            int x = startX + c * (cellSize + gap);
            int y = startY + r * (cellSize + gap);

            HWND btn = CreateWindowA("BUTTON", "", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                x, y, cellSize, cellSize, parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
            SendMessageA(btn, WM_SETFONT, (WPARAM)g_cellFont, TRUE);
            g_state.cellButtons.push_back(btn);
        }
    }
}

void update_input_controls_visibility() {
    BOOL showLetter = (g_state.game == GameKind::WORD_XO) ? SW_SHOW : SW_HIDE;
    BOOL showNum = (g_state.game == GameKind::NUMERICAL_XO) ? SW_SHOW : SW_HIDE;

    ShowWindow(g_letterEdit, showLetter);
    ShowWindow(g_numEdit, showNum);

    if (showLetter == SW_SHOW) {
        SetWindowTextA(g_inputLabel, "Letter (A-Z):");
        ShowWindow(g_inputLabel, SW_SHOW);
    } else if (showNum == SW_SHOW) {
        SetWindowTextA(g_inputLabel, "Number (1-9):");
        ShowWindow(g_inputLabel, SW_SHOW);
    } else {
        ShowWindow(g_inputLabel, SW_HIDE);
    }
}

void init_new_game() {
    g_state.charBoard.reset();
    g_state.charEngine.reset();
    g_state.intBoard.reset();
    g_state.intEngine.reset();
    g_state.hasSelectedOrigin = false;
    g_state.originRow = -1;
    g_state.originCol = -1;
    g_state.gameOverPopupShown = false;

    bool vsAI = (g_state.mode == ModeKind::HUMAN_VS_AI);

    if (is_numerical_game(g_state.game)) {
        auto board = std::make_shared<NumericalBoard>();
        auto p1 = std::make_shared<bgf::Player<int>>("Player 1 (Odd)", 1, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<int>> p2;
        if (vsAI) {
            p2 = std::make_shared<bgf::RandomPlayer<int>>("Computer (Even)", 2);
        } else {
            p2 = std::make_shared<bgf::Player<int>>("Player 2 (Even)", 2, bgf::PlayerType::HUMAN);
        }
        g_state.intBoard = board;
        g_state.intEngine = std::make_unique<bgf::GameEngine<int>>(board, std::array{p1, p2}, nullptr);
        return;
    }

    char s1 = 'X';
    char s2 = 'O';
    std::string n1 = "Player X";
    std::string n2 = vsAI ? "Smart AI" : "Player O";

    if (g_state.game == GameKind::SUS_GAME) {
        s1 = 'S';
        s2 = 'U';
        n1 = "Player 1 (S)";
        n2 = vsAI ? "Smart AI (U)" : "Player 2 (U)";
    } else if (g_state.game == GameKind::WORD_XO) {
        s1 = 'A';
        s2 = 'B';
        n1 = "Player 1";
        n2 = vsAI ? "Random Bot" : "Player 2";
    }

    std::shared_ptr<bgf::Board<char>> board;
    switch (g_state.game) {
        case GameKind::CLASSIC_XO: board = std::make_shared<XOBoard>(); break;
        case GameKind::SUS_GAME: board = std::make_shared<sus_game::SUS_Board>(s1, s2, ' '); break;
        case GameKind::FOUR_IN_A_ROW: board = std::make_shared<four_in_a_row::FourInARow_Board>(' '); break;
        case GameKind::FIVE_BY_FIVE: board = std::make_shared<fiveBoard>(); break;
        case GameKind::WORD_XO: board = std::make_shared<WordBoard>(); break;
        case GameKind::MISERE_XO: board = std::make_shared<inverseXOBoard>(); break;
        case GameKind::DIAMOND_XO: board = std::make_shared<DiamondBoard>(); break;
        case GameKind::FOUR_BY_FOUR: board = std::make_shared<FourByFourBoard>(); break;
        case GameKind::PYRAMID_XO: board = std::make_shared<PyramidBoard>(); break;
        case GameKind::MEMORY_XO: board = std::make_shared<MemoryBoard>(); break;
        case GameKind::INFINITY_XO: board = std::make_shared<infinityXOBoard>(); break;
        default: board = std::make_shared<XOBoard>(); break;
    }

    auto p1 = std::make_shared<bgf::Player<char>>(n1, s1, bgf::PlayerType::HUMAN);
    std::shared_ptr<bgf::Player<char>> p2 = vsAI
        ? make_char_ai(g_state.game, s2, s1)
        : std::make_shared<bgf::Player<char>>(n2, s2, bgf::PlayerType::HUMAN);

    g_state.charBoard = board;
    g_state.charEngine = std::make_unique<bgf::GameEngine<char>>(board, std::array{p1, p2}, nullptr);
}

void refresh_ui(HWND hwnd) {
    SetWindowTextA(g_hintLabel, game_hint(g_state.game));
    update_input_controls_visibility();

    int rCount = board_rows(g_state.game);
    int cCount = board_cols(g_state.game);

    if (is_numerical_game(g_state.game)) {
        if (!g_state.intEngine) return;
        const auto matrix = g_state.intEngine->get_board().get_display_matrix();
        bool isOver = (g_state.intEngine->get_status() != bgf::GameStatus::IN_PROGRESS);

        for (int r = 0; r < rCount; ++r) {
            for (int c = 0; c < cCount; ++c) {
                HWND btn = g_state.cellButtons[static_cast<size_t>(r * cCount + c)];
                int val = matrix[r][c];
                std::string txt = (val == 0) ? "" : std::to_string(val);
                SetWindowTextA(btn, txt.c_str());
                EnableWindow(btn, !isOver);
            }
        }

        if (isOver) {
            std::string msg = g_state.intEngine->get_status_message();
            SetWindowTextA(g_statusLabel, ("Result: " + msg).c_str());
            if (!g_state.gameOverPopupShown) {
                g_state.gameOverPopupShown = true;
                MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK | MB_ICONINFORMATION);
            }
        } else {
            std::string turn = "Turn: " + g_state.intEngine->get_current_player().get_name();
            SetWindowTextA(g_statusLabel, turn.c_str());
        }
        return;
    }

    if (!g_state.charEngine) return;
    const auto matrix = g_state.charEngine->get_board().get_display_matrix();
    bool isOver = (g_state.charEngine->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < rCount; ++r) {
        for (int c = 0; c < cCount; ++c) {
            HWND btn = g_state.cellButtons[static_cast<size_t>(r * cCount + c)];
            char ch = matrix[r][c];
            bool isBlocked = (ch == '#') && (g_state.game != GameKind::MEMORY_XO);

            std::string label;
            if (ch != ' ') {
                label.push_back(ch);
            }
            if (g_state.game == GameKind::FOUR_BY_FOUR &&
                g_state.hasSelectedOrigin &&
                g_state.originRow == r &&
                g_state.originCol == c) {
                label = "[" + std::string(1, ch) + "]";
            }

            SetWindowTextA(btn, label.c_str());
            EnableWindow(btn, !isOver && !isBlocked);
        }
    }

    if (isOver) {
        std::string msg = g_state.charEngine->get_status_message();
        if (g_state.game == GameKind::SUS_GAME && g_state.charBoard) {
            auto* sb = dynamic_cast<sus_game::SUS_Board*>(g_state.charBoard.get());
            if (sb) {
                msg += " (S=" + std::to_string(sb->get_score_p1()) +
                       ", U=" + std::to_string(sb->get_score_p2()) + ")";
            }
        }
        SetWindowTextA(g_statusLabel, ("Result: " + msg).c_str());
        if (!g_state.gameOverPopupShown) {
            g_state.gameOverPopupShown = true;
            MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK | MB_ICONINFORMATION);
        }
    } else {
        std::string status = "Turn: " + g_state.charEngine->get_current_player().get_name();
        if (g_state.game == GameKind::SUS_GAME && g_state.charBoard) {
            auto* sb = dynamic_cast<sus_game::SUS_Board*>(g_state.charBoard.get());
            if (sb) {
                status += "  |  Score S: " + std::to_string(sb->get_score_p1()) +
                          " - U: " + std::to_string(sb->get_score_p2());
            }
        } else if (g_state.game == GameKind::FOUR_BY_FOUR && g_state.hasSelectedOrigin) {
            status += "  |  Selected (" + std::to_string(g_state.originRow) + "," +
                      std::to_string(g_state.originCol) + ") -> click adjacent empty cell";
        }
        SetWindowTextA(g_statusLabel, status.c_str());
    }
}

void handle_cell_click(HWND hwnd, int r, int c) {
    if (is_numerical_game(g_state.game)) {
        if (!g_state.intEngine || g_state.intEngine->get_status() != bgf::GameStatus::IN_PROGRESS) {
            return;
        }
        if (g_state.intEngine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            return;
        }

        char buf[16] = {};
        GetWindowTextA(g_numEdit, buf, sizeof(buf));
        int num = std::atoi(buf);

        bgf::Move<int> mv(r, c, num);
        if (g_state.intEngine->submit_move(mv)) {
            if (g_state.intEngine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                g_state.intEngine->step_ai();
            }
            refresh_ui(hwnd);
        } else {
            MessageBoxA(hwnd,
                "Invalid move! Check turn (Odd for P1, Even for P2), number range (1..9), unused number, and empty cell.",
                "Invalid Move", MB_OK | MB_ICONWARNING);
        }
        return;
    }

    if (!g_state.charEngine || g_state.charEngine->get_status() != bgf::GameStatus::IN_PROGRESS) {
        return;
    }
    if (g_state.charEngine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        return;
    }

    char sym = g_state.charEngine->get_current_player().get_symbol();

    if (g_state.game == GameKind::WORD_XO) {
        char buf[16] = {};
        GetWindowTextA(g_letterEdit, buf, sizeof(buf));
        char chosen = sym;
        for (char ch : buf) {
            if (std::isalpha(static_cast<unsigned char>(ch))) {
                chosen = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
                break;
            }
        }
        if (g_state.charEngine->submit_move(bgf::Move<char>(r, c, chosen))) {
            if (g_state.charEngine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                g_state.charEngine->step_ai();
            }
            refresh_ui(hwnd);
        } else {
            MessageBoxA(hwnd, "Invalid move! Choose an empty cell.", "Invalid Move", MB_OK | MB_ICONWARNING);
        }
        return;
    }

    if (g_state.game == GameKind::FOUR_BY_FOUR) {
        char cellChar = g_state.charEngine->get_board().get_cell(r, c);
        if (!g_state.hasSelectedOrigin) {
            if (cellChar == sym) {
                g_state.hasSelectedOrigin = true;
                g_state.originRow = r;
                g_state.originCol = c;
                refresh_ui(hwnd);
            } else {
                MessageBoxA(hwnd, "Select one of your own tokens first!", "4x4 Move", MB_OK | MB_ICONINFORMATION);
            }
            return;
        }

        if (r == g_state.originRow && c == g_state.originCol) {
            g_state.hasSelectedOrigin = false;
            g_state.originRow = -1;
            g_state.originCol = -1;
            refresh_ui(hwnd);
            return;
        }

        bgf::Move<char> mv(r, c, sym, g_state.originRow, g_state.originCol);
        if (g_state.charEngine->submit_move(mv)) {
            g_state.hasSelectedOrigin = false;
            g_state.originRow = -1;
            g_state.originCol = -1;
            if (g_state.charEngine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                g_state.charEngine->step_ai();
            }
            refresh_ui(hwnd);
        } else {
            g_state.hasSelectedOrigin = false;
            g_state.originRow = -1;
            g_state.originCol = -1;
            refresh_ui(hwnd);
            MessageBoxA(hwnd, "Invalid move! Move only 1 step orthogonally into an empty cell.", "Invalid Move", MB_OK | MB_ICONWARNING);
        }
        return;
    }

    if (g_state.charEngine->submit_move(bgf::Move<char>(r, c, sym))) {
        if (g_state.charEngine->get_status() == bgf::GameStatus::IN_PROGRESS) {
            g_state.charEngine->step_ai();
        }
        refresh_ui(hwnd);
    } else {
        MessageBoxA(hwnd, "Invalid move! Try another cell.", "Invalid Move", MB_OK | MB_ICONWARNING);
    }
}

void sync_mode_buttons() {
    bool vsAI = (g_state.mode == ModeKind::HUMAN_VS_AI);
    SendMessageA(g_modeAiBtn, BM_SETCHECK, vsAI ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageA(g_modeHumanBtn, BM_SETCHECK, !vsAI ? BST_CHECKED : BST_UNCHECKED, 0);
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            g_titleFont = CreateFontA(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_uiFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

            HWND header = CreateWindowA("STATIC", "FCAI Board Games Suite (Windows GUI)",
                WS_VISIBLE | WS_CHILD, 24, 12, 460, 28, hwnd, nullptr, nullptr, nullptr);
            SendMessageA(header, WM_SETFONT, (WPARAM)g_titleFont, TRUE);

            HWND gameLbl = CreateWindowA("STATIC", "Game:", WS_VISIBLE | WS_CHILD,
                24, 48, 52, 24, hwnd, nullptr, nullptr, nullptr);
            SendMessageA(gameLbl, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_gameCombo = CreateWindowA("COMBOBOX", "",
                WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                78, 45, 255, 260, hwnd, (HMENU)ID_GAME_COMBO, nullptr, nullptr);
            SendMessageA(g_gameCombo, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            for (int i = 0; i < NUM_GAMES; ++i) {
                SendMessageA(g_gameCombo, CB_ADDSTRING, 0,
                    (LPARAM)game_title(static_cast<GameKind>(i)));
            }
            SendMessageA(g_gameCombo, CB_SETCURSEL, 0, 0);

            g_modeAiBtn = CreateWindowA("BUTTON", "Human vs AI",
                WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP,
                345, 46, 112, 24, hwnd, (HMENU)ID_MODE_AI, nullptr, nullptr);
            SendMessageA(g_modeAiBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_modeHumanBtn = CreateWindowA("BUTTON", "2 Players",
                WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
                462, 46, 92, 24, hwnd, (HMENU)ID_MODE_HUMAN, nullptr, nullptr);
            SendMessageA(g_modeHumanBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_newGameBtn = CreateWindowA("BUTTON", "New Game",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                562, 44, 114, 28, hwnd, (HMENU)ID_NEW_GAME, nullptr, nullptr);
            SendMessageA(g_newGameBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_inputLabel = CreateWindowA("STATIC", "Letter (A-Z):",
                WS_CHILD, 24, 80, 115, 24, hwnd, nullptr, nullptr, nullptr);
            SendMessageA(g_inputLabel, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_letterEdit = CreateWindowA("EDIT", "A",
                WS_CHILD | WS_BORDER | ES_UPPERCASE | ES_CENTER,
                142, 78, 55, 26, hwnd, (HMENU)ID_LETTER_EDIT, nullptr, nullptr);
            SendMessageA(g_letterEdit, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            SendMessageA(g_letterEdit, EM_SETLIMITTEXT, 1, 0);

            g_numEdit = CreateWindowA("EDIT", "1",
                WS_CHILD | WS_BORDER | ES_NUMBER | ES_CENTER,
                142, 78, 55, 26, hwnd, (HMENU)ID_NUM_EDIT, nullptr, nullptr);
            SendMessageA(g_numEdit, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            SendMessageA(g_numEdit, EM_SETLIMITTEXT, 1, 0);

            g_resetBtn = CreateWindowA("BUTTON", "Reset Board",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                562, 78, 114, 26, hwnd, (HMENU)ID_RESET_BOARD, nullptr, nullptr);
            SendMessageA(g_resetBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_statusLabel = CreateWindowA("STATIC", "Turn: Player X",
                WS_VISIBLE | WS_CHILD, 24, 110, 525, 22, hwnd, nullptr, nullptr, nullptr);
            SendMessageA(g_statusLabel, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            g_hintLabel = CreateWindowA("STATIC", "",
                WS_VISIBLE | WS_CHILD, 24, 132, 652, 20, hwnd, nullptr, nullptr, nullptr);
            SendMessageA(g_hintLabel, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            sync_mode_buttons();
            build_cell_buttons(hwnd);
            init_new_game();
            refresh_ui(hwnd);
            return 0;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);

            if (id == ID_GAME_COMBO && code == CBN_SELCHANGE) {
                int sel = static_cast<int>(SendMessageA(g_gameCombo, CB_GETCURSEL, 0, 0));
                if (sel >= 0 && sel < NUM_GAMES) {
                    g_state.game = static_cast<GameKind>(sel);
                    build_cell_buttons(hwnd);
                    init_new_game();
                    refresh_ui(hwnd);
                }
                return 0;
            }

            if (id == ID_MODE_AI) {
                g_state.mode = ModeKind::HUMAN_VS_AI;
                sync_mode_buttons();
                init_new_game();
                refresh_ui(hwnd);
                return 0;
            }

            if (id == ID_MODE_HUMAN) {
                g_state.mode = ModeKind::HUMAN_VS_HUMAN;
                sync_mode_buttons();
                init_new_game();
                refresh_ui(hwnd);
                return 0;
            }

            if (id == ID_NEW_GAME || id == ID_RESET_BOARD) {
                init_new_game();
                refresh_ui(hwnd);
                return 0;
            }

            if (id >= ID_CELL_BASE) {
                int idx = id - ID_CELL_BASE;
                int cCount = board_cols(g_state.game);
                int r = idx / cCount;
                int c = idx % cCount;
                handle_cell_click(hwnd, r, c);
                return 0;
            }
            break;
        }

        case WM_DESTROY: {
            destroy_cell_buttons();
            if (g_titleFont) DeleteObject(g_titleFont);
            if (g_uiFont) DeleteObject(g_uiFont);
            if (g_cellFont) DeleteObject(g_cellFont);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    g_mainWnd = nullptr;

    WNDCLASSA wc = {};
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FCAIBoardGamesGUI";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("FCAIBoardGamesGUI", "FCAI Board Games - Windows GUI",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 710, 575,
        nullptr, nullptr, hInstance, nullptr);

    g_mainWnd = hwnd;
    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
