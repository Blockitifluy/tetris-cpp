#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <dirent.h>
#include <sys/types.h>

#include "board/block_structure.cpp"
#include "board/board.cpp"
#include "v2D.cpp"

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

int LoadBlockStructures(char *dirPath, block_structure list[32]) {
  using namespace std;
  DIR *dr = opendir(dirPath);

  if (!dr) {
    return 0;
  }

  int n = 0;
  dirent *en;
  while ((en = readdir(dr)) != nullptr) {
    char *name = en->d_name;
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
      continue;
    }

    char *absPath = add_string(dirPath, name);
    auto bs = block_structure::LoadFromPath(absPath);
    list[n] = bs;
    n++;
    printf("Loading structure file: %s\n", absPath);
  }
  closedir(dr);

  return n;
}

block_structure SelectStructure(block_structure structures[32], int n) {
  std::srand(time(0));

  int i = std::rand() % n;
  printf("i = %i\n", i);

  auto bstruct = structures[i];

  return bstruct;
}

int main() {
  char structureFolder[] = "structures/";

  block_structure bsList[32];
  int n = LoadBlockStructures(structureFolder, bsList);
  int i = 0;

  auto ranStruct = SelectStructure(bsList, n);
  printf("spawning block_structure %s\n", ranStruct.Name);

  board board;

  char b[TETRISBUFFERSIZE] = {0};
  board.AddStructure(v2D(0, 0), ranStruct);
  board.AddStructure(v2D(2, 3), ranStruct);
  board.MakeTetrisBuffer(b);
  std::cout << b << "\n";

  return 0;
}