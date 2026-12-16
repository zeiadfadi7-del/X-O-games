#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

// SUSBoard

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

int SUSBoard::count_sus_involving(int x, int y) const
{
    int count = 0;

    auto is_sus = [](char a, char b, char c)
    {
        return a == 'S' && b == 'U' && c == 'S';
    };
    if (is_sus(board[x][0], board[x][1], board[x][2]))
    {
        ++count;
    }
    if (is_sus(board[0][y], board[1][y], board[2][y]))
    {
        ++count;
    }
    if (x == y && is_sus(board[0][0], board[1][1], board[2][2]))
    {
        ++count;
    }
    if (x + y == 2 && is_sus(board[0][2], board[1][1], board[2][0]))
    {
        ++count;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    if (sym != 'S' && sym != 'U')
    {
        return false;
    }

    int before = count_sus_involving(x, y);
    board[x][y] = sym;
    ++n_moves;
    int after = count_sus_involving(x, y);

    int gained = after - before;
    if (gained > 0)
    {
        if (sym == 'S')
        {
            score_S += gained;
        }
        else if (sym == 'U')
        {
            score_U += gained;
        }
    }

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    char sym = board[x][y];
    int before = count_sus_involving(x, y);

    board[x][y] = BLANK;
    --n_moves;

    int after = count_sus_involving(x, y);
    int lost = before - after;
    if (lost > 0)
    {
        if (sym == 'S')
        {
            score_S -= lost;
        }
        else if (sym == 'U')
        {
            score_U -= lost;
        }
    }

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
    {
        return false;
    }

    if (player.get_symbol() == 'S')
    {
        return score_S > score_U;
    }
    if (player.get_symbol() == 'U')
    {
        return score_U > score_S;
    }
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char> &player) const
{
    (void)player;
    return n_moves == 9 && score_S == score_U;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const
{
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// SUSMinimaxPlayer

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char SUSMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::evaluate_board(const SUSBoard &board_state) const
{
    int diff = (this->symbol == 'S')
                   ? (board_state.get_score_S() - board_state.get_score_U())
                   : (board_state.get_score_U() - board_state.get_score_S());
    return diff * 100;
}

int SUSMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
{
    if (sim_board.get_n_moves() == 9)
    {
        const auto *sus_ptr = dynamic_cast<const SUSBoard *>(&sim_board);
        if (sus_ptr)
        {
            return evaluate_board(*sus_ptr);
        }
        return 0;
    }

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false) - depth;
            sim_board.undo_move(move);
            best_score = std::max(best_score, score);
        }
        return (best_score == std::numeric_limits<int>::min()) ? 0 : best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true) + depth;
            sim_board.undo_move(move);
            best_score = std::min(best_score, score);
        }
        return (best_score == std::numeric_limits<int>::max()) ? 0 : best_score;
    }
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move()
{
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// SUSConsoleUI

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')};
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}