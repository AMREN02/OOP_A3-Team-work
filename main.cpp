#include "BoardGame_Framework.h"
#include "XO_Game.cpp"
#include "SUS_Game.cpp"
#include "FourInARow_Game.cpp"
#include "five_Game.cpp"
#include "WordXO_Game.cpp"
#include "InverseXO.cpp"
#include "Diamond_Game.cpp"
#include "FourByFour_Game.cpp"
#include "Pyramid_Game.cpp"
#include "Numerical.cpp"
#include "Memory_Game.cpp"
#include "Infinity_XO.cpp"
#include <iostream>
#include <limits>
#include <memory>

// 1
void play_sus()
{
    auto ui = std::make_shared<sus_game::SUS_ConsoleUI>();
    auto board = std::make_shared<sus_game::SUS_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 2
void play_four_in_a_row()
{
    auto ui = std::make_shared<four_in_a_row::FourInARow_ConsoleUI>();
    auto board = std::make_shared<four_in_a_row::FourInARow_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 3
void play_XO_5X5()
{
    auto ui = std::make_shared<fiveConsoleUI>();
    auto board = std::make_shared<fiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 4
void play_Word()
{
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 5
void play_inverse_xo()
{
    auto ui = std::make_shared<inverseXOConsoleUI>();
    auto board = std::make_shared<inverseXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 6
void play_Diamond()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 7
void play_XO_4X4()
{
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 8
void play_Pyramid()
{
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 9
void play_numerical()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
// 10
void play_infinity_xo()
{
    auto ui = std::make_shared<infinityXOConsoleUI>();
    auto board = std::make_shared<infinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 11
void play_memory_xo()
{
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// 12
void play_classic_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "    FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1.  SUS Game\n"
                  << "2.  Four-in-a-row \n"
                  << "3.  5 x 5 Tic Tac Toe \n" // AI done
                  << "4.  Word Tic-tac-toe \n"  // AI done
                  << "5.  Misere Tic Tac Toe \n"
                  << "6.  Diamond Tic-Tac-Toe \n"   // modify is_win for AI
                  << "7.  4 x 4 Tic-Tac-Toe \n"     // AI done
                  << "8.  Pyramid Tic-Tac-Toe \n"   // AI done
                  << "9.  Numerical Tic-Tac-Toe \n" // AI done
                  << "10. Infinity Tic-Tac-Toe \n"
                  << "11. Memory Tic-Tac-Toe \n" // no AI
                  << "12. Classic XO \n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter a number from 0 to 12.\n";
            continue;
        }

        switch (choice)
        {
        case 0:
            std::cout << "done el done \nGame Over";
            return 0;
        case 1:
            play_sus();
            break;
        case 2:
            play_four_in_a_row();
            break;
        case 3:
            play_XO_5X5();
            break;
        case 4:
            play_Word();
            break;
        case 5:
            play_inverse_xo();
            break;
        case 6:
            play_Diamond();
            break;
        case 7:
            play_XO_4X4();
            break;
        case 8:
            play_Pyramid();
            break;
        case 9:
            play_numerical();
            break;
        case 10:
            play_infinity_xo();
            break;
        case 11:
            play_memory_xo();
            break;
        case 12:
            play_classic_xo();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
