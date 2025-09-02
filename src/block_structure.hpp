#include "v2D.hpp"
#include "tile.hpp"
#include <fstream>
#include <iostream>
#include <string.h>

#define BSMAXSIZE 1025
#define BSLINESIZE 256

typedef enum
{
    attribute,
    data,
    data_marker
} bslinedef;

struct block_structure
{
private:
    v2D ContainedSize;
    bool *TilesBoxes;

    static void OnLineComplete(char *b, bool *readingData, int len);

public:
    float R;
    float G;
    float B;

    tile **ToTiles()
    {
        int area = ContainedSize.X * ContainedSize.Y;
        tile **tiles = static_cast<tile **>(malloc(sizeof(tile[ContainedSize.X][ContainedSize.Y])));

        for (int i = 0; i < area; i++)
        {
            bool filled = TilesBoxes[i];

            if (filled)
            {
                tile t = tile(R, G, B);
                tiles[i] = &t;
            }
            else
            {
                tiles[i] = nullptr;
            }
        }

        return tiles;
    }

    v2D GetContainedSize()
    {
        return this->ContainedSize;
    }

    static void LoadFromPath(char *path);
    static bslinedef GetLineType(char *line, int len);

    block_structure(v2D size, bool *tile_boxes)
    {
        ContainedSize = size;
        TilesBoxes = tile_boxes;
    }

    ~block_structure()
    {
        free(this->TilesBoxes);
    }
};

void block_structure::OnLineComplete(char *b, bool *readingData, int len)
{
    bslinedef linedef = GetLineType(b, len);
    printf("line %s, type: %d\n", b, linedef);

    switch (linedef)
    {
    case bslinedef::data_marker:
        *readingData = true;
        break;
    }
}

bslinedef block_structure::GetLineType(char *line, int len)
{
    if (strcmp(line, "DATA:") == 0)
    {
        return bslinedef::data_marker;
    }

    int hasBrackets = line[0] == '[' && line[len - 1] == ']';
    if (hasBrackets)
    {
        return bslinedef::attribute;
    }

    return bslinedef::data;
}

void block_structure::LoadFromPath(char *path)
{
    using namespace std;

    ifstream f(path);

    if (!f.is_open())
    {
        cerr << "Error opening file " << path << "\n";
        exit(1);
    }

    char b[BSMAXSIZE];
    f.read(b, BSMAXSIZE - 1);
    b[BSMAXSIZE] = '\0'; // NULL TERMINATOR

    bool readingData = false;
    char lineBuffer[BSLINESIZE] = {0};
    int pos = 0;
    int i = 0;

    bool *pRD = &readingData;

    while (b[pos] != '\0')
    {
        char c = b[pos];

        if (c != '\n')
        {
            lineBuffer[i] = c;
            i++;
        }
        else
        {
            OnLineComplete(lineBuffer, pRD, i);

            fill_n(lineBuffer, BSLINESIZE, 0);
            i = 0;
        }

        pos++;
    };

    f.close();
}