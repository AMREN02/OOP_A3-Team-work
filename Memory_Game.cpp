#include "Memory_Game.h"
#include <iostream>

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int i = 0; i < rows; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
            return true;
        }
    }

    for (int j = 0; j < columns; ++j) {
        if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym) {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == rows * columns) && !is_win(player);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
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

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display(rows, std::vector<char>(columns, BLANK));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                display[i][j] = HIDDEN;
            }
        }
    }
    return display;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};
    std::string labels[2] = {"Player X", "Player O"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        int choice = 0;
        while (choice != 1 && choice != 2) {
            std::cout << "Choose " << labels[i] << " type:\n"
                      << "1. Human\n"
                      << "2. Random Computer\n> ";
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                choice = 0;
            }
        }

        if (choice == 2) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0, y = 0;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0..2): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
