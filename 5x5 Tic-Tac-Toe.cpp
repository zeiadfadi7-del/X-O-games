#include "5x5TicTacToe_Classes.h"

using namespace std;

TicTacToe5x5_Board::TicTacToe5x5_Board() : bgf::Board<char>(SIZE, SIZE, ' ') {}

bool TicTacToe5x5_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (is_finished()) return false;
    if (!in_bounds(x, y)) return false;
    if (board[x][y] != ' ') return false;
    if (symbol != 'X' && symbol != 'O') return false;

    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool TicTacToe5x5_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') return false;

    board[x][y] = ' ';
    --n_moves;
    return true;
}

unique_ptr<bgf::Board<char>> TicTacToe5x5_Board::clone() const {
    return make_unique<TicTacToe5x5_Board>(*this);
}

vector<bgf::Move<char>> TicTacToe5x5_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    if (is_finished()) return moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
    return moves;
}
int TicTacToe5x5_Board::count_sequences(char symbol) const {
    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    int count = 0;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            for (const auto& d : directions) {
                int end_row = row + 2 * d[0];
                int end_col = col + 2 * d[1];

                if (!in_bounds(end_row, end_col)) continue;

                if (board[row][col] == symbol &&
                    board[row + d[0]][col + d[1]] == symbol &&
                    board[end_row][end_col] == symbol) {
                    ++count;
                }
            }
        }
    }
    return count;
}

bool TicTacToe5x5_Board::is_win(const bgf::Player<char>& player) const {
    if (!is_finished()) return false;
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) > count_sequences(other);
}

bool TicTacToe5x5_Board::is_lose(const bgf::Player<char>& player) const {
    if (!is_finished()) return false;
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return count_sequences(me) < count_sequences(other);
}

bool TicTacToe5x5_Board::is_draw(const bgf::Player<char>&) const {
    if (!is_finished()) return false;
    return count_sequences('X') == count_sequences('O');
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
    display_message("24 moves in total. The player with more three-in-a-row sequences wins.");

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
    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0-4): ";

    int x, y;
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
