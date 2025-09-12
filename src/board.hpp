#include "v2D.hpp"
#include "block_structure.hpp"
#include "tile.hpp"

#ifndef BOARD_H
#define BOARD_H

#define TETRISBUFFERSIZE 1024
#define TETRISWIDTH 8
#define TETRISHEIGHT 10

class board
{
private:
	v2D _BoardSize;

	tile **BoardSet;

public:
	int GetIndex(v2D at);

	block_structure CreateStructure(v2D at, block_structure base)
	{
		block_structure bs(base);
		bs.Position = at;
		return bs;
	}

	tile *GetTile(v2D at);
	void AddTile(v2D at, tile t);

	v2D GetBoardSize();
	char *MakeTetrisBuffer();

	board()
	{
		_BoardSize = v2D(10, 10);
		BoardSet = static_cast<tile **>(malloc(sizeof(tile[10][10])));
	}

	board(v2D size);
	~board();
};

int board::GetIndex(v2D at)
{
	return at.X + (at.X * this->_BoardSize.Y);
}

tile *board::GetTile(v2D at)
{
	int i = GetIndex(at);
	auto t = BoardSet[i];

	return t;
}

void board::AddTile(v2D at, tile t)
{
	int i = GetIndex(at);
	BoardSet[i] = &t;
}

v2D board::GetBoardSize()
{
	return this->_BoardSize;
}

char *board::MakeTetrisBuffer()
{
	char *b = static_cast<char *>(malloc(sizeof(char) * TETRISBUFFERSIZE));
	int i = 0;

	for (int y = 0; y < TETRISHEIGHT + 1; y++)
	{
		for (int x = 0; x < TETRISWIDTH * 2 + 2; x++)
		{
			bool xInBorder = x == 0 || x == TETRISWIDTH * 2 + 1;
			if (xInBorder)
			{
				b[i] = '|';
				i++;
				continue;
			}

			if (y == TETRISHEIGHT)
			{
				b[i] = '-';
				i++;
				continue;
			}

			b[i] = ' ';
			i++;
		}
		b[i] = '\n';
		i++;
	}
	b[i] = '\0';

	return b;
}

board::board(v2D position)
{
	_BoardSize = position;
}

board::~board()
{
	free(this->BoardSet);
}

#endif