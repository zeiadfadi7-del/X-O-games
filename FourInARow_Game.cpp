#include "FourInARow_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(ROWS, COLS, BLANK) {
}

int FourInARowBoard::find_available_row(int col) const {
    if (col < 0 || col >= COLS) {
        return -1;
    }
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInARowBoard::has_four_from(int r, int c, int dr, int dc, char sym) const {
    int end_r = r + 3 * dr;
    int end_c = c + 3 * dc;
    if (!in_bounds(end_r, end_c)) {
        return false;
    }

    for (int k = 0; k < 4; ++k) {
        if (board[r + k * dr][c + k * dc] != sym) {
            return false;
        }
    }
    return true;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    int row = find_available_row(col);
    if (row == -1) {
        return false;
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= COLS) {
        return false;
    }
    for (int r = 0; r < ROWS; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    static constexpr std::array<std::pair<int, int>, 4> directions = {{
        {0, 1}, 
        {1, 0},   
        {1, 1},  
        {1, -1}   
    }};

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (board[r][c] != sym) {
                continue;
            }
            for (const auto& [dr, dc] : directions) {
                if (has_four_from(r, c, dr, dc, sym)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == ROWS * COLS && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(COLS);
    static constexpr std::array<int, COLS> col_order = {3, 2, 4, 1, 5, 0, 6};

    for (int col : col_order) {
        int row = find_available_row(col);
        if (row != -1) {
            moves.emplace_back(row, col, symbol);
        }
    }
    return moves;
}

int FourInARowBoard::score_window(const std::array<char, 4>& window, char ai_sym, char opp_sym) const {
    int ai_count = 0;
    int opp_count = 0;
    int blank_count = 0;

    for (char cell : window) {
        if (cell == ai_sym) ++ai_count;
        else if (cell == opp_sym) ++opp_count;
        else ++blank_count;
    }

    if (ai_count > 0 && opp_count > 0) {
        return 0;
    }

    if (ai_count == 4) return 10000;
    if (ai_count == 3 && blank_count == 1) return 120;
    if (ai_count == 2 && blank_count == 2) return 15;

    if (opp_count == 4) return -10000;
    if (opp_count == 3 && blank_count == 1) return -140;
    if (opp_count == 2 && blank_count == 2) return -15;

    return 0;
}

int FourInARowBoard::evaluate_position(char ai_sym, char opp_sym) const {
    int score = 0;
    int center_col = COLS / 2;
    int center_ai = 0;
    for (int r = 0; r < ROWS; ++r) {
        if (board[r][center_col] == ai_sym) {
            ++center_ai;
        }
    }
    score += center_ai * 12;
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c <= COLS - 4; ++c) {
            std::array<char, 4> win = {board[r][c], board[r][c + 1], board[r][c + 2], board[r][c + 3]};
            score += score_window(win, ai_sym, opp_sym);
        }
    }
    for (int c = 0; c < COLS; ++c) {
        for (int r = 0; r <= ROWS - 4; ++r) {
            std::array<char, 4> win = {board[r][c], board[r + 1][c], board[r + 2][c], board[r + 3][c]};
            score += score_window(win, ai_sym, opp_sym);
        }
    }
    for (int r = 0; r <= ROWS - 4; ++r) {
        for (int c = 0; c <= COLS - 4; ++c) {
            std::array<char, 4> win = {
                board[r][c], board[r + 1][c + 1], board[r + 2][c + 2], board[r + 3][c + 3]
            };
            score += score_window(win, ai_sym, opp_sym);
        }
    }
    for (int r = 0; r <= ROWS - 4; ++r) {
        for (int c = 3; c < COLS; ++c) {
            std::array<char, 4> win = {
                board[r][c], board[r + 1][c - 1], board[r + 2][c - 2], board[r + 3][c - 3]
            };
            score += score_window(win, ai_sym, opp_sym);
        }
    }

    return score;
}

//  FourInARowMinimaxPlayer

FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourInARowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourInARowMinimaxPlayer::alphabeta(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) {
        return 100000 - depth;
    }
    if (sim_board.is_win(opp_probe)) {
        return -100000 + depth;
    }
    if (sim_board.is_draw(self_probe)) {
        return 0;
    }

    if (depth >= MAX_DEPTH) {
        const auto* fir_board = dynamic_cast<const FourInARowBoard*>(&sim_board);
        if (fir_board) {
            return fir_board->evaluate_position(this->symbol, opponent_symbol());
        }
        return 0;
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int val = alphabeta(sim_board, depth + 1, alpha, beta, false);
            sim_board.undo_move(move);

            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int val = alphabeta(sim_board, depth + 1, alpha, beta, true);
            sim_board.undo_move(move);

            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FourInARowMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = candidates.front();

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = alphabeta(*sim_board, 0, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

//  FourInARowConsoleUI 

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
void FourInARowConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    int r_count = static_cast<int>(matrix.size());
    int c_count = static_cast<int>(matrix[0].size());
    int slot_width = cell_width + 3;
    std::cout << "\n    ";
    for (int j = 0; j < c_count; ++j) {
        int left_pad = (slot_width - 1) / 2;
        int right_pad = (slot_width - 1) - left_pad;
        std::cout << std::string(left_pad, ' ') << j << std::string(right_pad, ' ');
    }
    std::cout << "\n    " << std::string(slot_width * c_count, '-') << "\n";
    for (int i = 0; i < r_count; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < c_count; ++j) {
            std::cout << " " << std::setw(cell_width) << matrix[i][j] << " |";
        }
        std::cout << "\n    " << std::string(slot_width * c_count, '-') << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourInARowMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a column number between 0 and 6: ";
    }
    

    return bgf::Move<char>(0, col, player.get_symbol());
}