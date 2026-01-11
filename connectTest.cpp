#include "connect.h"
#include "network.h"

#include <random>
#include <ctime>
#include <iostream>


int main()
{
    srand(time(0));

    int* nodes = new int[5];
    nodes[0] = 42; nodes[1] = 60; nodes[2] = 30; nodes[3] = 20; nodes[4] = 7;

    Connect game;
    Network n(5, nodes, 1.0, -1.0, 0.1, -0.1);
    //n.loadWeights("test_1.txt");
    Network copy(n);


    int numHighestWins = 0;
    int currentWins;
    for (int i = 0; i < 1000000; i++)
    {
        copy.mutateNetwork();

        currentWins = 0;
        
        for (int i = 0; i < 1; i++)
        {
            game.clear();
            play(game, n, copy);
            currentWins += game.playerTwoScore;
            game.clear();
            play(game, copy, n);
            currentWins += game.playerOneScore;
            game.clear();
        }

        if (currentWins >= numHighestWins)
        {
            n.copyWeights(copy);
            std::cout << "successor found on iteration " << i << " with wins " << currentWins << std::endl;
            numHighestWins = currentWins;
        }

        if (i % 5000 == 0)
        {
            std::cout << "on iteration " << i << std::endl;
            if (i % 50000 == 0)
            {
                std::string temp = "test_" + std::to_string(i) + ".txt";
                n.saveWeights(temp);
            }
        }
        




        /* training against itself (turns out to suck really badly)
        play(game, n, copy);
        if (game.playerWon == -1)
        {
            game.clear();
            play(game, copy, n);
            if (game.playerWon == 1)
            {
                n.copyWeights(copy);
                std::cout << "successor found on iteration " << i << std::endl;
            }
        }
            */
    }

    n.saveWeights("test_1.txt");
    delete[] nodes;


}