#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "5x5TicTacToe_Classes.h"
#include "Word_TicTacToe.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"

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
    auto* ui = new TicTacToe5x5_UI();
    auto* board = new TicTacToe5x5_Board();
    Player<char>** players = ui->setup_players();

    GameManager5x5<char> game(board, players, ui);
    game.run();

    delete players[0];
    delete players[1];
    delete[] players;
    delete board;
    delete ui;
}

void play_word_tictactoe() {
    auto* ui = new Word_TicTacToe_UI();
    auto* board = new Word_Board();
    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();

    delete players[0];
    delete players[1];
    delete[] players;
    delete board;
    delete ui;
}

void play_misere() {
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();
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
            << "4. Misere X-O (3x3)\n"
            << "5. Diamond X-O (5x5)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_5x5();
            break;
        case 3:
            play_word_tictactoe();
            break;
        case 4:
            play_misere();
            break;
        case 5:
            play_diamond();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}