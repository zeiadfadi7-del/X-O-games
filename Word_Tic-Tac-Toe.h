#ifndef _WORD_TICTACTOE_H
#define _WORD_TICTACTOE_H

#include "BoardGame_Classes.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class Word_Board : public Board<char> {
private:
    vector<string> dictionary;

public:
    Word_Board();
    bool update_board(Move<char>* move) override;
    
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    void display_board();
    void load_dictionary();
};

class Word_TicTacToe_UI : public UI<char> {
public:
    Word_TicTacToe_UI(int width = 3);
    Move<char>* get_move(Player<char>* player) override;
};

#endif
