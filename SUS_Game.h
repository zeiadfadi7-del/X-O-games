#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int score_S = 0;
    int score_U = 0;

    int count_sus_involving(int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score_S() const { return score_S; }
    int get_score_U() const { return score_U; }
};

class SUSMinimaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int evaluate_board(const SUSBoard &board_state) const;
    int minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    SUSMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};