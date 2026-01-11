#include "connect.h"
#include "network.h"

#include <random>
#include <ctime>
#include <iostream>
#include <algorithm>

class Group
{
public:
    Group() {score = 0;};
    Network* network;
    int score;
};

bool operator<(const Group& first, const Group& second)
{
    return first.score < second.score;
}

/*
groups is pre-allocated memory, but empty
total is number of total networks
winners is the number of networks that replicate

*/
void playTest(Connect& game, Network* pool, int total, int winners, Group* groups)
{
    int playerOne, playerTwo;

    //initialize the groups
    for (playerOne = 0; playerOne < total; ++playerOne)
    {
        groups[playerOne].score = 0;
        groups[playerOne].network = &(pool[playerOne]);
    }

    for (playerOne = 0; playerOne < total - 1; ++playerOne)
    {
        for (playerTwo = playerOne + 1; playerTwo < total; ++playerTwo)
        {
            play(game, pool[playerOne], pool[playerTwo]);
            groups[playerOne].score += game.playerOneScore;
            groups[playerTwo].score += game.playerTwoScore;
            game.clear();

            play(game, pool[playerTwo], pool[playerOne]);
            groups[playerTwo].score += game.playerOneScore;
            groups[playerOne].score += game.playerTwoScore;
            game.clear();
        }
    }
    std::sort(groups, groups + total);

    for (int playerOne = 0; playerOne < winners; ++playerOne)
    {
        groups[playerOne].network->copyWeights(*(groups[total - playerOne - 1].network));
        groups[playerOne].network->mutateNetwork();
    }
}

int main()
{
    srand(time(0));

    int numLayers = 6;
    int* nodes = new int[numLayers];
    nodes[0] = 42;
    nodes[1] = 150;
    nodes[2] = 150;
    nodes[3] = 50;
    nodes[4] = 20;
    nodes[5] = 7;

    double lowWeights = -1.0;
    double highWeights = 1.0;

    double lowBiases = -0.0;
    double highBiases = 0.0;

    int numIterations = 100000000; //overnight moment

    int numWinners = 9;
    int numNetworks = 20;

    int keepAlive = 100;
    int weightSave = 10000;

    Network* nets = new Network[numNetworks];    
    for (int i = 0; i < numNetworks; i++)
    {
        nets[i].construct(numLayers, nodes, highWeights, lowWeights, highBiases, lowBiases);
    }

    Connect game;
    Group* groups = new Group[numNetworks];

    for (int iterations = 0; iterations < numIterations; ++iterations)
    {
        if (iterations % keepAlive == 0)
        {
            std::cout << "keepalive: " << iterations << std::endl;

            if (iterations % weightSave == 0 && iterations != 0)
            {
                for (int i = 0; i < numNetworks; i++)
                {
                    std::string temp = "test_" + std::to_string(i) + "_" + std::to_string(iterations) + ".txt";
                    nets[i].saveWeights(temp);
                }
            }
        }


        playTest(game, nets, numNetworks, numWinners, groups);
    }





    delete[] nodes;
    delete[] nets;
}
/*
goal: group some n networks, replace the bottom k with cpoies of the top k or so, 
write this in a method, test them all against eachother
*/