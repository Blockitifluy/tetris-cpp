#include "../v2D.cpp"
#include "block_structure.cpp"
#include "tile.cpp"
#include <cstdlib>
#include <cstring>

#ifndef BOARD_H
#define BOARD_H

#define TETRISBUFFERSIZE 1024
#define TETRISWIDTH 8
#define TETRISHEIGHT 10

typedef struct {
  char b[1024];
} tetris_buffer;

class board {
private:
  v2D _BoardSize;

  tile **BoardSet;

public:
  int GetIndex(v2D at);

  void AddStructure(v2D at, block_structure bstruct) {
    v2D size = bstruct.getSize();
    int area = size.X * size.Y;

    tile **tiles = bstruct.ToTiles();

    for (int i = 0; i < area; i++) {
      tile *t = tiles[i];
      if (t == nullptr) {
        continue;
      }

      int j = (i % size.X) + (i / size.X) + at.X + (at.Y * _BoardSize.X);

      printf("j: %i\n", j);

      AddTile(j, *t); // TODO - POSITION CORRECTLY
    }

    free(tiles);
  }

  tile *GetTile(v2D at);
  void AddTile(v2D at, tile t);
  void AddTile(int i, tile t);

  v2D GetBoardSize();
  void MakeTetrisBuffer(char b[TETRISBUFFERSIZE]);

  static char ColorToChar(tile_color t_color) {
    char c = '?';

    switch (t_color) {
    case tile_color::DOLLAR:
      c = '$';
    case tile_color::HASHTAG:
      c = '#';
    case tile_color::PERCENT:
      c = '%';
    }

    printf("%i\n", t_color);

    return c;
  }

  board() {
    _BoardSize = v2D(TETRISWIDTH, TETRISHEIGHT);
    BoardSet = static_cast<tile **>(
        calloc(TETRISWIDTH * TETRISHEIGHT, sizeof(tile *)));
  }

  ~board();
};

inline int board::GetIndex(v2D at) {
  return at.X + (at.Y * this->_BoardSize.X);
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

inline void board::AddTile(int i, tile t) { BoardSet[i] = &t; }

inline v2D board::GetBoardSize() { return this->_BoardSize; }

inline void board::MakeTetrisBuffer(char b[TETRISBUFFERSIZE]) {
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

      if ((x - 2) % 2 == 0) {
        b[i] = ' ';
        i++;
        continue;
      }

      // Inside tetris board
      v2D at = v2D((x - 1) / 2, y);
      tile *t = GetTile(at);

      if (t == nullptr) {
        b[i] = ' ';
        i++;
        continue;
      }

      char c = board::ColorToChar(t->Color);

      b[i] = c;
      i++;
    }
    b[i] = '\n';
    i++;
  }
  b[i] = '\0';
}

inline board::~board() { free(this->BoardSet); }

#endif