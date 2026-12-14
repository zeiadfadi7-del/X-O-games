#include "5x5TicTacToe_Classes.h"
#include <cstdlib>
#include <utility>
#include <vector>
using namespace std;

TicTacToe5x5_Board::TicTacToe5x5_Board() : Board<char>(5, 5) {
    for (int j = 0; j < 5; ++j) {
        board[0][j] = (j % 2 == 0) ? 'O' : 'X';
        board[4][j] = (j % 2 == 0) ? 'X' : 'O';
    }

    for (int i = 1; i <= 3; ++i) {
        for (int j = 0; j < 5; ++j) {
            board[i][j] = ' ';
        }
    }
}

bool TicTacToe5x5_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char symbol = move->get_symbol();

    if (x < 0 || x >= 5 || y < 0 || y >= 5) {
        return false;
    }

    if (board[x][y] != ' ') {
        return false;
    }

    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool TicTacToe5x5_Board::move_token(
    int x_old, int y_old, int x_new, int y_new, char symbol
) {
    if (x_old < 0 || x_old >= 5 || y_old < 0 || y_old >= 5 ||
        x_new < 0 || x_new >= 5 || y_new < 0 || y_new >= 5) {
        return false;
    }

    if (board[x_old][y_old] != symbol || board[x_new][y_new] != ' ') {
        return false;
    }

    bool adjacent =
        (abs(x_new - x_old) == 1 && y_new == y_old) ||
        (abs(y_new - y_old) == 1 && x_new == x_old);

    if (!adjacent) {
        return false;
    }

    board[x_new][y_new] = symbol;
    board[x_old][y_old] = ' ';
    ++n_moves;
    return true;
}

bool TicTacToe5x5_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();

    const int directions[4][2] = {
        {0, 1},   
        {1, 0},  
        {1, 1},   
        {1, -1} 
    };

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            for (const auto& direction : directions) {
                int end_row = row + 2 * direction[0];
                int end_col = col + 2 * direction[1];

                if (end_row < 0 || end_row >= 5 ||
                    end_col < 0 || end_col >= 5) {
                    continue;
                }

                if (board[row][col] == symbol &&
                    board[row + direction[0]][col + direction[1]] == symbol &&
                    board[end_row][end_col] == symbol) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool TicTacToe5x5_Board::is_draw(Player<char>* player) {
    return n_moves >= 25 && !is_win(player);
}

bool TicTacToe5x5_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

TicTacToe5x5_UI::TicTacToe5x5_UI()
    : UI<char>("Welcome to 5x5 Tic-Tac-Toe!", 3) {}

Player<char>* TicTacToe5x5_UI::create_player(
    string& name, char symbol, PlayerType type
) {
    cout << "Creating "
         << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char>** TicTacToe5x5_UI::setup_players() {
    Player<char>** players = new Player<char>*[2];
    vector<string> types = {"Human", "Computer"};

    string name1 = get_player_name("Player 1 (X)");
    PlayerType type1 = get_player_type_choice("Player 1", types);
    players[0] = create_player(name1, 'X', type1);

    string name2 = get_player_name("Player 2 (O)");
    PlayerType type2 = get_player_type_choice("Player 2", types);
    players[1] = create_player(name2, 'O', type2);

    return players;
}

void TicTacToe5x5_UI::display_board_with_tokens(TicTacToe5x5_Board* board) {
    cout << "       0   1   2   3   4\n";
    cout << "     -----------------------\n";

    for (int i = 0; i < 5; ++i) {
        cout << "  " << i << "  |";
        for (int j = 0; j < 5; ++j) {
            cout << " " << board->get_cell(i, j) << " |";
        }
        cout << "\n     -----------------------\n";
    }
}

Move<char>* TicTacToe5x5_UI::get_move(Player<char>* player) {
    int x_old, y_old, x_new, y_new;

    auto* board =
        dynamic_cast<TicTacToe5x5_Board*>(player->get_board_ptr());

    if (board == nullptr) {
        return nullptr;
    }

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s turn ("
             << player->get_symbol() << ")\n";

        // The player selects one of their existing tokens.
        while (true) {
            cout << "Select token to move (row col): ";

            if (!(cin >> x_old >> y_old)) {
                return nullptr;
            }

            if (x_old < 0 || x_old >= 5 || y_old < 0 || y_old >= 5 ||
                board->get_cell(x_old, y_old) != player->get_symbol()) {
                cout << "Invalid token selection!\n";
                continue;
            }

            break;
        }
        while (true) {
            cout << "Enter new position (row col): ";

            if (!(cin >> x_new >> y_new)) {
                return nullptr;
            }

            bool valid =
                x_new >= 0 && x_new < 5 &&
                y_new >= 0 && y_new < 5 &&
                board->get_cell(x_new, y_new) == ' ' &&
                ((abs(x_new - x_old) == 1 && y_new == y_old) ||
                 (abs(y_new - y_old) == 1 && x_new == x_old));

            if (!valid) {
                cout << "Invalid move! Choose an empty adjacent cell.\n";
                continue;
            }

            break;
        }

        if (!board->move_token(
                x_old, y_old, x_new, y_new, player->get_symbol())) {
            cout << "Invalid move!\n";
            return nullptr;
        }

        display_board_with_tokens(board);
        return new Move<char>(x_new, y_new, player->get_symbol());
    }

    using Position = pair<int, int>;
    vector<pair<Position, Position>> possible_moves;

    const int directions[4][2] = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    };

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (board->get_cell(row, col) != player->get_symbol()) {
                continue;
            }

            for (const auto& direction : directions) {
                int new_row = row + direction[0];
                int new_col = col + direction[1];

                if (new_row >= 0 && new_row < 5 &&
                    new_col >= 0 && new_col < 5 &&
                    board->get_cell(new_row, new_col) == ' ') {
                    possible_moves.push_back({
                        {row, col}, {new_row, new_col}
                    });
                }
            }
        }
    }

    if (possible_moves.empty()) {
        return nullptr;
    }

    const auto& selected =
        possible_moves[static_cast<size_t>(rand()) % possible_moves.size()];

    x_old = selected.first.first;
    y_old = selected.first.second;
    x_new = selected.second.first;
    y_new = selected.second.second;

    if (!board->move_token(
            x_old, y_old, x_new, y_new, player->get_symbol())) {
        return nullptr;
    }

    cout << "Computer moves " << player->get_symbol()
         << " from (" << x_old << "," << y_old << ") to ("
         << x_new << "," << y_new << ")\n";

    display_board_with_tokens(board);
    return new Move<char>(x_new, y_new, player->get_symbol());
}
