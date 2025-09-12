#include <iostream>
#include <dirent.h>
#include <sys/types.h>

#include "src/board.hpp"
#include "src/block_structure.hpp"

char *add_string(char *str1, char *str2)
{
    char *new_str;
    if ((new_str = static_cast<char *>(malloc(strlen(str1) + strlen(str2) + 1))) != NULL)
    {
        new_str[0] = '\0';
        strcat(new_str, str1);
        strcat(new_str, str2);
        return new_str;
    }
    else
    {
        printf("malloc failed!\n");
        exit(1);
    }
}

block_structure *LoadBlockStructures(char *dirPath, int *len)
{
    using namespace std;
    block_structure *b = static_cast<block_structure *>(malloc(sizeof(block_structure) * 32));
    DIR *dr;
    dirent *en;
    dr = opendir(dirPath);

    if (dr)
    {
        while ((en = readdir(dr)) != nullptr)
        {
            char *name = en->d_name;
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            {
                continue;
            }

            char *absPath = add_string(dirPath, name);
            block_structure::LoadFromPath(absPath);
            printf("Loading structure file: %s\n", absPath);
        }
        closedir(dr);
    }

    return b;
}

int main()
{
    char structureFolder[] = "structures/";

    int structsLen;
    block_structure *structures = LoadBlockStructures(structureFolder, &structsLen);

    board board;
    char *b = board.MakeTetrisBuffer();
    printf("%s\n", b);
    free(b);

    char path[] = "structures/square.srct";
    block_structure::LoadFromPath(path);

    return 0;
}