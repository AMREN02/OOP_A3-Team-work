#include "FourByFour_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = board[3][3] = board[0][2] = board[3][1] = 'O';
    board[0][1] = board[3][2] = board[3][0] = board[0][3] = 'X';
    'O';
    'X';
    'X';
    'O';
    'X';
    'O'; 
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

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin() || n_moves <= 0) {
        return false;
    }

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y) ||
        board[from_x][from_y] != BLANK || board[to_x][to_y] != symbol) {
        return false;
    }

    board[from_x][from_y] = symbol;
    board[to_x][to_y] = BLANK;
    --n_moves;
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

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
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

// ==================== FourByFourMinimaxPlayer ====================

FourByFourMinimaxPlayer::FourByFourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourByFourMinimaxPlayer::opponent_symbol() const {
    return this->symbol == 'X' ? 'O' : 'X';
}

int FourByFourMinimaxPlayer::evaluate(const FourByFourBoard& board) const {
    static const int row_steps[4] = {0, 1, 1, 1};
    static const int col_steps[4] = {1, 0, 1, -1};
    int score = 0;

    for (int row = 0; row < board.get_rows(); ++row) {
        for (int col = 0; col < board.get_columns(); ++col) {
            for (int direction = 0; direction < 4; ++direction) {
                int end_row = row + 2 * row_steps[direction];
                int end_col = col + 2 * col_steps[direction];
                if (!board.in_bounds(end_row, end_col)) {
                    continue;
                }

                int mine = 0;
                int theirs = 0;
                for (int offset = 0; offset < 3; ++offset) {
                    char cell = board.get_cell(row + offset * row_steps[direction],
                                               col + offset * col_steps[direction]);
                    mine += cell == this->symbol;
                    theirs += cell == opponent_symbol();
                }
                if (mine != 0 && theirs == 0) {
                    score += mine == 2 ? 12 : 2;
                } else if (theirs != 0 && mine == 0) {
                    score -= theirs == 2 ? 14 : 2;
                }
            }
        }
    }
    return score;
}

int FourByFourMinimaxPlayer::minimax(FourByFourBoard& board, int depth,
                                     bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
    if (board.is_win(self_probe)) {
        return 1000 + depth;
    }
    if (board.is_win(opponent_probe)) {
        return -1000 - depth;
    }
    if (depth == 0) {
        return evaluate(board);
    }

    char next_symbol = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(next_symbol);
    if (moves.empty()) {
        return evaluate(board);
    }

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

std::optional<bgf::Move<char>> FourByFourMinimaxPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }
    std::unique_ptr<bgf::Board<char>> cloned_board = current_board->clone();
    auto* sim_board = dynamic_cast<FourByFourBoard*>(cloned_board.get());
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
        int score = minimax(*sim_board, 5, false,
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

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<FourByFourMinimaxPlayer>(name, symbol);
        }
        if (type == bgf::PlayerType::RANDOM) {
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
