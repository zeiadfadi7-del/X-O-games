#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "5x5TicTacToe_Classes.h"
#include "Word_TicTacToe.h"

#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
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

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. 5x5 Tic-Tac-Toe\n"
                  << "3. Word Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}
