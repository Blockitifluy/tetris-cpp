#include "block_structure.hpp"
#include "tile.hpp"
#include "v2D.hpp"
#include <cstdlib>
#include <cstring>

#ifndef BOARD_H
#define BOARD_H

#define TETRISBUFFERSIZE 1024
#define TETRISWIDTH 8
#define TETRISHEIGHT 10

class board {
private:
  v2D _BoardSize;

  tile **BoardSet;

public:
  int GetIndex(v2D at);

  block_structure CreateStructure(v2D at, block_structure base) {
    block_structure bs(base);
    bs.Position = at;
    return bs;
  }

  void AddStructure(v2D at, block_structure bstruct) {
    v2D size = bstruct.getSize();
    int area = size.X * size.Y;

    tile **tiles = bstruct.ToTiles();

    std::cout << area << "\n";

    for (int i = 0; i < area; i++) {
      tile *t = tiles[i];
      std::cout << "here\n";
      if (t == nullptr) {
        continue;
      }

      v2D pos = v2D(i % size.X + at.X, i / size.X + at.Y);
      AddTile(at, *t);
    }

    free(tiles);
  }

  tile *GetTile(v2D at);
  void AddTile(v2D at, tile t);

  v2D GetBoardSize();
  char *MakeTetrisBuffer();

  board() {
    _BoardSize = v2D(10, 10);
    BoardSet = static_cast<tile **>(malloc(sizeof(tile[10][10])));
  }

  board(v2D size);
  ~board();
};

inline int board::GetIndex(v2D at) {
  return at.X + (at.X * this->_BoardSize.Y);
}

inline tile *board::GetTile(v2D at) {
  int i = GetIndex(at);
  auto t = BoardSet[i];

  return t;
}

inline void board::AddTile(v2D at, tile t) {
  int i = GetIndex(at);
  BoardSet[i] = &t;
}

inline v2D board::GetBoardSize() { return this->_BoardSize; }

inline char *board::MakeTetrisBuffer() {
  char *b = static_cast<char *>(malloc(sizeof(char) * TETRISBUFFERSIZE));
  int i = 0;

  for (int y = 0; y < TETRISHEIGHT + 1; y++) {
    for (int x = 0; x < TETRISWIDTH * 2 + 2; x++) {
      bool xInBorder = x == 0 || x == TETRISWIDTH * 2 + 1;
      if (xInBorder) {
        b[i] = '|';
        i++;
        continue;
      }

      if (y == TETRISHEIGHT) {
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

inline board::board(v2D position) { _BoardSize = position; }

inline board::~board() { free(this->BoardSet); }

#endif