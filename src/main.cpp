#include "game.h"
#include <iostream>



int main ()
{

    std::srand(std::time(nullptr));
    Game game("assets/config.txt");
    game.run();
    

}