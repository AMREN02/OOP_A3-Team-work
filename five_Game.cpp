#include "five_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== fiveBoard ====================

fiveBoard::fiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool fiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
//   char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}


int fiveBoard::count_sequences(char s) const {
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int count = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            for (const auto& d : dirs) {
                int ex = i + 2 * d[0];
                int ey = j + 2 * d[1];
                if (ex < 0 || ex >= 5 || ey < 0 || ey >= 5) continue;

                if (board[i][j] == s &&
                    board[i + d[0]][j + d[1]] == s &&
                    board[ex][ey] == s) {
                    ++count;
                }
            }
        }
    }
    return count;
}



bool fiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MOVES) return false;

    char me = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char other = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) > count_sequences(other);
}

bool fiveBoard::is_draw(const bgf::Player<char>&) const {
    if (n_moves < MOVES) return false;
    return count_sequences('X') == count_sequences('O');
}

std::vector<bgf::Move<char>> fiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= MOVES) return moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== fiveConsoleUI ====================

fiveConsoleUI::fiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> fiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> fiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}