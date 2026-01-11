#include "connect.h"
#include "network.h"

#include <random>
#include <ctime>
#include <iostream>


void testAgainstRandom(Connect& game, Network& n)
{
    int counter = 0;
    for (int i = 0; i < 100; i++)
    {
        counter += playRandom(game, n, 1);
        game.clear();
        counter += playRandom(game, n, -1);
        game.clear();
    }
    std::cout << "games network won vs random: " << counter << std::endl;
}

void playVHuman(Connect& game, Network& n)
{
    double* move;
    int playerMove = -1;
    std::string input;
    while (game.playerWon == 0)
    {
        move = n.run(game.board);
        game.move(move);

        game.print();

        while (!game.canMove(playerMove - 1))
        {
            std::cout << "enter your move: ";
            std::cin >> input;
            std::cout << std::endl;
            playerMove = std::stoi(input);
        }
        game.move(playerMove - 1);        

        std::cout << "network outputs: ";
        for (int i = 0; i < 7; i++)
        {
            std::cout << move[i] << " | ";
        }
        std::cout << std::endl;
        
        playerMove = -1;
    }
    std::cout << "player who won: " << game.playerWon << std::endl;
}

int networkVengine(Connect& game, Network& n, int order)
{
    double* move;
    std::string input;

    if (order == 1) //this means the network is going first
    {
        move = n.run(game.board);
        game.move(move);
    }

    while (game.playerWon == 0 && game.boardfull == false)
    {
        game.move(game.engineMove());

        move = n.run(game.board);
        game.move(move);
    }

    if (game.playerWon == order)
        return 1;
    else return 0;
}

void playVengine(Connect& game, int order)
{
    if (order == -1)
    {
        game.move(game.engineMove());
        game.print();
    }

    int playerMove;
    std::string input;
    while (game.playerWon == 0 && game.boardfull == false)
    {
        playerMove = -1;
        while (!game.canMove(playerMove - 1))
        {
            std::cout << "enter your move: ";
            std::cin >> input;
            std::cout << std::endl;
            playerMove = std::stoi(input);
        }
        game.move(playerMove - 1); 
        game.print();
        
        game.move(game.engineMove());
        game.print();
    }
    std::cout << "player who won: " << game.playerWon << std::endl;
}

int engineVrandom(Connect& game, int order)
{
    if (order == 1)
    {
        game.move(game.engineMove());
    }

    int playerMove;
    std::string input;
    while (game.playerWon == 0 && game.numMoves < 41)
    {
        int temp = std::rand() % 7;

        int counter = 0;
        while (!game.canMove(temp) && counter < 7)
        {
            temp = (temp + 1) % 7;
            counter++;
        }
        game.move(temp);
        
        game.move(game.engineMove());
    }
    if (order == game.playerWon)
        return 1;
    else return 0;
}

void testNetworkVengine(Connect& game, Network& n)
{
    int wins = 0;
    for (int i = 0; i < 100; i++)
    {
        wins += networkVengine(game, n, 1);
        game.clear();
        wins += networkVengine(game, n, -1);
        game.clear();
    }
    std::cout << "games network won vs engine: " << wins << std::endl;
}

void testEngineAgainstRandom(Connect& game)
{
    int wins = 0;
    for (int i = 0; i < 100; i++)
    {
        wins += engineVrandom(game, 1);
        game.clear();
        wins += engineVrandom(game, -1);
        game.clear();
    }

    std::cout << "games engine won vs random: " << wins << std::endl;
}
int main()
{
    std::string garbage;
    srand(time(0));

    int numLayers = 6;
    int* nodes = new int[numLayers];
    nodes[0] = 42;
    nodes[1] = 70;
    nodes[2] = 70;
    nodes[3] = 40;
    nodes[4] = 20;
    nodes[5] = 7;

    /*
    nodes[0] = 42;
    nodes[1] = 150;
    nodes[2] = 150;
    nodes[3] = 50;
    nodes[4] = 20;
    nodes[5] = 7;
    */

    Connect game;
    Network n(numLayers, nodes, 0.1, 0.0, 0.1, 0.0);
    n.loadWeights("copy.txt");

    testAgainstRandom(game, n);
    testEngineAgainstRandom(game);

    testNetworkVengine(game, n);
    
    //playVHuman(game, n);

    std::cout << "type a character and press enter to continue: "; //great coding i know
    std::cin >> garbage;
    std::cout << '\n';
    std::cout << '\n' << "playing vs network" << std::endl;
    playVHuman(game, n);
    game.clear();

    std::cout << '\n' << "playing vs engine" << std::endl;
    playVengine(game, 1);
}

