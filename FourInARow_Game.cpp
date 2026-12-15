#include "FourInARow_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace four_in_a_row {

FourInARow_Board::FourInARow_Board(char blank)
    : bgf::Board<char>(6, 7, blank),
      empty_cell(blank),
      last_symbol(blank) {}

int FourInARow_Board::find_lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) {
        return -1;
    }
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == empty_cell) {
            return r;
        }
    }
    return -1;
}

bool FourInARow_Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    int target_row = find_lowest_empty_row(col);
    if (target_row == -1) {
        return false;
    }

    board[target_row][col] = sym;
    last_symbol = sym;
    ++n_moves;
    return true;
}

bool FourInARow_Board::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) {
        return false;
    }
    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != empty_cell) {
            board[r][col] = empty_cell;
            if (n_moves > 0) {
                --n_moves;
            }
            return true;
        }
    }
    return false;
}

bool FourInARow_Board::check_four_in_line(char sym) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym) {
                return true;
            }
        }
    }

    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARow_Board::is_win(const bgf::Player<char>& player) const {
    return check_four_in_line(player.get_symbol());
}

bool FourInARow_Board::is_lose(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    if (sym == 'X') return check_four_in_line('O');
    if (sym == 'O') return check_four_in_line('X');
    return false;
}

bool FourInARow_Board::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return (n_moves >= rows * columns) &&
           !check_four_in_line('X') &&
           !check_four_in_line('O');
}

bool FourInARow_Board::game_is_over(const bgf::Player<char>& player) const {
    (void)player;
    return check_four_in_line('X') || check_four_in_line('O') || (n_moves >= rows * columns);
}

std::vector<bgf::Move<char>> FourInARow_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid;
    for (int c = 0; c < columns; ++c) {
        int r = find_lowest_empty_row(c);
        if (r != -1) {
            valid.emplace_back(r, c, symbol);
        }
    }
    return valid;
}

std::unique_ptr<bgf::Board<char>> FourInARow_Board::clone() const {
    auto copy = std::make_unique<FourInARow_Board>(empty_cell);
    copy->board = this->board;
    copy->n_moves = this->n_moves;
    copy->last_symbol = this->last_symbol;
    return copy;
}

FourInARow_SmartAI_Player::FourInARow_SmartAI_Player(std::string name, char symbol, char opponent_symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      ai_symbol(symbol),
      opp_symbol(opponent_symbol),
      max_depth(depth) {}

int FourInARow_SmartAI_Player::score_window(char c1, char c2, char c3, char c4) const {
    int ai_cnt = 0, opp_cnt = 0, empty_cnt = 0;
    char arr[4] = {c1, c2, c3, c4};
    for (char ch : arr) {
        if (ch == ai_symbol) ++ai_cnt;
        else if (ch == opp_symbol) ++opp_cnt;
        else ++empty_cnt;
    }

    if (ai_cnt == 4) return 100000;
    if (opp_cnt == 4) return -100000;

    int score = 0;
    if (ai_cnt == 3 && empty_cnt == 1) score += 100;
    else if (ai_cnt == 2 && empty_cnt == 2) score += 10;

    if (opp_cnt == 3 && empty_cnt == 1) score -= 120;

    return score;
}

int FourInARow_SmartAI_Player::evaluate_board(const FourInARow_Board& b) const {
    int score = 0;
    const auto& g = b.get_board_matrix();
    int r_cnt = b.get_rows();
    int c_cnt = b.get_columns();

    int center_col = c_cnt / 2;
    int center_ai = 0;
    for (int r = 0; r < r_cnt; ++r) {
        if (g[r][center_col] == ai_symbol) ++center_ai;
    }
    score += center_ai * 15;

    for (int r = 0; r < r_cnt; ++r) {
        for (int c = 0; c <= c_cnt - 4; ++c) {
            score += score_window(g[r][c], g[r][c + 1], g[r][c + 2], g[r][c + 3]);
        }
    }

    for (int c = 0; c < c_cnt; ++c) {
        for (int r = 0; r <= r_cnt - 4; ++r) {
            score += score_window(g[r][c], g[r + 1][c], g[r + 2][c], g[r + 3][c]);
        }
    }

    for (int r = 0; r <= r_cnt - 4; ++r) {
        for (int c = 0; c <= c_cnt - 4; ++c) {
            score += score_window(g[r][c], g[r + 1][c + 1], g[r + 2][c + 2], g[r + 3][c + 3]);
        }
    }

    for (int r = 3; r < r_cnt; ++r) {
        for (int c = 0; c <= c_cnt - 4; ++c) {
            score += score_window(g[r][c], g[r - 1][c + 1], g[r - 2][c + 2], g[r - 3][c + 3]);
        }
    }

    return score;
}

bool FourInARow_SmartAI_Player::is_terminal(const FourInARow_Board& b) const {
    return b.check_four_in_line(ai_symbol) ||
           b.check_four_in_line(opp_symbol) ||
           b.get_valid_moves(ai_symbol).empty();
}

int FourInARow_SmartAI_Player::minimax(FourInARow_Board& b, int depth, bool is_maximizing, int alpha, int beta) {
    bool ai_won = b.check_four_in_line(ai_symbol);
    bool opp_won = b.check_four_in_line(opp_symbol);

    if (ai_won) {
        return 1000000 + depth * 100;
    }
    if (opp_won) {
        return -1000000 - depth * 100;
    }

    std::vector<bgf::Move<char>> moves = b.get_valid_moves(is_maximizing ? ai_symbol : opp_symbol);
    if (moves.empty()) {
        return 0;
    }
    if (depth == 0) {
        return evaluate_board(b);
    }

    if (is_maximizing) {
        int value = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            b.update_board(m);
            value = std::max(value, minimax(b, depth - 1, false, alpha, beta));
            b.undo_move(m);
            alpha = std::max(alpha, value);
            if (alpha >= beta) break;
        }
        return value;
    } else {
        int value = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            b.update_board(m);
            value = std::min(value, minimax(b, depth - 1, true, alpha, beta));
            b.undo_move(m);
            beta = std::min(beta, value);
            if (alpha >= beta) break;
        }
        return value;
    }
}

std::optional<bgf::Move<char>> FourInARow_SmartAI_Player::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }

    auto cloned_ptr = current_board->clone();
    FourInARow_Board* sim_board = dynamic_cast<FourInARow_Board*>(cloned_ptr.get());
    if (!sim_board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(ai_symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        sim_board->update_board(m);
        int score = minimax(*sim_board, max_depth - 1, false,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max());
        sim_board->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

FourInARow_ConsoleUI::FourInARow_ConsoleUI(int width) : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARow_ConsoleUI::setup_players() {
    

    std::string p1_name = prompt_player_name("Player 1 ('X')");
    bgf::PlayerType p1_type = prompt_player_type("Player 1 ('X')");

    std::string p2_name = prompt_player_name("Player 2 ('O')");
    bgf::PlayerType p2_type = prompt_player_type("Player 2 ('O')");

    std::shared_ptr<bgf::Player<char>> p1;
    if (p1_type == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'X');
    } else if (p1_type == bgf::PlayerType::AI) {
        p1 = std::make_shared<FourInARow_SmartAI_Player>(p1_name, 'X', 'O', 5);
    } else {
        p1 = std::make_shared<bgf::Player<char>>(p1_name, 'X', bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (p2_type == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'O');
    } else if (p2_type == bgf::PlayerType::AI) {
        p2 = std::make_shared<FourInARow_SmartAI_Player>(p2_name, 'O', 'X', 5);
    } else {
        p2 = std::make_shared<bgf::Player<char>>(p2_name, 'O', bgf::PlayerType::HUMAN);
    }

    return {p1, p2};
}

std::optional<bgf::Move<char>> FourInARow_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") - Choose column (0 to 6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}

} 
