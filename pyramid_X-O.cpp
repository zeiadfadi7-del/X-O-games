#include "pyramid_X-O.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== pyramid_XO_Board ====================

pyramid_XO_Board::pyramid_XO_Board()
    : bgf::Board<char>(3, 5, BLANK) {
 }

 bool pyramid_XO_Board::is_pyramid_cell(int r, int c) {
    return r >= 0 && r < 3 && c >= (2 - r) && c <= (2 + r);
 } 

 bool pyramid_XO_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_pyramid_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
 }

 bool pyramid_XO_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_pyramid_cell(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
 }

 bool pyramid_XO_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Horizontal: row 1 has (1,1)-(1,2)-(1,3); row 2 has windows starting at c = 0, 1, 2
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) {
        return true;
    }
    for (int c = 0; c <= 2; ++c) {
        if (board[2][c] == s && board[2][c + 1] == s && board[2][c + 2] == s) {
            return true;
        }
    }

    // Vertical: center column (0,2)-(1,2)-(2,2)
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) {
        return true;
    }

    // Diagonals: down-left and down-right from apex (0,2)
    if ((board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][2] == s && board[1][3] == s && board[2][4] == s)) {
        return true;
    }

    return false;
 }

 bool pyramid_XO_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
 }

 std::unique_ptr<bgf::Board<char>> pyramid_XO_Board::clone() const {
    return std::make_unique<pyramid_XO_Board>(*this);
 }

 std::vector<bgf::Move<char>> pyramid_XO_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_pyramid_cell(i, j) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
 }

 std::vector<std::vector<char>> pyramid_XO_Board::get_display_matrix() const {
    std::vector<std::vector<char>> display(rows, std::vector<char>(columns, BLANK));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_pyramid_cell(r, c)) {
                display[r][c] = board[r][c];
            }
        }
    }
    return display;
}

// ==================== pyramid_XO_MinimaxPlayer ====================

pyramid_XO_MinimaxPlayer::pyramid_XO_MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
 }

 char pyramid_XO_MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
 }

 int pyramid_XO_MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
 }

 std::optional<bgf::Move<char>> pyramid_XO_MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== pyramid_XO_ConsoleUI ====================

pyramid_XO_ConsoleUI::pyramid_XO_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
 }

 std::array<std::shared_ptr<bgf::Player<char>>, 2> pyramid_XO_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<pyramid_XO_MinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
 }

 std::optional<bgf::Move<char>> pyramid_XO_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row x (0 to 2) and col y (0 to 4): ";

    while (!(std::cin >> x >> y) || !pyramid_XO_Board::is_pyramid_cell(x, y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid pyramid cell. Enter a valid row x and col y in the pyramid: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
 } 

 void pyramid_XO_ConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n";

    auto cell_at = [&](int r, int c) -> char {
        if (r >= 0 && r < static_cast<int>(matrix.size()) &&
            c >= 0 && c < static_cast<int>(matrix[r].size())) {
            char ch = matrix[r][c];
            return (ch == ' ' || ch == '\0') ? ' ' : ch;
        }
        return ' ';
    };
    std::cout << "    0   1   2   3   4\n";
    std::cout << "          +---+\n";
    std::cout << "0         | " << cell_at(0, 2) << " |\n";

    std::cout << "      +---+---+---+\n";
    std::cout << "1     | " << cell_at(1, 1) << " | " << cell_at(1, 2) << " | " << cell_at(1, 3) << " |\n";

    std::cout << "  +---+---+---+---+---+\n";
    std::cout << "2 | " << cell_at(2, 0) << " | " << cell_at(2, 1) << " | " << cell_at(2, 2)
              << " | " << cell_at(2, 3) << " | " << cell_at(2, 4) << " |\n";
    std::cout << "  +---+---+---+---+---+\n\n";
}