#pragma once
#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Word_Board : public bgf::Board<char> {
private:
    std::vector<std::string> dictionary;

    bool is_word(const std::string& s) const;

public:
    Word_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    void load_dictionary();
};

class Word_TicTacToe_UI : public bgf::ConsoleUI<char> {
public:
    Word_TicTacToe_UI(int width = 3);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& name, char id,
                                                     bgf::PlayerType type);
};
