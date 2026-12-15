#ifndef SUS_GAME_H
#define SUS_GAME_H

#include "BoardGame_Framework.h"
#include <array>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace sus_game {

class SUS_Board : public bgf::Board<char> {
private:
    char empty_cell;
    int score_p1;
    int score_p2;
    char sym_p1;
    char sym_p2;

    int count_all_sus_sequences() const;

public:
    SUS_Board(char p1_sym = 'S', char p2_sym = 'U', char blank = ' ');

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    int get_score_p1() const { return score_p1; }
    int get_score_p2() const { return score_p2; }
    char get_sym_p1() const { return sym_p1; }
    char get_sym_p2() const { return sym_p2; }
};

class SUS_SmartAI_Player : public bgf::Player<char> {
private:
    char ai_symbol;
    char opp_symbol;
    int max_depth;

    int evaluate_board(const SUS_Board& b) const;
    int minimax(SUS_Board& b, int depth, bool is_maximizing, int alpha, int beta);

public:
    SUS_SmartAI_Player(std::string name, char symbol, char opponent_symbol, int depth = 6);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUS_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    explicit SUS_ConsoleUI(int width = 3);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_scores(const SUS_Board& board) const;
};

} 

#endif
