#ifndef TILE_H
#define TILE_H

typedef enum : unsigned short int { NONE, DOLLAR, HASHTAG, PERCENT } tile_color;

struct tile {
public:
  tile_color Color = NONE;

  tile(tile_color color) { Color = color; }

  tile() { Color = tile_color::NONE; }
};

#endif