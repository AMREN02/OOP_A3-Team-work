#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

// the 7 three-cell lines that count as a win on the pyramid shape
static const int lines[7][3][2] = {
    { {2,0}, {2,1}, {2,2} },
    { {2,1}, {2,2}, {2,3} },
    { {2,2}, {2,3}, {2,4} },
    { {1,1}, {1,2}, {1,3} },
    { {0,2}, {1,1}, {2,0} },
    { {0,2}, {1,2}, {2,2} },
    { {0,2}, {1,3}, {2,4} }
};

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    board[0][0] = BLOCK;
    board[0][1] = BLOCK;
    board[0][3] = BLOCK;
    board[0][4] = BLOCK;
    board[1][0] = BLOCK;
    board[1][4] = BLOCK;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 7; ++i) {
        int r1 = lines[i][0][0], c1 = lines[i][0][1];
        int r2 = lines[i][1][0], c2 = lines[i][1][1];
        int r3 = lines[i][2][0], c3 = lines[i][2][1];

        if (board[r1][c1] == s && board[r2][c2] == s && board[r3][c3] == s) {
            return true;
        }
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    std::string p1_name = prompt_player_name("Player X");
    int p1_choice = 0;
    while (p1_choice != 1 && p1_choice != 2) {
        std::cout << "Choose Player X type:\n1. Human\n2. Random Computer\n> ";
        if (!(std::cin >> p1_choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            p1_choice = 0;
        }
    }

    std::string p2_name = prompt_player_name("Player O");
    int p2_choice = 0;
    while (p2_choice != 1 && p2_choice != 2) {
        std::cout << "Choose Player O type:\n1. Human\n2. Random Computer\n> ";
        if (!(std::cin >> p2_choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            p2_choice = 0;
        }
    }

    std::shared_ptr<bgf::Player<char>> p1;
    if (p1_choice == 2) {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'X');
    } else {
        p1 = std::make_shared<bgf::Player<char>>(p1_name, 'X', bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (p2_choice == 2) {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'O');
    } else {
        p2 = std::make_shared<bgf::Player<char>>(p2_name, 'O', bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") - row (0 top, 1 mid, 2 bottom) and column: ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
