#include "FourByFour_Game.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

// FourByFourBoard

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(SIZE, SIZE, BLANK) {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool FourByFourBoard::has_three_in_line(char sym) const {
    auto is_three = [sym](char a, char b, char c) {
        return a == sym && b == sym && c == sym;
    };
    for (int r = 0; r < SIZE; ++r) {
        if (is_three(board[r][0], board[r][1], board[r][2]) ||
            is_three(board[r][1], board[r][2], board[r][3])) {
            return true;
        }
    }
    for (int c = 0; c < SIZE; ++c) {
        if (is_three(board[0][c], board[1][c], board[2][c]) ||
            is_three(board[1][c], board[2][c], board[3][c])) {
            return true;
        }
    }
    if (is_three(board[0][0], board[1][1], board[2][2]) ||
        is_three(board[1][1], board[2][2], board[3][3]) ||
        is_three(board[0][1], board[1][2], board[2][3]) ||
        is_three(board[1][0], board[2][1], board[3][2])) {
        return true;
    }
    if (is_three(board[0][3], board[1][2], board[2][1]) ||
        is_three(board[1][2], board[2][1], board[3][0]) ||
        is_three(board[0][2], board[1][1], board[2][0]) ||
        is_three(board[1][3], board[2][2], board[3][1])) {
        return true;
    }

    return false;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }
    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) {
        return false;
    }
    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK) {
        return false;
    }
    int manhattan = std::abs(to_x - from_x) + std::abs(to_y - from_y);
    if (manhattan != 1) {
        return false;
    }

    board[to_x][to_y] = sym;
    board[from_x][from_y] = BLANK;
    ++n_moves;
    history.push_back({from_x, from_y, to_x, to_y, sym});
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    (void)move;
    if (history.empty()) {
        return false;
    }

    AppliedMove last = history.back();
    history.pop_back();

    board[last.from_x][last.from_y] = last.sym;
    board[last.to_x][last.to_y] = BLANK;
    --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves >= 100 && !has_three_in_line('X') && !has_three_in_line('O');
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    static constexpr std::array<std::pair<int, int>, 4> dirs = {{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    }};

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (board[r][c] != symbol) {
                continue;
            }
            for (const auto& [dr, dc] : dirs) {
                int nr = r + dr;
                int nc = c + dc;
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                    moves.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }
    return moves;
}

int FourByFourBoard::score_three_window(const std::array<char, 3>& window, char ai_sym, char opp_sym) const {
    int ai_count = 0;
    int opp_count = 0;

    for (char cell : window) {
        if (cell == ai_sym) ++ai_count;
        else if (cell == opp_sym) ++opp_count;
    }

    if (ai_count > 0 && opp_count > 0) {
        return 0;
    }

    if (ai_count == 3) return 10000;
    if (ai_count == 2) return 25;

    if (opp_count == 3) return -10000;
    if (opp_count == 2) return -25;

    return 0;
}

int FourByFourBoard::evaluate_position(char ai_sym, char opp_sym) const {
    int score = 0;

    // الصفوف
    for (int r = 0; r < SIZE; ++r) {
        score += score_three_window({board[r][0], board[r][1], board[r][2]}, ai_sym, opp_sym);
        score += score_three_window({board[r][1], board[r][2], board[r][3]}, ai_sym, opp_sym);
    }

    // الأعمدة
    for (int c = 0; c < SIZE; ++c) {
        score += score_three_window({board[0][c], board[1][c], board[2][c]}, ai_sym, opp_sym);
        score += score_three_window({board[1][c], board[2][c], board[3][c]}, ai_sym, opp_sym);
    }

    // الأقطار
    score += score_three_window({board[0][0], board[1][1], board[2][2]}, ai_sym, opp_sym);
    score += score_three_window({board[1][1], board[2][2], board[3][3]}, ai_sym, opp_sym);
    score += score_three_window({board[0][1], board[1][2], board[2][3]}, ai_sym, opp_sym);
    score += score_three_window({board[1][0], board[2][1], board[3][2]}, ai_sym, opp_sym);

    score += score_three_window({board[0][3], board[1][2], board[2][1]}, ai_sym, opp_sym);
    score += score_three_window({board[1][2], board[2][1], board[3][0]}, ai_sym, opp_sym);
    score += score_three_window({board[0][2], board[1][1], board[2][0]}, ai_sym, opp_sym);
    score += score_three_window({board[1][3], board[2][2], board[3][1]}, ai_sym, opp_sym);

    return score;
}

// FourByFourMinimaxPlayer

FourByFourMinimaxPlayer::FourByFourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourByFourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourByFourMinimaxPlayer::alphabeta(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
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
        const auto* fbf_board = dynamic_cast<const FourByFourBoard*>(&sim_board);
        if (fbf_board) {
            return fbf_board->evaluate_position(this->symbol, opponent_symbol());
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
        return (best == std::numeric_limits<int>::min()) ? 0 : best;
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
        return (best == std::numeric_limits<int>::max()) ? 0 : best;
    }
}

std::optional<bgf::Move<char>> FourByFourMinimaxPlayer::choose_move() {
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

//  FourByFourConsoleUI

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter FROM (x y) and TO (x y) [0 to 3]: ";

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four integers (from_x from_y to_x to_y): ";
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}