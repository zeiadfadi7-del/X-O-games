#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "5x5TicTacToe_Classes.h"
#include "Word_TicTacToe.h"

#include <iostream>
#include <limits>
#include <memory>
using namespace std;

void play_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5() {
    auto ui = make_shared<TicTacToe5x5_UI>();
    auto board = make_shared<TicTacToe5x5_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_tictactoe() {
    auto ui = make_shared<Word_TicTacToe_UI>();
    auto board = make_shared<Word_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n==============================\n"
             << "   FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. 5x5 Tic-Tac-Toe\n"
             << "3. Word Tic-Tac-Toe\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: play_xo(); break;
        case 2: play_5x5(); break;
        case 3: play_word_tictactoe(); break;
        default: cout << "Invalid choice. Try again.\n"; break;
        }
    }

    return 0;
}
