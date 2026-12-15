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

bool fiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != move.get_symbol() || n_moves <= 0) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> fiveBoard::clone() const {
    return std::make_unique<fiveBoard>(*this);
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

bool fiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MOVES) return false;

    char me = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char other = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) < count_sequences(other);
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

// ==================== fiveMinimaxPlayer ====================

fiveMinimaxPlayer::fiveMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char fiveMinimaxPlayer::opponent_symbol() const {
    return this->symbol == 'X' ? 'O' : 'X';
}

int fiveMinimaxPlayer::minimax(fiveBoard& board, int depth, bool is_maximizing,
                               int alpha, int beta) const {
    int score = board.count_sequences(this->symbol) -
                board.count_sequences(opponent_symbol());
    if (board.get_n_moves() >= 24) {
        return score * 10000;
    }
    if (depth == 0) {
        return score * 100;
    }

    char next_symbol = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(next_symbol);
    if (moves.empty()) {
        return score * 100;
    }

    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        if (!board.update_board(move)) {
            continue;
        }
        int move_score = minimax(board, depth - 1, !is_maximizing, alpha, beta);
        board.undo_move(move);

        if (is_maximizing) {
            best_score = std::max(best_score, move_score);
            alpha = std::max(alpha, best_score);
        } else {
            best_score = std::min(best_score, move_score);
            beta = std::min(beta, best_score);
        }
        if (alpha >= beta) {
            break;
        }
    }
    return best_score;
}

std::optional<bgf::Move<char>> fiveMinimaxPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> cloned_board = current_board->clone();
    auto* sim_board = dynamic_cast<fiveBoard*>(cloned_board.get());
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
        int score = minimax(*sim_board, 3, false,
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
        case bgf::PlayerType::AI:
            return std::make_shared<fiveMinimaxPlayer>(name, symbol);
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