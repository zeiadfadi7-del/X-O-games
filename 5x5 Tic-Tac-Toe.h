#ifndef TIC_TAC_TOE_5X5_CLASSES_H
#define TIC_TAC_TOE_5X5_CLASSES_H

#include "BoardGame_Classes.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

//Board

class TicTacToe5x5_Board : public Board<char> {
public:
    TicTacToe5x5_Board();

    bool update_board(Move<char>* move) override;

    bool move_token(
        int x_old, int y_old, int x_new, int y_new, char symbol
    );

    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override { return false; }
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;
};

//UI

class TicTacToe5x5_UI : public UI<char> {
public:
    TicTacToe5x5_UI();
    ~TicTacToe5x5_UI() override = default;

    Player<char>* create_player(
        string& name, char symbol, PlayerType type
    ) override;

    Player<char>** setup_players() override;
    Move<char>* get_move(Player<char>* player) override;

    void display_board_with_tokens(TicTacToe5x5_Board* board);
};

//Game Manager

template <typename T>
class GameManager5x5 {
    Board<T>* boardPtr;
    Player<T>* players[2];
    UI<T>* ui;

public:
    GameManager5x5(Board<T>* board, Player<T>* player_list[2], UI<T>* user_interface)
        : boardPtr(board), ui(user_interface) {
        players[0] = player_list[0];
        players[1] = player_list[1];

        players[0]->set_board_ptr(board);
        players[1]->set_board_ptr(board);
    }

    void run() {
        while (true) {
            // Player 1's turn.
            Move<T>* move0 = ui->get_move(players[0]);
            if (move0 == nullptr) {
                ui->display_message("No valid move available. Game over.");
                return;
            }

            if (boardPtr->is_win(players[0])) {
                ui->display_message(players[0]->get_name() + " wins!");
                delete move0;
                return;
            }

            if (boardPtr->is_draw(players[0])) {
                ui->display_message("Draw!");
                delete move0;
                return;
            }

            delete move0;

            // Player 2's turn.
            Move<T>* move1 = ui->get_move(players[1]);
            if (move1 == nullptr) {
                ui->display_message("No valid move available. Game over.");
                return;
            }

            if (boardPtr->is_win(players[1])) {
                ui->display_message(players[1]->get_name() + " wins!");
                delete move1;
                return;
            }

            if (boardPtr->is_draw(players[1])) {
                ui->display_message("Draw!");
                delete move1;
                return;
            }

            delete move1;
        }
    }
};

#endif
