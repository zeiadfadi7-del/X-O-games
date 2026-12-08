#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <queue>
#include <string>
#include <utility>
#include <vector>
using namespace std ;
class InfinityXOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    queue<pair<int, int>> move_history;
public:
    InfinityXOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class InfinityXOConsoleUI : public bgf::ConsoleUI<char> {
private:
    bgf::PlayerType prompt_no_ai_player_type(const string& label);
public:
    InfinityXOConsoleUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};