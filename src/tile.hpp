#ifndef TILE_H

#define TILE_H
struct tile
{
public:
    int Color;

    tile(int color)
    {
        Color = color;
    }

    tile()
    {
        Color = 1;
    }
};

#endif