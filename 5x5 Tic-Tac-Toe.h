#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class TicTacToe5x5_Board : public bgf::Board<char> {
public:
    static constexpr int SIZE = 5;
    static constexpr int MAX_MOVES = 24;

    TicTacToe5x5_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    int count_sequences(char symbol) const;
    bool is_finished() const { return n_moves >= MAX_MOVES; }
};

class TicTacToe5x5_UI : public bgf::ConsoleUI<char> {
public:
    TicTacToe5x5_UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& name, char symbol,
                                                     bgf::PlayerType type);
};
