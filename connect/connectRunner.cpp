#include "connect.h"
#include <random>
#include <ctime>
#include <iostream>
int main()
{
    srand(time(0));
    Connect game;

    int temp;
    for (int i = 0; i < 100; i++)
    {
        temp = std::rand() % 7;
        if (game.canMove(temp) && game.playerWon == 0)
        {
            game.move(temp);
        }
    }
    game.print();
}