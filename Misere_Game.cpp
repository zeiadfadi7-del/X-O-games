#include"Misere_Game.h"
#include<iostream>
#include<limits>
MisereBoard::MisereBoard() :bgf::Board<char>(3, 3, BLANK) {}
bool MisereBoard::update_board(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	char symbol = move.get_symbol();
	if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != BLANK)
	{
		
		return false;
	}
	board[x][y] = symbol;
	n_moves++;
	return true;
}
bool MisereBoard::undo_move(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] == BLANK)
	{
		return false;
	}
	board[x][y] = BLANK;
	n_moves--;
	return true;
}
bool has_three_in_a_row(const std::vector<std::vector<char>>& board, char sym)
{
	for (int i = 0; i < 3; i++)
	{
		if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
			return true;
	}
	for (int j = 0; j < 3; j++)
	{
		if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym)
		return true;
	}
	if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
	{
		return true;
	}
	
	if (board[2][0] == sym && board[1][1] == sym && board[0][2] == sym)
	{
		return true;
	}
	return false;
}
bool MisereBoard::is_lose(const bgf::Player<char>& player)const
{
	return has_three_in_a_row(board, player.get_symbol());
}
bool MisereBoard::is_win(const bgf::Player<char>& player)const
{
	char opponent_sym;
	if (player.get_symbol() == 'X') opponent_sym = 'O';
	else opponent_sym = 'X';
	return has_three_in_a_row(board, opponent_sym);
}
bool MisereBoard::is_draw(const bgf::Player<char>& player)const
{
	if (n_moves == 9 && !is_win(player) && !is_lose(player)) return true;
	return false;
}
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const
{
	return std::make_unique<MisereBoard>(*this);
}
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
	std::vector<bgf::Move<char>> moves;
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (board[i][j] == BLANK)
			{
				moves.push_back(bgf::Move<char>(i, j, symbol));
			}
		}
	}
	return moves;
}
MisereConsoleUI::MisereConsoleUI():bgf::ConsoleUI<char>(3){}
std::array < std::shared_ptr < bgf::Player<char>>, 2> MisereConsoleUI::setup_players()
{
	std::string name1=prompt_player_name("player X");
	bgf::PlayerType type1 = prompt_player_type("player X");
	std::shared_ptr<bgf::Player<char>> p1;
	if (type1 == bgf::PlayerType::HUMAN)
	{
		p1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
	}
	else
	{
		p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
	}
	std::string name2=prompt_player_name("player O");
	bgf::PlayerType type2 = prompt_player_type("player O");
	std::shared_ptr<bgf::Player<char>> p2;
	if (type2 == bgf::PlayerType::HUMAN)
	{
		p2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
	}
	else
	{
		p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
	}
	return{ p1,p2 };
}
std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player)
{
	int x, y;
	std::cout << player.get_name()<<" ";
	std::cout << player.get_symbol() << "\n";
	std::cout << "enter x and y , numbers must be between 0and 2\n";
	while (!(std::cin >> x >> y) || x < 0 || x>2 || y < 0 || y>2)
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "invalid input ,numbers must be between 0and 2\n";
	}
	return bgf::Move<char>(x, y, player.get_symbol());
}