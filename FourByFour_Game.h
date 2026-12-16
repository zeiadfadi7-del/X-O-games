#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int SIZE = 4;

    struct AppliedMove {
        int from_x;
        int from_y;
        int to_x;
        int to_y;
        char sym;
    };

    std::vector<AppliedMove> history;

    bool has_three_in_line(char sym) const;
    int score_three_window(const std::array<char, 3>& window, char ai_sym, char opp_sym) const;

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int evaluate_position(char ai_sym, char opp_sym) const;
};

class FourByFourMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 5;

    char opponent_symbol() const;
    int alphabeta(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    FourByFourMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};