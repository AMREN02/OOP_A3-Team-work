#include "SUS_Game.h"
#include <algorithm>
#include <iostream>

namespace sus_game {

SUS_Board::SUS_Board(char p1_sym, char p2_sym, char blank)
    : bgf::Board<char>(3, 3, blank),
      empty_cell(blank),
      score_p1(0),
      score_p2(0),
      sym_p1(p1_sym),
      sym_p2(p2_sym) {}

int SUS_Board::count_all_sus_sequences() const {
    int total = 0;

    for (int r = 0; r < 3; ++r) {
        if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S') {
            ++total;
        }
    }

    for (int c = 0; c < 3; ++c) {
        if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S') {
            ++total;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        ++total;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        ++total;
    }

    return total;
}

bool SUS_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != empty_cell) {
        return false;
    }
    if (sym != sym_p1 && sym != sym_p2) {
        return false;
    }

    int before_count = count_all_sus_sequences();
    board[x][y] = sym;
    ++n_moves;
    int after_count = count_all_sus_sequences();

    int gained = std::max(0, after_count - before_count);
    if (gained > 0) {
        if (sym == sym_p1) {
            score_p1 += gained;
        } else if (sym == sym_p2) {
            score_p2 += gained;
        }
    }

    return true;
}

bool SUS_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] == empty_cell) {
        return false;
    }

    int before_count = count_all_sus_sequences();
    board[x][y] = empty_cell;
    if (n_moves > 0) {
        --n_moves;
    }
    int after_count = count_all_sus_sequences();

    int lost = std::max(0, before_count - after_count);
    if (lost > 0) {
        if (sym == sym_p1) {
            score_p1 = std::max(0, score_p1 - lost);
        } else if (sym == sym_p2) {
            score_p2 = std::max(0, score_p2 - lost);
        }
    }

    return true;
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }
    char sym = player.get_symbol();
    if (sym == sym_p1) {
        return score_p1 > score_p2;
    }
    if (sym == sym_p2) {
        return score_p2 > score_p1;
    }
    return false;
}

bool SUS_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }
    char sym = player.get_symbol();
    if (sym == sym_p1) {
        return score_p1 < score_p2;
    }
    if (sym == sym_p2) {
        return score_p2 < score_p1;
    }
    return false;
}

bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return (n_moves >= rows * columns) && (score_p1 == score_p2);
}

bool SUS_Board::game_is_over(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves >= rows * columns;
}

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == empty_cell) {
                valid.emplace_back(i, j, symbol);
            }
        }
    }
    return valid;
}

std::unique_ptr<bgf::Board<char>> SUS_Board::clone() const {
    auto copy = std::make_unique<SUS_Board>(sym_p1, sym_p2, empty_cell);
    copy->board = this->board;
    copy->score_p1 = this->score_p1;
    copy->score_p2 = this->score_p2;
    copy->n_moves = this->n_moves;
    return copy;
}

SUS_SmartAI_Player::SUS_SmartAI_Player(std::string name, char symbol, char opponent_symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      ai_symbol(symbol),
      opp_symbol(opponent_symbol),
      max_depth(depth) {}

int SUS_SmartAI_Player::evaluate_board(const SUS_Board& b) const {
    int ai_score = (ai_symbol == b.get_sym_p1()) ? b.get_score_p1() : b.get_score_p2();
    int opp_score = (opp_symbol == b.get_sym_p1()) ? b.get_score_p1() : b.get_score_p2();
    return (ai_score - opp_score) * 100;
}

int SUS_SmartAI_Player::minimax(SUS_Board& b, int depth, bool is_maximizing, int alpha, int beta) {
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(is_maximizing ? ai_symbol : opp_symbol);
    if (moves.empty() || depth == 0) {
        return evaluate_board(b);
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, false, alpha, beta);
            b.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, true, alpha, beta);
            b.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SUS_SmartAI_Player::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }

    auto cloned_ptr = current_board->clone();
    SUS_Board* sim_board = dynamic_cast<SUS_Board*>(cloned_ptr.get());
    if (!sim_board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(ai_symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_val = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        sim_board->update_board(m);
        int val = minimax(*sim_board, max_depth - 1, false,
                          std::numeric_limits<int>::min(),
                          std::numeric_limits<int>::max());
        sim_board->undo_move(m);

        if (val > best_val) {
            best_val = val;
            best_move = m;
        }
    }

    return best_move;
}

SUS_ConsoleUI::SUS_ConsoleUI(int width) : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUS_ConsoleUI::setup_players() {
    
    std::string p1_name = prompt_player_name("Player 1 ('S')");
    bgf::PlayerType p1_type = prompt_player_type("Player 1 ('S')");

    std::string p2_name = prompt_player_name("Player 2 ('U')");
    bgf::PlayerType p2_type = prompt_player_type("Player 2 ('U')");

    std::shared_ptr<bgf::Player<char>> p1;
    if (p1_type == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'S');
    } else if (p1_type == bgf::PlayerType::AI) {
        p1 = std::make_shared<SUS_SmartAI_Player>(p1_name, 'S', 'U', 6);
    } else {
        p1 = std::make_shared<bgf::Player<char>>(p1_name, 'S', bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (p2_type == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'U');
    } else if (p2_type == bgf::PlayerType::AI) {
        p2 = std::make_shared<SUS_SmartAI_Player>(p2_name, 'U', 'S', 6);
    } else {
        p2 = std::make_shared<bgf::Player<char>>(p2_name, 'U', bgf::PlayerType::HUMAN);
    }

    return {p1, p2};
}

std::optional<bgf::Move<char>> SUS_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") - Enter row and column (0 to 2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

void SUS_ConsoleUI::display_scores(const SUS_Board& board) const {
    std::cout << "Scores -> " << board.get_sym_p1() << ": " << board.get_score_p1()
              << " | " << board.get_sym_p2() << ": " << board.get_score_p2() << "\n";
}

} 
