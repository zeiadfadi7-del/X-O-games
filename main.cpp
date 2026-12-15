#include "BoardGame_Framework.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "InfinityXO_Game.h"
#include "MemoryXO.h"
#include "XO_Game.h"
#include "4 by 4 X-O.h"
#include "pyramid_X-O.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << "Final Board Reveal:\n";
    ui->display_board_matrix(board->get_board_matrix());
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4by4_xo() {
    auto ui = std::make_shared<XO4ConsoleUI>();
    auto board = std::make_shared<XO4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid_xo() {
    auto ui = std::make_shared<pyramid_XO_ConsoleUI>();
    auto board = std::make_shared<pyramid_XO_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond_xo() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Misere_xo() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "7. Misere Tic-Tac-Toe (3x3)\n"  
            << "6. Diamond Tic-Tac-Toe (5x5)\n"
            << "5. Pyramid X-O (Pyramid)\n"
            << "4. 4 by 4 X-O (4x4)\n"
            << "3. Infinity X-O (3x3)\n"
            << "2. Memory X-O (3x3)\n"
            << "1. Classic X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_memory_xo();
            break;
        case 3:
            play_infinity_xo();
            break;
        case 4:
            play_4by4_xo();
            break;
        case 5:
            play_pyramid_xo();
            break;

        case 6:
            play_Diamond_xo();
            break;

        case 7:
            play_Misere_xo();
            break;
        
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}