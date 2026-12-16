#include "Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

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

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    if (n_moves > 0) {
        --n_moves;
    }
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

bool MemoryBoard::is_lose(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    bgf::Player<char> opp_probe("Opponent", opp, bgf::PlayerType::HUMAN);
    return (n_moves == rows * columns) && is_win(opp_probe);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }
    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    bgf::Player<char> opp_probe("Opponent", opp, bgf::PlayerType::HUMAN);
    return !is_win(player) && !is_win(opp_probe);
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

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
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

MemorySmartAIPlayer::MemorySmartAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char MemorySmartAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int MemorySmartAIPlayer::evaluate_board(const bgf::Board<char>& sim_board) const {
    int score = 0;
    const auto& g = sim_board.get_board_matrix();
    char ai = this->symbol;
    char opp = opponent_symbol();

    auto score_line = [&](char a, char b, char c) {
        int ai_cnt = (a == ai) + (b == ai) + (c == ai);
        int opp_cnt = (a == opp) + (b == opp) + (c == opp);
        if (ai_cnt > 0 && opp_cnt > 0) return 0;
        if (ai_cnt == 2) return 5;
        if (ai_cnt == 1) return 1;
        if (opp_cnt == 2) return -6;
        if (opp_cnt == 1) return -1;
        return 0;
    };

    for (int i = 0; i < 3; ++i) {
        score += score_line(g[i][0], g[i][1], g[i][2]);
        score += score_line(g[0][i], g[1][i], g[2][i]);
    }
    score += score_line(g[0][0], g[1][1], g[2][2]);
    score += score_line(g[0][2], g[1][1], g[2][0]);

    if (g[1][1] == ai) score += 3;
    else if (g[1][1] == opp) score -= 3;

    return score;
}

int MemorySmartAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best = std::max(best, minimax(sim_board, depth + 1, false, alpha, beta));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best = std::min(best, minimax(sim_board, depth + 1, true, alpha, beta));
            sim_board.undo_move(move);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> MemorySmartAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false,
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

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};
    std::string labels[2] = {"Player X", "Player O"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<MemorySmartAIPlayer>(name, symbols[i]);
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
