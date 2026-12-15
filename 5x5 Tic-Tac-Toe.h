#pragma once
#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class TicTacToe5x5_Board : public bgf::Board<char> {
public:
    TicTacToe5x5_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool move_token(int x_old, int y_old, int x_new, int y_new, char symbol);

    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

private:
    bool has_three(char symbol) const;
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
