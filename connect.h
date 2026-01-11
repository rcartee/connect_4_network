#ifndef __connect_h__
#define __connect_h__

class Network;

class Connect
{
public:
    Connect();
    int move(double* moves); //inputting moves as a double array lol

    void print();
    void clear();
    ~Connect() {destroy(); };
    bool move(int slot);

//private:
    void destroy();
    bool canMove(int column);
    bool checkWin(int column);
    bool isLegal(int col, int row);
    void flipPlayer();
    void setWin();

     //outputs the "engine" move which is the best thing i can come up with algorithmically
     //if there is a 3 in a row for this player, connect.
     //if there is a 3 in a row for the enemy, block
     //if middle is possible, place there
     //if middle is not possible, place randomly or smth idk
    int engineMove();
    bool opponentWinsIf(int col);
    bool iWinIf(int col);


    int player;
    bool boardfull;

    int playerWon;
    int playerOneScore;
    int playerTwoScore;
    int numMoves;
    double* board; //columns x rows -> 7 columns 6 rows index to (COL, ROW) via (ROW * COL + ROW)
    int* top; //stores where the top of each column is
};

int play(Connect& game, Network& first, Network& second);
int playRandom(Connect& game, Network& first, int order);


#endif