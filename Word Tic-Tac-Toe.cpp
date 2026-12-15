#include "Word_TicTacToe.h"

#include <algorithm>
#include <cctype>
#include <fstream>

using namespace std;

Word_Board::Word_Board() : bgf::Board<char>(3, 3, ' ') {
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
        for (char c : word)
            if (isalpha(static_cast<unsigned char>(c)))
                clean_word += static_cast<char>(toupper(static_cast<unsigned char>(c)));
        if (clean_word.length() == 3) dictionary.push_back(clean_word);
    }
    file.close();
}

bool Word_Board::is_word(const string& s) const {
    return find(dictionary.begin(), dictionary.end(), s) != dictionary.end();
}

bool Word_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    unsigned char raw = static_cast<unsigned char>(move.get_symbol());

    if (!isalpha(raw)) return false;
    char symbol = static_cast<char>(toupper(raw));

    if (in_bounds(x, y) && board[x][y] == ' ') {
        board[x][y] = symbol;
        n_moves++;
        return true;
    }
    return false;
}

bool Word_Board::undo_move(const bgf::Move<char>& move) {
    if (!in_bounds(move.get_x(), move.get_y())) return false;
    if (board[move.get_x()][move.get_y()] == ' ') return false;
    board[move.get_x()][move.get_y()] = ' ';
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> Word_Board::clone() const {
    return make_unique<Word_Board>(*this);
}

vector<bgf::Move<char>> Word_Board::get_valid_moves(char) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == ' ')
                for (char c = 'A'; c <= 'Z'; ++c)
                    moves.emplace_back(i, j, c);
    return moves;
}

bool Word_Board::is_win(const bgf::Player<char>&) const {
    string s;

    for (int i = 0; i < rows; i++) {
        s = "";
        for (int j = 0; j < columns; j++) s += board[i][j];
        if (is_word(s)) return true;
    }
    for (int i = 0; i < columns; i++) {
        s = "";
        for (int j = 0; j < rows; j++) s += board[j][i];
        if (is_word(s)) return true;
    }

    s = ""; s += board[0][0]; s += board[1][1]; s += board[2][2];
    if (is_word(s)) return true;

    s = ""; s += board[0][2]; s += board[1][1]; s += board[2][0];
    if (is_word(s)) return true;

    return false;
}

bool Word_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

Word_TicTacToe_UI::Word_TicTacToe_UI(int width) : bgf::ConsoleUI<char>(width) {}

shared_ptr<bgf::Player<char>> Word_TicTacToe_UI::create_player(const string& name, char id,
                                                               bgf::PlayerType type) {
    if (type == bgf::PlayerType::HUMAN)
        return make_shared<bgf::Player<char>>(name, id, type);

    if (type == bgf::PlayerType::AI)
        display_message("Smart AI is not available for this game yet, using Random Computer.");

    return make_shared<bgf::RandomPlayer<char>>(name, id);
}

array<shared_ptr<bgf::Player<char>>, 2> Word_TicTacToe_UI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    const char ids[2] = { '1', '2' };

    for (int i = 0; i < 2; ++i) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        players[i] = create_player(name, ids[i], type);
    }
    return players;
}

optional<bgf::Move<char>> Word_TicTacToe_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char c;
    cout << "\n" << player.get_name() << " (Enter row col char): ";
    if (!(cin >> x >> y >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(x, y, static_cast<char>(toupper(static_cast<unsigned char>(c))));
}
