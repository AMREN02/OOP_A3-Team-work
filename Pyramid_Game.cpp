#include "Pyramid_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>


// the 7 three-cell lines that count as a win on the pyramid shape
static const int lines[7][3][2] = {
    { {2,0}, {2,1}, {2,2} },
    { {2,1}, {2,2}, {2,3} },
    { {2,2}, {2,3}, {2,4} },
    { {1,1}, {1,2}, {1,3} },
    { {0,2}, {1,1}, {2,0} },
    { {0,2}, {1,2}, {2,2} },
    { {0,2}, {1,3}, {2,4} }
};

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    board[0][0] = BLOCK;
    board[0][1] = BLOCK;
    board[0][3] = BLOCK;
    board[0][4] = BLOCK;
    board[1][0] = BLOCK;
    board[1][4] = BLOCK;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != move.get_symbol() || n_moves <= 0) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 7; ++i) {
        int r1 = lines[i][0][0], c1 = lines[i][0][1];
        int r2 = lines[i][1][0], c2 = lines[i][1][1];
        int r3 = lines[i][2][0], c3 = lines[i][2][1];

        if (board[r1][c1] == s && board[r2][c2] == s && board[r3][c3] == s) {
            return true;
        }
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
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

// ==================== PyramidMinimaxPlayer ====================

PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return this->symbol == 'X' ? 'O' : 'X';
}

int PyramidMinimaxPlayer::minimax(bgf::Board<char>& board, int depth,
                                  bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
    if (board.is_win(self_probe)) {
        return 10 - depth;
    }
    if (board.is_win(opponent_probe)) {
        return depth - 10;
    }
    if (board.is_draw(self_probe)) {
        return 0;
    }

    char next_symbol = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(next_symbol);
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        if (!board.update_board(move)) {
            continue;
        }
        int score = minimax(board, depth + 1, !is_maximizing);
        board.undo_move(move);
        best_score = is_maximizing ? std::max(best_score, score)
                                   : std::min(best_score, score);
    }
    return best_score;
}

std::optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }
    std::unique_ptr<bgf::Board<char>> sim_board = current_board->clone();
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
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<PyramidMinimaxPlayer>(name, symbol);
        }
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {create_player("Player X", 'X'), create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") - row (0 top, 1 mid, 2 bottom) and column: ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
