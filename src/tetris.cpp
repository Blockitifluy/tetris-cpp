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

typedef struct {
  block_structure *list[32];
  int len;
} bs_list;

void LoadBlockStructures(char *dirPath, bs_list *bsList) {
  using namespace std;
  DIR *dr = opendir(dirPath);

  if (!dr) {
    return;
  }

  dirent *en;
  while ((en = readdir(dr)) != nullptr) {
    char *name = en->d_name;
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
      continue;
    }

    char *absPath = add_string(dirPath, name);
    auto bs = block_structure::LoadFromPath(absPath);
    bsList->list[bsList->len] = bs;
    bsList->len++;
    printf("Loading structure file: %s\n", absPath);
  }
  closedir(dr);
}

block_structure *SelectStructure(bs_list *structures) {
  srand(time(0));

  printf("%i\n", structures->len);
  int i = rand() % structures->len;

  auto bstruct = structures->list[i];

  return bstruct;
}

int main() {
  char structureFolder[] = "structures/";

  bs_list bsList;
  bsList.len = 0;

  bs_list *pBSList = &bsList;
  LoadBlockStructures(structureFolder, pBSList);

  auto *ranStruct = SelectStructure(pBSList);
  printf("spawning block_structure %s\n", ranStruct->Name);

  board board;

  char b[TETRISBUFFERSIZE] = {0};
  board.AddStructure(v2D(0, 0), *ranStruct);
  board.MakeTetrisBuffer(b);
  std::cout << b << "\n";

  return 0;
}