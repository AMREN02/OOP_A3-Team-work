#include "Numerical_Game.h"
#include <iostream>
#include <limits>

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
    return n_moves == 9 && !is_win(bgf::Player<int>("", 0, bgf::PlayerType::HUMAN));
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

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, int symbol) -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = prompt_player_name(label);
        int choice = 0;
        while (choice != 1 && choice != 2)
        {
            std::cout << "Choose " << label << " type:\n"
                      << "1. Human\n"
                      << "2. Random Computer\n> ";
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                choice = 0;
            }
        }

        if (choice == 2)
        {
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    std::cout << "Player 1 uses odd numbers; Player 2 uses even numbers.\n";
    return {
        create_player("Odd-number player", 1),
        create_player("Even-number player", 2)};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int> &player)
{
    int x, y, number;
    std::cout << "\n" << player.get_name()<<",";
// << ", enter row, column, and your number (coordinates 0 to 2): ";

while (true)
{
        std::cout <<"enter Row\n";
        std::cin >> x;
        std::cout <<"enter Column\n";
        std::cin >> y;
        std::cout <<"enter Number (1-9)\n";
        std::cin >> number;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter row and column from 0 to 2 \n"
                         "and a number from 1 to 9: \n";
        
        continue;


    }
     if (x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9) {
       
         std::cout << "Invalid input. Enter row and column from 0 to 2 \n"
         "and a number from 1 to 9: \n";
         continue;
    }
    break;

}
return bgf::Move<int>(x, y, number);
}