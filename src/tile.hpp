#ifndef TILE_H
#define TILE_H

typedef enum
{
    DOLLAR,
    HASHTAG,
    PERCENT
} tile_color;

struct tile
{
public:
    tile_color Color;

    tile(tile_color color)
    {
        Color = color;
    }

    tile()
    {
        Color = tile_color::DOLLAR;
    }
};

#endif