#include "BoardGame_Framework.h"
#include "Memory_Game.cpp"
#include "Numerical_Game.cpp"
#include "XO_Game.cpp"
#include"SUS_Game.cpp"
#include "FourInARow_Game.cpp"
#include <iostream>
#include <memory>
using namespace sus_game;
using namespace four_in_a_row;




int main() {
    while (true) {
        int choice = 0;
        std::cout << "\n==============================\n"
                  << "   The Games\n"
                  << "==============================\n"
                  << "1. Play Memory Game\n"
                  << "2. Play Numerical Game\n"
                  << "3. Play XO Game\n"
                  << "4. Play SUS Game\n"
                  << "5. Play Four in a Row Game\n"
                  << "0. Exit\n"
                  << "Choose an option: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            auto board = std::make_shared<MemoryBoard>();
            auto ui = std::make_shared<MemoryConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }

        if (choice == 2) {
            auto board = std::make_shared<NumericalBoard>();
            auto ui = std::make_shared<NumericalConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<int> engine(board, players, ui);
            engine.run();
        }

        if (choice == 3) {
            auto board = std::make_shared<XOBoard>();
            auto ui = std::make_shared<XOConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }

        if (choice == 4) {
            auto board = std::make_shared<SUS_Board>('S', 'U', ' ');
            auto ui = std::make_shared<SUS_ConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }

        if (choice == 5) {
            auto board = std::make_shared<FourInARow_Board>();
            auto ui = std::make_shared<FourInARow_ConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }
    }

    return 0;
}