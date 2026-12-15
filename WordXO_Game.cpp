#include "WordXO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <cstdlib>
// ==================== XOBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream file("dic.txt");
    if (!file.is_open()) {
        std::cerr << "'dic.txt' does not exist.\n";
        return;
    }
    std::string word;
    while (file >> word) {
        if (word.size() != 3) continue;
        std::transform(word.begin(), word.end(), word.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        dictionary.insert(word);
    }
}


bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (!std::isalpha(sym)) {
        return false;
    }
    sym = std::toupper(sym);
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::is_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) return false;
    std::string w{a, b, c};
    return dictionary.count(w) > 0;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    for (int i = 0; i < 3; ++i) {
        if (is_word(board[i][0], board[i][1], board[i][2])) return true; 
        if (is_word(board[0][i], board[1][i], board[2][i])) return true; 
    }
    return is_word(board[0][0], board[1][1], board[2][2]) ||   
           is_word(board[0][2], board[1][1], board[2][0]);   
}


bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}



std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                
                moves.emplace_back(i, j, static_cast<char>('A' + std::rand() % 26));
            }
        }
    }
    return moves;
}




// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
              << ", enter x y (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2
           || !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid. Enter two numbers (0-2) and a letter: ";
    }

    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}