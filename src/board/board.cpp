#include "../v2D.cpp"
#include "block_structure.cpp"
#include "tile.cpp"
#include <cstdio>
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
  tile Bitmap[TETRISBUFFERSIZE];

public:
  int GetIndex(v2D at) { return at.X * _BoardSize.Y + at.Y; }

  void AddStructure(v2D at, block_structure bstruct) {
    v2D size = bstruct.getSize();
    int area = size.X * size.Y;

    tile *tiles = bstruct.ToTiles();

    for (int i = 0; i < area; i++) {
      tile t = tiles[i];

      int globalX = (i % size.X) + at.X, globalY = (i / size.Y) + at.Y;

      int n = globalX + (globalY * _BoardSize.X);

      SetTile(t.Color, n); // TODO - POSITION CORRECTLY
    }

    free(tiles);
  }

  void SetTile(tile_color tileColor, int n) {
    tile t = tile(tileColor);
    Bitmap[n] = t;
  }

  tile_color GetTile(int n) { return Bitmap[n].Color; }

  v2D GetBoardSize() { return _BoardSize; }

  void MakeTetrisBuffer(char b[TETRISBUFFERSIZE]);

  static char ColorToChar(tile_color t_color) {
    char c = '?';

    switch (t_color) {
    case NONE:
      c = ' ';
      break;
    case DOLLAR:
      c = '$';
      break;
    case HASHTAG:
      c = '#';
      break;
    case PERCENT:
      c = '%';
      break;
    }

    return c;
  }

  board() { _BoardSize = v2D(TETRISWIDTH, TETRISHEIGHT); }
};

inline void board::MakeTetrisBuffer(char b[TETRISBUFFERSIZE]) {
  int i = 0, j = 0;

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
      tile_color t = GetTile(j);

      char c = board::ColorToChar(t);
      // printf("j = %i c = %c\n", j, c);

      b[i] = c;
      i++;
      j++;
    }
    b[i++] = '\n';
  }
  b[i] = '\0';
}

#endif