#ifndef TILE_H

#define TILE_H
struct tile
{
public:
    float R;
    float G;
    float B;

    tile(float r, float g, float b)
    {
        R = r;
        G = g;
        B = b;
    }

    tile() {}
};

#endif