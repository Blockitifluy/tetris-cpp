#include "v2D.hpp"
#include "tile.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <string.h>
#include "keyvaluepair.hpp"

#define BSMAXSIZE 1025
#define BSLINESIZE 256
#define BSWORDSIZE 128
#define BSDATASIZE 128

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

	static bslinedef onlinecomplete(char *b, bool *readingData, int len, block_structure *bs);
	void changepropetry(keyvaluepair *pair);

public:
	float R;
	float G;
	float B;

	char *Name;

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

	void resize(v2D to)
	{
		int area = to.X * to.Y;
		ContainedSize = to;
		TilesBoxes = static_cast<bool *>(realloc(TilesBoxes, sizeof(bool) * area));
	}

	static void loadfrompath(char *path);
	static bslinedef getlinetype(char *line, int len);

	block_structure(v2D size, bool *tile_boxes, char *name)
	{
		ContainedSize = size;
		TilesBoxes = tile_boxes;

		strcpy(Name, name);
	}

	block_structure()
	{
		ContainedSize = v2D(1, 1);
		TilesBoxes = static_cast<bool *>(malloc(sizeof(bool)));

		char s[] = "structure";
		Name = s;
	}

	~block_structure()
	{
		free(this->TilesBoxes);
	}
};

keyvaluepair ParseBlockAttribute(char *line, int len)
{
	bool preEqual = false;

	char *key = static_cast<char *>(malloc(sizeof(char) * BSWORDSIZE));
	int keyLen = 1;

	char *value = static_cast<char *>(malloc(sizeof(char) * BSWORDSIZE));
	int valueLen = 1;

	for (int i = 1; i < len - 1; i++) // loop excludes square brackets
	{
		char c = line[i];
		if (c == '=')
		{
			preEqual = true;
			continue;
		}

		if (!preEqual)
		{
			key[keyLen - 1] = c;
			keyLen++;
		}
		else
		{
			if (c == '"')
			{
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

void block_structure::changepropetry(keyvaluepair *pair)
{
	if (strcmp(pair->Key, "size") == 0)
	{
		const char *del = " ";
		char *firstS = strtok(pair->Value, del),
			 *secondS = strtok(nullptr, del);
		int x = atoi(firstS),
			y = atoi(secondS);

		v2D size(x, y);
		resize(size);
		return;
	}

	if (strcmp(pair->Key, "color") == 0)
	{
		const char *del = " , ";
		char *first = strtok(pair->Value, del),
			 *second = strtok(nullptr, del),
			 *third = strtok(nullptr, del);

		R = (float)atof(first) / 255,
		B = (float)atof(second) / 255,
		G = (float)atof(third) / 255;
		return;
	}

	if (strcmp(pair->Key, "name") == 0)
	{
		Name = pair->Value;
		return;
	}
}

bslinedef block_structure::onlinecomplete(char *b, bool *readingData, int len, block_structure *bs)
{
	bslinedef linedef = getlinetype(b, len);

	switch (linedef)
	{
	case bslinedef::data_marker:
	{
		*readingData = true;
		break;
	}
	case bslinedef::attribute:
	{
		if (*readingData)
		{
			break;
		}

		keyvaluepair pair = ParseBlockAttribute(b, len);

		bs->changepropetry(&pair);

		break;
	}
	case bslinedef::data:
		// Do later in code
		break;
	default:
	{
		printf("Undefined line");
		exit(2);
		break;
	}
	}

	return linedef;
}

bslinedef block_structure::getlinetype(char *line, int len)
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

void block_structure::loadfrompath(char *path)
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
	int pos = 0,
		i = 0;

	bool *pRD = &readingData;

	block_structure bs;
	char tileB[BSDATASIZE];
	int tilePos = 0;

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
			bslinedef type = onlinecomplete(lineBuffer, pRD, i, &bs);
			bool isValidData = c == '0' || c == '1';
			if (type == bslinedef::data)
			{
				int len = strlen(lineBuffer);
				for (int j = 0; j < len; j++)
				{
					tileB[tilePos + j] = lineBuffer[j];
				}
				tilePos += len;
			}

			fill_n(lineBuffer, BSLINESIZE, 0);
			i = 0;
		}

		pos++;
	}
	tileB[tilePos] = '\0';
	printf("data buffer: %s\n", tileB);

	int tI = 0;
	while (tileB[tI] != '\0') // TODO - Combine with first while loop
	{
		char c = tileB[tI];
		bool isNumber = c == '0' || c == '1';

		if (isNumber)
		{
			bool isFull = c == '1';
			bs.TilesBoxes[tI] = isFull;
		}

		tI++;
	}

	f.close();
}