#include "5x5TicTacToe_Classes.h"

#include <cstdlib>
using namespace std;

TicTacToe5x5_Board::TicTacToe5x5_Board() : bgf::Board<char>(5, 5, ' ') {
    for (int j = 0; j < 5; ++j) {
        board[0][j] = (j % 2 == 0) ? 'O' : 'X';
        board[4][j] = (j % 2 == 0) ? 'X' : 'O';
    }
}

bool TicTacToe5x5_Board::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false; 
    return move_token(*move.get_from_x(), *move.get_from_y(),
                      move.get_x(), move.get_y(), move.get_symbol());
}

bool TicTacToe5x5_Board::move_token(int x_old, int y_old, int x_new, int y_new, char symbol) {
    if (!in_bounds(x_old, y_old) || !in_bounds(x_new, y_new)) {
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

bool TicTacToe5x5_Board::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;
    int x = move.get_x(), y = move.get_y();
    int fx = *move.get_from_x(), fy = *move.get_from_y();

    if (!in_bounds(x, y) || !in_bounds(fx, fy)) return false;
    if (board[x][y] != move.get_symbol() || board[fx][fy] != ' ') return false;

    board[fx][fy] = move.get_symbol();
    board[x][y] = ' ';
    --n_moves;
    return true;
}

unique_ptr<bgf::Board<char>> TicTacToe5x5_Board::clone() const {
    return make_unique<TicTacToe5x5_Board>(*this);
}

vector<bgf::Move<char>> TicTacToe5x5_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    const int directions[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (board[row][col] != symbol) continue;

            for (const auto& d : directions) {
                int new_row = row + d[0];
                int new_col = col + d[1];

                if (in_bounds(new_row, new_col) && board[new_row][new_col] == ' ') {
                    moves.emplace_back(new_row, new_col, symbol, row, col);
                }
            }
        }
    }
    return moves;
}

bool TicTacToe5x5_Board::has_three(char symbol) const {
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

                if (!in_bounds(end_row, end_col)) continue;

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

bool TicTacToe5x5_Board::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool TicTacToe5x5_Board::is_draw(const bgf::Player<char>& player) const {
    if (has_three(player.get_symbol())) return false;
    if (n_moves >= 25) return true;

    // The opponent (next to move) is completely blocked -> end the game as a draw
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opponent).empty();
}

namespace {
    bool read_pair(int& a, int& b) {
        if (cin >> a >> b) return true;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
}

TicTacToe5x5_UI::TicTacToe5x5_UI() : bgf::ConsoleUI<char>(3) {}

shared_ptr<bgf::Player<char>> TicTacToe5x5_UI::create_player(const string& name, char symbol,
                                                             bgf::PlayerType type) {
    cout << "Creating "
         << (type == bgf::PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    if (type == bgf::PlayerType::HUMAN)
        return make_shared<bgf::Player<char>>(name, symbol, type);

    if (type == bgf::PlayerType::AI)
        display_message("Smart AI is not available for this game yet, using Random Computer.");

    return make_shared<bgf::RandomPlayer<char>>(name, symbol);
}

array<shared_ptr<bgf::Player<char>>, 2> TicTacToe5x5_UI::setup_players() {
    display_message("Welcome to 5x5 Tic-Tac-Toe!");

    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    players[0] = create_player(name1, 'X', type1);

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    players[1] = create_player(name2, 'O', type2);

    return players;
}

optional<bgf::Move<char>> TicTacToe5x5_UI::get_human_move(const bgf::Player<char>& player) {
    const bgf::Board<char>* board = player.get_board_ptr();
    if (board == nullptr) return nullopt;

    char symbol = player.get_symbol();
    int x_old, y_old, x_new, y_new;

    cout << player.get_name() << "'s turn (" << symbol << ")\n";

    while (true) {
        cout << "Select token to move (row col): ";
        if (!read_pair(x_old, y_old)) return nullopt;

        if (!board->in_bounds(x_old, y_old) || board->get_cell(x_old, y_old) != symbol) {
            cout << "Invalid token selection!\n";
            continue;
        }
        break;
    }

    while (true) {
        cout << "Enter new position (row col): ";
        if (!read_pair(x_new, y_new)) return nullopt;

        bool valid =
            board->in_bounds(x_new, y_new) &&
            board->get_cell(x_new, y_new) == ' ' &&
            ((abs(x_new - x_old) == 1 && y_new == y_old) ||
             (abs(y_new - y_old) == 1 && x_new == x_old));

        if (!valid) {
            cout << "Invalid move! Choose an empty adjacent cell.\n";
            continue;
        }
        break;
    }

    return bgf::Move<char>(x_new, y_new, symbol, x_old, y_old);
}
