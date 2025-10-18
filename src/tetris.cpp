#include <cstdio>
#include <cstdlib>
#include <dirent.h>
#include <sys/types.h>

#include "block_structure.hpp"
#include "board.hpp"
#include "v2D.hpp"

char *add_string(char *str1, char *str2) {
  char *new_str = static_cast<char *>(malloc(strlen(str1) + strlen(str2) + 1));
  if (new_str != NULL) {
    new_str[0] = '\0';
    strcat(new_str, str1);
    strcat(new_str, str2);
    return new_str;
  } else {
    printf("malloc failed!\n");
    exit(1);
  }
}

block_structure *LoadBlockStructures(char *dirPath, int *len) {
  using namespace std;
  block_structure *b =
      static_cast<block_structure *>(malloc(sizeof(block_structure) * 32));
  DIR *dr = opendir(dirPath);

  if (!dr) {
    return b;
  }

  dirent *en;
  while ((en = readdir(dr)) != nullptr) {
    char *name = en->d_name;
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
      continue;
    }

    char *absPath = add_string(dirPath, name);
    block_structure::LoadFromPath(absPath);
    printf("Loading structure file: %s\n", absPath);
    *len += 1;
  }
  closedir(dr);

  return b;
}

block_structure SelectStructure(block_structure *structures, int len) {
  srand(time(0));

  int i = rand() % len;

  auto bstruct = structures[i];

  return bstruct;
}

int main() {
  char structureFolder[] = "structures/";

  int structsLen = 0;
  block_structure *structures =
      LoadBlockStructures(structureFolder, &structsLen);

  auto ranStruct = SelectStructure(structures, structsLen);

  board board;
  board.AddStructure(v2D(), ranStruct);
  char *b = board.MakeTetrisBuffer();

  printf("%s\n", b);
  free(b);

  return 0;
}