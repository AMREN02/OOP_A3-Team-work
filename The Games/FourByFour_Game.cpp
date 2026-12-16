#include "FourByFour_Game.h"
#include <iostream>
#include <limits>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(x, y)) {
        return false;
    }
    if (board[fx][fy] != sym) {
        return false;
    }
    if (board[x][y] != BLANK) {
        return false;
    }

    int dx = x - fx;
    int dy = y - fy;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    if (dx + dy != 1) {
        return false;
    }

    board[fx][fy] = BLANK;
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int dr[4] = { 0, 1, 1, 1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != s) {
                continue;
            }

            for (int d = 0; d < 4; ++d) {
                int x2 = i + dr[d];
                int y2 = j + dc[d];
                int x3 = i + 2 * dr[d];
                int y3 = j + 2 * dc[d];

                if (in_bounds(x2, y2) && in_bounds(x3, y3) &&
                    board[x2][y2] == s && board[x3][y3] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>&) const {
    return false;
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) {
                continue;
            }

            for (int d = 0; d < 4; ++d) {
                int ni = i + dx[d];
                int nj = j + dy[d];

                if (in_bounds(ni, nj) && board[ni][nj] == BLANK) {
                    moves.emplace_back(ni, nj, symbol, i, j);
                }
            }
        }
    }
    return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        int choice = 0;
        while (choice != 1 && choice != 2) {
            std::cout << "Choose " << label << " type:\n"
                      << "1. Human\n"
                      << "2. Random Computer\n> ";
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                choice = 0;
            }
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") - token row and col: ";
    if (!(std::cin >> fx >> fy)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "move to row and col: ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol(), fx, fy);
}
