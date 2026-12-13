#include "BoardGame_Framework.h"
#include "XO_Game.cpp"
#include "Numerical_Game.cpp"
#include "InverseXO.cpp"
#include <iostream>
#include <limits>
#include <memory>

void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_inversexo()
{
    auto ui = std::make_shared<inverseXOConsoleUI>();
    auto board = std::make_shared<inverseXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity_xo()
{
    auto ui = std::make_shared<infinityXOConsoleUI>();
    auto board = std::make_shared<infinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "5. inverse X-O (3x3)\n"
                  << "9. Numerical Tic-Tac-Toe (3x3)\n"
                  << "9. infinity Tic-Tac-Toe (3x3)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_xo();
            break;
        case 5:
            play_inversexo();
            break;
        case 9:
            play_numerical();
            break;
        case 10:
            play_infinity_xo();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    std::cout << "done el done \nGame Over";
    return 0;
}
