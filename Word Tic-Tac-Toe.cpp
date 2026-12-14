#include "Word_TicTacToe.h"
#include <fstream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

Word_Board::Word_Board() : Board<char>(3, 3) {
    n_moves = 0;
    load_dictionary();
}

void Word_Board::load_dictionary() {
    ifstream file;

    file.open("dic.txt");
    if (!file.is_open()) file.open("../dic.txt");
    if (!file.is_open()) file.open("../../dic.txt");
    if (!file.is_open()) file.open("Source Files/dic.txt");

    if (!file.is_open()) {
        cout << "\n[Note] Using internal dictionary for robustness...\n";
        vector<string> backup_words = {
            "CAT", "DOG", "ANT", "BAT", "MAN", "WIN", "TOP", "FOX", "CAR", "BUS",
            "PEN", "BOX", "SKY", "SUN", "MOON", "HAT", "RED", "EYE", "EAR", "ARM",
            "TOY", "BOY", "EGG", "COW", "ART", "BED", "RUN", "SIT", "EAT", "HOT",
            "ICE", "SEA", "KEY", "MAP", "OIL", "CUP", "CAP", "BAG", "DAD", "MOM",
            "XYO", "ABC"
        };
        for (const string& w : backup_words) dictionary.push_back(w);
        return;
    }

    string word;
    while (file >> word) {
        string clean_word = "";
        for (char c : word) if (isalpha(c)) clean_word += toupper(c);
        if (clean_word.length() == 3) dictionary.push_back(clean_word);
    }
    file.close();
}

bool Word_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char symbol = toupper(move->get_symbol());

    if (x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] == 0) {
        board[x][y] = symbol;
        n_moves++;
        return true;
    }
    return false;
}

bool Word_Board::is_win(Player<char>* player) {
    auto check = [&](string s) {
        return std::find(dictionary.begin(), dictionary.end(), s) != dictionary.end();
        };

    string s;
    // Rows
    for (int i = 0; i < rows; i++) {
        s = ""; for (int j = 0; j < columns; j++) s += (board[i][j] == 0 ? ' ' : board[i][j]);
        if (check(s)) return true;
    }
    // Columns
    for (int i = 0; i < columns; i++) {
        s = ""; for (int j = 0; j < rows; j++) s += (board[j][i] == 0 ? ' ' : board[j][i]);
        if (check(s)) return true;
    }
    // Diagonals
    s = ""; s += (board[0][0] == 0 ? ' ' : board[0][0]); s += (board[1][1] == 0 ? ' ' : board[1][1]); s += (board[2][2] == 0 ? ' ' : board[2][2]);
    if (check(s)) return true;

    s = ""; s += (board[0][2] == 0 ? ' ' : board[0][2]); s += (board[1][1] == 0 ? ' ' : board[1][1]); s += (board[2][0] == 0 ? ' ' : board[2][0]);
    if (check(s)) return true;

    return false;
}

bool Word_Board::is_lose(Player<char>* player) { return false; }
bool Word_Board::is_draw(Player<char>* player) { return (n_moves == 9 && !is_win(player)); }
bool Word_Board::game_is_over(Player<char>* player) { return is_win(player) || is_draw(player); }
void Word_Board::display_board() {}

// UI

Word_TicTacToe_UI::Word_TicTacToe_UI(int width) : UI<char>(width) {}

Move<char>* Word_TicTacToe_UI::get_move(Player<char>* player) {
    if (player->get_type() == PlayerType::COMPUTER) {
        int x = rand() % 3;
        int y = rand() % 3;
        char c = 'A' + (rand() % 26);
        return new Move<char>(x, y, c);
    }

    int x, y;
    char c;
    cout << "\n" << player->get_name() << " (Enter row col char): ";
    cin >> x >> y >> c;
    return new Move<char>(x, y, toupper(c));
}
