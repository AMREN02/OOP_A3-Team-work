#include "WordXO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <utility>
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

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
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

int WordBoard::count_immediate_word_moves() const {
    static const int lines[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}
    };

    int count = 0;
    for (const auto& line : lines) {
        int blank_index = -1;
        int blanks = 0;
        for (int i = 0; i < 3; ++i) {
            if (board[line[i][0]][line[i][1]] == BLANK) {
                blank_index = i;
                ++blanks;
            }
        }
        if (blanks != 1) {
            continue;
        }

        for (char letter = 'A'; letter <= 'Z'; ++letter) {
            char cells[3];
            for (int i = 0; i < 3; ++i) {
                cells[i] = board[line[i][0]][line[i][1]];
            }
            cells[blank_index] = letter;
            if (is_word(cells[0], cells[1], cells[2])) {
                ++count;
            }
        }
    }
    return count;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}



std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

// ==================== WordMinimaxPlayer ====================

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char WordMinimaxPlayer::opponent_symbol() const {
    return this->symbol == 'X' ? 'O' : 'X';
}

int WordMinimaxPlayer::minimax(WordBoard& board, int depth, bool is_maximizing,
                               int alpha, int beta) const {
    bgf::Player<char> probe("Player", is_maximizing ? this->symbol : opponent_symbol(),
                            bgf::PlayerType::HUMAN);
    if (board.is_win(probe)) {
        return is_maximizing ? depth - 10 : 10 - depth;
    }
    if (board.is_draw(probe)) {
        return 0;
    }
    if (depth == 0) {
        int threats = board.count_immediate_word_moves();
        return is_maximizing ? threats : -threats;
    }

    char next_symbol = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(next_symbol);
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        if (!board.update_board(move)) {
            continue;
        }
        int score = minimax(board, depth - 1, !is_maximizing, alpha, beta);
        board.undo_move(move);

        if (is_maximizing) {
            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
        } else {
            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
        }
        if (alpha >= beta) {
            break;
        }
    }
    return best_score;
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }
    std::unique_ptr<bgf::Board<char>> cloned_board = current_board->clone();
    auto* sim_board = dynamic_cast<WordBoard*>(cloned_board.get());
    if (!sim_board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;
    for (const auto& move : moves) {
        if (!sim_board->update_board(move)) {
            continue;
        }
        int score = minimax(*sim_board, 2, false,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max());
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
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
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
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