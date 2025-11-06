#include "../v2D.cpp"
#include "tile.cpp"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <tuple>

#ifndef BS_H
#define BS_H

#define BSMAXSIZE 1024
#define BSLINESIZE 256
#define BSWORDSIZE 128
#define BSDATASIZE 128

struct block_structure {
private:
  v2D ContainedSize;
  bool *TilesBoxes;
  bool resized = false;

public:
  tile Color;
  v2D Position;
  char *Name;

  tile *ToTiles() {
    int area = ContainedSize.X * ContainedSize.Y;
    tile *tiles = static_cast<tile *>(
        malloc(sizeof(tile[ContainedSize.X][ContainedSize.Y])));

    for (int i = 0; i < area; i++) {
      bool filled = TilesBoxes[i];

      if (filled) {
        tile t = tile(Color);
        tiles[i] = t;
      } else {
        tiles[i] = tile(tile_color::NONE);
      }
    }

    return tiles;
  }

  v2D GetContainedSize() { return this->ContainedSize; }

  void setFilled(int i, bool full) { TilesBoxes[i] = full; }

  bool getFilled(int i) { return TilesBoxes[i]; }

  void Resize(v2D to) {
    int area = to.X * to.Y;
    ContainedSize = to;
    resized = true;
    TilesBoxes = static_cast<bool *>(realloc(TilesBoxes, sizeof(bool) * area));
  }

  v2D getSize() { return ContainedSize; }

  static block_structure *LoadFromPath(char *path);

  block_structure(v2D size, bool *tileBoxes, char *name) {
    ContainedSize = size;
    TilesBoxes = tileBoxes;

    strcpy(Name, name);
  }

  block_structure() {
    ContainedSize = v2D(1, 1);
    TilesBoxes = static_cast<bool *>(malloc(sizeof(bool)));

    char s[] = "structure";
    Name = s;
  }

  ~block_structure() {
    if (!resized) {
      free(this->TilesBoxes);
    }
  }
};

inline std::tuple<char *, char *> PairAttribute(char *s, int pos, size_t size) {
  char *sb0 = static_cast<char *>(calloc(size, sizeof(char))),
       *sb1 = static_cast<char *>(calloc(size, sizeof(char)));

  bool swap = false;
  int i = 0;
  int x = 0;

  while (s[x] != '\0') {
    char c = s[x];
    if (x == pos) {
      sb0[i] = '\0';
      swap = true;
      x++;
      i = 0;
      continue;
    }

    if (c == '[' || c == ']' || c == '"') {
      x++;
      continue;
    }

    if (swap) {
      sb1[i] = c;
      i++;
    } else {
      sb0[i] = c;
      i++;
    }
    x++;
  }

  sb1[i] = '\0';

  return std::tuple<char *, char *>(sb0, sb1);
}

inline void SetBSProp(block_structure *bs, char *key, char *v) {
  if (strcmp(key, "name") == 0) {
    int l = strlen(key) + 2;
    auto name = strndup(v, l);
    free(v);
    bs->Name = name;
    return;
  }

  if (strcmp(key, "color") == 0) {
    tile_color color = static_cast<tile_color>(atoi(v));
    free(v);
    bs->Color = color;
    return;
  }

  if (strcmp(key, "size") == 0) {
    char *xS = strtok(v, " "), *yS = strtok(nullptr, " ");

    int x = atoi(xS), y = atoi(yS);

    bs->Resize(v2D(x, y));
    free(v);
  }
}

inline block_structure *block_structure::LoadFromPath(char *path) {
  using namespace std;

  ifstream f(path);

  if (!f.is_open()) {
    cerr << "Error opening file " << path << "\n";
    exit(1);
  }

  char b[BSMAXSIZE];
  f.read(b, BSMAXSIZE - 1);
  b[BSMAXSIZE - 1] = '\0'; // NULL TERMINATOR

  char lineBuffer[BSLINESIZE] = {0};

  int cursor = 0, i = 0, equalPos = 0;
  block_structure bs, *pBs = &bs;

  // Attribute Parsing
  while (b[cursor] != '\0') {
    char c = b[cursor];
    cursor++;
    if (c != '\n') {
      lineBuffer[i] = c;
      if (c == '=') {
        equalPos = i;
      }
      i++;
      continue;
    }

    lineBuffer[i] = '\0';
    i = 0;

    if (strcmp(lineBuffer, "DATA:") == 0) {
      break;
    }

    tuple<char *, char *> pair = PairAttribute(lineBuffer, equalPos, 32);
    char *key = get<0>(pair), *valueStr = get<1>(pair);

    SetBSProp(pBs, key, valueStr);

    fill_n(lineBuffer, sizeof(char) * BSLINESIZE, 0);

    free(key);
  }

  // Block Parsing
  int area = bs.ContainedSize.X * bs.ContainedSize.Y;
  i = 0;
  while (b[cursor] != '\0' && area > i) {
    char c = b[cursor];
    if (c != '0' && c != '1') {
      cursor++;
      continue;
    }

    bool full = c == '1';
    bs.setFilled(i, full);

    cursor++;
    i++;
  }

  f.close();
  return pBs;
}
#endif