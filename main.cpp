#include "game.hpp"

#include <iostream>

int main()
{
    playGame(generateSecret(), std::cin, std::cout);
}
