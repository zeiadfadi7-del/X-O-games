#include "Diamond_Game.h"
#include <cmath>
#include <limits>
#include <iostream>
#include <string>

bool DiamondBoard::is_inside_diamond(int x, int y) const
{
    if (in_bounds(x, y) && std::abs(x - 3) + std::abs(y - 3) <= 3) return true;
    return false;
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, BLOCKED)
{
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (is_inside_diamond(i, j))
            {
                board[i][j] = BLANK;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!is_inside_diamond(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!is_inside_diamond(x, y) || board[x][y] == BLANK)
    {
        return false;
    }
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    if (n_moves == 25 && !is_win(player)) return true;
    return false;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (is_inside_diamond(i, j) && board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    char sym = player.get_symbol();

    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    bool has_3[4] = { false };
    bool has_4[4] = { false };

    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            for (int d = 0; d < 4; d++)
            {
                int count = 0;
                for (int k = 0; k < 4; k++)
                {
                    int nx = i + k * dx[d];
                    int ny = j + k * dy[d];

                    if (is_inside_diamond(nx, ny) && board[nx][ny] == sym)
                    {
                        count++;
                    }
                    else
                    {
                        break;
                    }
                }

                if (count >= 3)
                {
                    has_3[d] = true;
                }
                if (count == 4)
                {
                    has_4[d] = true;
                }
            }
        }
    }

    for (int d3 = 0; d3 < 4; d3++)
    {
        for (int d4 = 0; d4 < 4; d4++)
        {
            if (has_3[d3] && has_4[d4] && d3 != d4)
            {
                return true;
            }
        }
    }

    return false;
}

DiamondConsoleUI::DiamondConsoleUI()
{
    std::cout << "=== Diamond Tic-Tac-Toe (25 Cells) ===\n";
    std::cout << "Win by forming a line of 3 and a line of 4 in different directions!\n\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    std::string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type(name1);

    std::string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type(name2);

    std::shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::HUMAN)
    {
        p1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }
    else
    {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::HUMAN)
    {
        p2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }
    else
    {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }

    return { p1, p2 };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-6): ";

    if (!(std::cin >> x >> y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input! Please enter two numbers.\n";
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const
{
    auto print_border = [](int d) {
        int cells = 7 - 2 * d;
        std::cout << std::string(3 + d * 4, ' ');
        for (int c = 0; c < cells; c++)
        {
            std::cout << "+---";
        }
        std::cout << "+\n";
        };

    std::cout << "\n     0   1   2   3   4   5   6\n";
    print_border(3);

    for (int i = 0; i < 7; i++)
    {
        int dist = std::abs(i - 3);
        int start_j = dist;
        int end_j = 6 - dist;

        std::cout << " " << i << " " << std::string(dist * 4, ' ');
        for (int j = start_j; j <= end_j; j++)
        {
            std::cout << "| " << matrix[i][j] << " ";
        }
        std::cout << "|\n";

        if (i < 6)
        {
            int next_dist = std::abs((i + 1) - 3);
            print_border(dist < next_dist ? dist : next_dist);
        }
    }

    print_border(3);
    std::cout << "\n";
}