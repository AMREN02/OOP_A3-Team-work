#include "Numerical.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK)
{
}

bool NumericalBoard::update_board(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 9 ||
        num < 1 || num > 9)
    {
        return false;
    }

    const bool odd_turn = n_moves % 2 == 0;
    if ((num % 2 == 1) != odd_turn)
    {
        return false;
    }

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == num)
            {
                return false;
            }
        }
    }

    board[x][y] = num;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != move.get_symbol() || n_moves <= 0)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const
{
    return std::make_unique<NumericalBoard>(*this);
}

bool NumericalBoard::is_win(const bgf::Player<int> &) const
{
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15)
        {
            return true;
        }

        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15)
        {
            return true;
        }
    }

    return (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
            board[0][0] + board[1][1] + board[2][2] == 15) ||
           (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
            board[0][2] + board[1][1] + board[2][0] == 15);
}

bool NumericalBoard::is_draw(const bgf::Player<int> &) const
{
    return n_moves == 9;
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int) const
{
    std::vector<bgf::Move<int>> moves;
    if (n_moves >= 9)
    {
        return moves;
    }

    const bool odd_turn = n_moves % 2 == 0;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != BLANK)
            {
                continue;
            }

            for (int num = odd_turn ? 1 : 2; num <= 9; num += 2)
            {
                bool already_used = false;
                for (int x = 0; x < rows && !already_used; ++x)
                {
                    for (int y = 0; y < columns; ++y)
                    {
                        if (board[x][y] == num)
                        {
                            already_used = true;
                            break;
                        }
                    }
                }

                if (!already_used)
                {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

// ==================== numericalMinimaxPlayer ====================

numericalMinimaxPlayer::numericalMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

int numericalMinimaxPlayer::opponent_symbol() const
{
    return this->symbol == 1 ? 2 : 1;
}

int numericalMinimaxPlayer::evaluate(const NumericalBoard& board, bool is_maximizing) const
{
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

    auto is_unused = [&board](int number) {
        for (const auto& row : board.get_board_matrix()) {
            for (int cell : row) {
                if (cell == number) {
                    return false;
                }
            }
        }
        return true;
    };

    bool next_odd = board.get_n_moves() % 2 == 0;
    int score = 0;
    int perspective = is_maximizing ? 1 : -1;
    for (const auto& line : lines) {
        int sum = 0;
        int empty_count = 0;
        for (int i = 0; i < 3; ++i) {
            int value = board.get_cell(line[i][0], line[i][1]);
            if (value == 0) {
                ++empty_count;
            } else {
                sum += value;
            }
        }

        if (empty_count == 1) {
            int needed = 15 - sum;
            if (needed >= 1 && needed <= 9 && is_unused(needed) &&
                ((needed % 2 == 1) == next_odd)) {
                score += perspective * 100;
            }
        } else if (empty_count == 2) {
            int needed = 15 - sum;
            bool completable = false;
            for (int first = next_odd ? 1 : 2; first <= 9 && !completable; first += 2) {
                int second = needed - first;
                if (second >= 1 && second <= 9 && second != first &&
                    ((second % 2 == 1) != next_odd) &&
                    is_unused(first) && is_unused(second)) {
                    completable = true;
                }
            }
            if (completable) {
                score += perspective * 10;
            }
        }
    }
    return score;
}

int numericalMinimaxPlayer::minimax(NumericalBoard& board, int depth,
                                    bool is_maximizing, int alpha, int beta) const
{
    bgf::Player<int> probe("Player", this->symbol, bgf::PlayerType::AI);
    if (board.is_win(probe)) {
        return is_maximizing ? -100 - depth : 100 + depth;
    }
    if (board.is_draw(probe)) {
        return 0;
    }
    if (depth == 0) {
        return evaluate(board, is_maximizing);
    }

    int next_player = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<int>> moves = board.get_valid_moves(next_player);
    if (moves.empty()) {
        return evaluate(board, is_maximizing);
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

std::optional<bgf::Move<int>> numericalMinimaxPlayer::choose_move()
{
    const bgf::Board<int>* current_board = this->get_board_ptr();
    if (!current_board) {
        return std::nullopt;
    }
    std::unique_ptr<bgf::Board<int>> cloned_board = current_board->clone();
    auto* sim_board = dynamic_cast<NumericalBoard*>(cloned_board.get());
    if (!sim_board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<int>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move;
    for (const auto& move : moves) {
        if (!sim_board->update_board(move)) {
            continue;
        }
        int score = minimax(*sim_board, 4, false,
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



NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, int symbol) -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::AI:
            return std::make_shared<numericalMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    std::cout << "Player 1 uses odd numbers; Player 2 uses even numbers.\n";
    return {
        create_player("Odd-number player", 1),
        create_player("Even-number player", 2)};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int> &player)
{
    int x, y, number;
    std::cout << "\n"
              << player.get_name()
              << ", enter row, column, and your number (coordinates 0 to 2): ";

    while (!(std::cin >> x >> y >> number) ||
           x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column from 0 to 2 \n"
                     "and a number from 1 to 9: ";
    }

    return bgf::Move<int>(x, y, number);
}
