#include <iostream>
#include "src/board.hpp"
#include "src/block_structure.hpp"

int main()
{
    std::cout << "Hello Board!\n";

    board board;

    char path[] = "structures/square.srct";
    block_structure::loadfrompath(path);

    return 0;
}