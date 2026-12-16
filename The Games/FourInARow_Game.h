#ifndef FOUR_IN_A_ROW_GAME_H
#define FOUR_IN_A_ROW_GAME_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace four_in_a_row {

class FourInARow_Board : public bgf::Board<char> {
private:
    char empty_cell;
    char last_symbol;

    int find_lowest_empty_row(int col) const;

public:
    explicit FourInARow_Board(char blank = ' ');

    bool check_four_in_line(char sym) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FourInARow_SmartAI_Player : public bgf::Player<char> {
private:
    char ai_symbol;
    char opp_symbol;
    int max_depth;

    int score_window(char c1, char c2, char c3, char c4) const;
    int evaluate_board(const FourInARow_Board& b) const;
    bool is_terminal(const FourInARow_Board& b) const;
    int minimax(FourInARow_Board& b, int depth, bool is_maximizing, int alpha, int beta);

public:
    FourInARow_SmartAI_Player(std::string name, char symbol, char opponent_symbol, int depth = 5);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInARow_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    explicit FourInARow_ConsoleUI(int width = 3);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

} 

#endif 
