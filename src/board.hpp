#include "v2D.hpp"
#include "tile.hpp"

class board
{
private:
    v2D _BoardSize;

    tile **BoardSet;

public:
    int GetIndex(v2D at);

    void AddTile(v2D at, tile t);
    tile *GetTile(v2D at);
    v2D GetBoardSize();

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

board::board(v2D position)
{
    _BoardSize = position;
}

board::~board()
{
    free(this->BoardSet);
}
