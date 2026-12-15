#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cmath>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLANK)
{
    for (int i = 0; i < 7; i++)
    {
        if (i == 3)
            continue;
        board[0][i] = '#';
        board[i][0] = '#';
        board[6][i] = '#';
        board[i][6] = '#';
    }
    board[1][1] = '#';
    board[1][5] = '#';
    board[5][1] = '#';
    board[5][5] = '#';
}

bool DiamondBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();
    int hor = 0, ver = 0, dr = 0, dl = 0;

    for (int row = 0; row < 7; ++row)
    {
        for (int col = 0; col < 7; ++col)
        {
            if (board[row][col] != s)
                continue;
            ////////hor
            if (col + 3 < 7 && board[row][col + 1] == s &&
                board[row][col + 2] == s && board[row][col + 3] == s)
                hor = 2;
            else if (col + 2 < 7 && board[row][col + 1] == s && board[row][col + 2] == s)
                hor = std::max(hor, 1);

            ///////// ver
            if (row + 3 < 7 && board[row + 1][col] == s &&
                board[row + 2][col] == s && board[row + 3][col] == s)
                ver = 2;
            else if (row + 2 < 7 && board[row + 1][col] == s && board[row + 2][col] == s)
                ver = std::max(ver, 1);

            ///////// jumper
            if (hor + ver >= 3)
                return true;

            ///////// diag r
            if (row + 3 < 7 && col + 3 < 7 && board[row + 1][col + 1] == s &&
                board[row + 2][col + 2] == s && board[row + 3][col + 3] == s)
                dr = 2;
            else if (row + 2 < 7 && col + 2 < 7 && board[row + 1][col + 1] == s && board[row + 2][col + 2] == s)
                dr = std::max(dr, 1);

            ///////// diag l
            if (row + 3 < 7 && col >= 3 && board[row + 1][col - 1] == s &&
                board[row + 2][col - 2] == s && board[row + 3][col - 3] == s)
                dl = 2;
            else if (row + 2 < 7 && col >= 2 && board[row + 1][col - 1] == s && board[row + 2][col - 2] == s)
                dl = std::max(dl, 1);
        }
    }
    return (hor + ver + dr + dl >= 3) && (hor == 2 || ver == 2 || dr == 2 || dl == 2);
}

bool DiamondBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char DiamondMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 30 - depth;
    if (sim_board.is_win(opp_probe))
        return depth - 30;
    if (sim_board.is_draw(self_probe))
        return 0;
    if (depth -(sim_board.get_n_moves()/8)>= 4 )
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move()
{
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(4)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}