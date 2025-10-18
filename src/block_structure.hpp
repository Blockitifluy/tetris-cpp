#include "keyvaluepair.hpp"
#include "tile.hpp"
#include "v2D.hpp"
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <string.h>

#ifndef BS_H
#define BS_H

#define BSMAXSIZE 1025
#define BSLINESIZE 256
#define BSWORDSIZE 128
#define BSDATASIZE 128

typedef enum { attribute, data, data_marker } bslinedef;

struct block_structure {
private:
  v2D ContainedSize;
  bool *TilesBoxes;

  static keyvaluepair ParseBlockAttribute(char *line, int len);
  static bslinedef OnLineComplete(char *b, bool *readingData, int len,
                                  block_structure *bs);
  void ChangePropetry(keyvaluepair *pair);

public:
  tile_color Color;
  v2D Position;
  char *Name;

  tile **ToTiles() {
    int area = ContainedSize.X * ContainedSize.Y;
    tile **tiles = static_cast<tile **>(
        malloc(sizeof(tile[ContainedSize.X][ContainedSize.Y])));

    for (int i = 0; i < area; i++) {
      bool filled = TilesBoxes[i];

      if (filled) {
        tile t = tile(Color);
        tiles[i] = &t;
      } else {
        tiles[i] = nullptr;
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
    TilesBoxes = static_cast<bool *>(realloc(TilesBoxes, sizeof(bool) * area));
  }

  v2D getSize() { return ContainedSize; }

  static block_structure LoadFromPath(char *path);
  static bslinedef GetLineType(char *line, int len);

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

  ~block_structure() { free(this->TilesBoxes); }
};

inline keyvaluepair block_structure::ParseBlockAttribute(char *line, int len) {
  bool preEqual = false;

  char *key = static_cast<char *>(malloc(sizeof(char) * BSWORDSIZE));
  int keyLen = 1;

  char *value = static_cast<char *>(malloc(sizeof(char) * BSWORDSIZE));
  int valueLen = 1;

  for (int i = 1; i < len - 1; i++) // loop excludes square brackets
  {
    char c = line[i];
    if (c == '=') {
      preEqual = true;
      continue;
    }

    if (!preEqual) {
      key[keyLen - 1] = c;
      keyLen++;
    } else {
      if (c == '"') {
        continue;
      }
      value[valueLen - 1] = c;
      valueLen++;
    }
  }

  key = static_cast<char *>(realloc(key, sizeof(char) * keyLen + 1));
  key[keyLen] = '\0';
  value = static_cast<char *>(realloc(value, sizeof(char) * valueLen + 1));
  value[valueLen] = '\0';

  keyvaluepair pair(key, value);

  return pair;
}

inline void block_structure::ChangePropetry(keyvaluepair *pair) {
  if (strcmp(pair->Key, "size") == 0) {
    const char *del = " ";
    char *firstS = strtok(pair->Value, del), *secondS = strtok(nullptr, del);
    int x = atoi(firstS), y = atoi(secondS);

    v2D size(x, y);
    Resize(size);
    return;
  }

  if (strcmp(pair->Key, "color") == 0) {
    const char *del = " , ";
    int value = atoi(pair->Value);

    Color = static_cast<tile_color>(value);
    return;
  }

  if (strcmp(pair->Key, "name") == 0) {
    Name = pair->Value;
    return;
  }
}

inline bslinedef block_structure::OnLineComplete(char *b, bool *readingData,
                                                 int len, block_structure *bs) {
  bslinedef linedef = GetLineType(b, len);

  switch (linedef) {
  case bslinedef::data_marker: {
    *readingData = true;
    break;
  }
  case bslinedef::attribute: {
    if (*readingData) {
      break;
    }

    keyvaluepair pair = ParseBlockAttribute(b, len);

    bs->ChangePropetry(&pair);

    break;
  }
  case bslinedef::data:
    break;
  default: {
    printf("Undefined line");
    exit(2);
    break;
  }
  }

  return linedef;
}

inline bslinedef block_structure::GetLineType(char *line, int len) {
  if (strcmp(line, "DATA:") == 0) {
    return bslinedef::data_marker;
  }

  int hasBrackets = line[0] == '[' && line[len - 1] == ']';
  if (hasBrackets) {
    return bslinedef::attribute;
  }

  return bslinedef::data;
}

inline block_structure block_structure::LoadFromPath(char *path) {
  using namespace std;

  ifstream f(path);

  if (!f.is_open()) {
    cerr << "Error opening file " << path << "\n";
    exit(1);
  }

  char b[BSMAXSIZE];
  f.read(b, BSMAXSIZE - 1);
  b[BSMAXSIZE - 1] = '\0'; // NULL TERMINATOR

  bool readingData = false;
  char lineBuffer[BSLINESIZE] = {0};
  int pos = 0, i = 0;

  bool *pRD = &readingData;

  block_structure bs;
  int tilePos = 0;

  // TODO - CLEAN
  while (b[pos] != '\0') {
    char c = b[pos];

    if (c != '\n') {
      lineBuffer[i] = c;

      bool isNumber = c == '0' || c == '1';
      if (isNumber && readingData) {
        bs.setFilled(tilePos, c == '1');
        tilePos++;
      }

      i++;
    } else {
      OnLineComplete(lineBuffer, pRD, i, &bs);
      fill_n(lineBuffer, BSLINESIZE, 0);
      i = 0;
    }

    pos++;
  }

  f.close();

  return bs;
}
#endif