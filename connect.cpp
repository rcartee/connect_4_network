#include "connect.h"
#include <algorithm>
#include <string>
#include <iostream>
#include "network.h"

const int WIN_BONUS = 200;
const int ROWS = 6;
const int COLS = 7;

Connect::Connect()
{
    board = new double[COLS * ROWS];
    top = new int[COLS];
    for (int i = 0; i < COLS; i++)
    {
        top[i] = 0;
    }
    for (int i = 0; i < COLS * ROWS; i++)
    {
        board[i] = 0;
    }

    player = 1;
    playerWon = 0;
    boardfull = false;
    playerOneScore = 0;
    playerTwoScore = 0;
    numMoves = 0;
}

bool Connect::canMove(int column)
{
    return (column >= 0 && column < COLS && top[column] <= 5);
}

//returns 0 during normal operation, if someone just won/already won then return the player, -1 if draw.
int Connect::move(double* moves)
{
    if (numMoves == 42)
        boardfull = true;
    if (playerWon == 0 && boardfull == false)
    {
        int largestIndex = 0;

        for (int i = 1; i < COLS; i++)
        {
            if (moves[i] > moves[largestIndex])
            {
                largestIndex = i;
            }
        }

        int selection = 0;
        int counter = 0;
        while (!canMove(largestIndex))
        {
            if (counter == COLS)
            {
                counter = 0;
                while (counter < COLS && !canMove(counter))
                    counter++;

                if (counter == COLS)
                {
                    boardfull = true;
                    playerWon = 2;
                    playerOneScore += numMoves;
                    playerTwoScore += numMoves;
                    return playerWon;
                }
                else 
                {
                    move(counter);
                    return 0;
                }
            }
            ++counter;
            selection = 0;
            for (int i = 1; i < COLS; i++)
            {
                if (moves[selection] >= moves[largestIndex] - 0.000001)
                {
                    selection = i;
                }
                else if (moves[i] > moves[selection] && moves[i] < moves[largestIndex])
                {
                    selection = i;
                }
            }
            largestIndex = selection;
        }
        board[largestIndex * ROWS + top[largestIndex]] = player;
        ++top[largestIndex];
        ++numMoves;

        if (checkWin(largestIndex))
        {
            setWin();
            return playerWon;
        }

        flipPlayer();

        return 0;
    }
    return playerWon;
}

//returns whether the column and row is a legal move
bool Connect::isLegal(int col, int row)
{
    return (col < COLS) && (col >= 0) && (row < ROWS) && (row >= 0);
}

bool Connect::checkWin(int col)
{
    int down = 0; //spaces below the current one
    int upslash = 0; // the stuff in the / diagonal
    int downslash = 0; // the stuff in the \ diagonal
    int hslash = 0; // stuff in the ---- 

    int row = top[col] - 1;
    
    //check below

    int newRow = row - 1;
    int newCol = col;

    int product = col * ROWS;

    bool returnValue = false;


    while (isLegal(newCol, newRow) && board[product + newRow] == player)
    {
        --newRow;
        ++down;
    }
    if (down >= 3)
    { }//note: modified to remove down for testing hopefully the networks stop being bozos
        //returnValue = true;


    //checking / slash

    newCol = col + 1;
    newRow = row + 1;
    while (isLegal(newCol, newRow) && board[(newCol * ROWS) + newRow] == player)
    {
        ++newCol;
        ++newRow;
        ++upslash;
    }

    
    newCol = col - 1;
    newRow = row - 1;
    while (isLegal(newCol, newRow) && board[(newCol * ROWS) + newRow] == player)
    {
        --newCol;
        --newRow;
        ++upslash;
    }


    if (upslash >= 3)   
        returnValue = true;

    //checking \ slash

    newCol = col + 1;
    newRow = row - 1;
    while (isLegal(newCol, newRow) && board[(newCol * ROWS) + newRow] == player)
    {
        ++newCol;
        --newRow;
        ++downslash;
    }

    newCol = col - 1;
    newRow = row + 1;
    while (isLegal(newCol, newRow) && board[(newCol * ROWS) + newRow] == player)
    {
        --newCol;
        ++newRow;
        ++downslash;
    }


    if (downslash >= 3)
        returnValue = true;

    //checking ----

    newCol = col + 1;
    newRow = row;
    while (isLegal(newCol, newRow) && board[(newCol * ROWS) + newRow] == player)
    {
        ++newCol;
        ++hslash;
    }
    
    newCol = col - 1;
    while (isLegal(newCol, newRow) && board[(newCol * ROWS) + newRow] == player)
    {
        --newCol;
        ++hslash;
    }


    if (hslash >= 3)
        returnValue = true;
    return returnValue;
}

void Connect::destroy()
{
    delete[] top;
    delete[] board;
}

void Connect::print()
{
    std::string row;
    int product;
    for (int r = ROWS - 1; r >= 0; r--)
    {
        row = "";

        for (int c = 0; c < COLS; c++)
        {
            product = (ROWS * c) + r;
            if (board[product] == 0)
            {
                row += '-';
            }
            else if (board[product] == 1)
            {
                row += 'X';
            }
            else row += 'O';
        }

        std::cout << row << '\n';
    }
    for (int c = 1; c < COLS + 1; c++)
    {
        std::cout << c;
    }
    std::cout << '\n' << '\n';

}

void Connect::clear()
{
    player = 1;
    boardfull = false;
    playerWon = 0;

    for (int c = 0; c < COLS; ++c)
    {
        for (int r = 0; r < top[c]; ++r)
        {
            board[(ROWS * c) + r] = 0;
        }
        top[c] = 0;
    }
    playerOneScore = 0;
    playerTwoScore = 0;
    numMoves = 0;
}

bool Connect::move(int column)
{
    if (numMoves == 42)
        boardfull = true;
    
    if (canMove(column) && playerWon == 0 && boardfull == false)
    {
        board[(column * ROWS) + top[column]] = player;
        top[column]++;
        ++numMoves;

        if (checkWin(column))
        {
            setWin();
            return playerWon;
        }

        flipPlayer();

        return true;
    }
    return false;
}

void Connect::flipPlayer()
{
    if (player == 1)
        player = -1;
    else player = 1;
}

void Connect::setWin()
{
    //in this case, i reward winning fast and losing slowly
    playerWon = player;
    if (player == 1)
    {
        //if player one wins
        playerOneScore = WIN_BONUS - numMoves;
        playerTwoScore = numMoves;
    }
    else
    {
        //if player two wins
        playerOneScore = numMoves;
        playerTwoScore = WIN_BONUS - numMoves;
    }

}

bool Connect::iWinIf(int col)
{
    //note: if checkwin uses incentives this might cause an issue, but otherwise shouldn't
    ++top[col];
    bool ret = checkWin(col);
    --top[col];
    return ret;
} 

bool Connect::opponentWinsIf(int col)
{
    flipPlayer();
    ++top[col];
    bool ret = checkWin(col);
    --top[col];
    flipPlayer();
    return ret;
}

int Connect::engineMove()
{
    int col;
    for (col = 0; col < COLS; col++)
    {
        if (iWinIf(col))
        {
            return col;
        }
    }
    for (col = 0; col < COLS; col++)
    {
        if (opponentWinsIf(col))
        {
            return col;
        }
    }
    if (canMove(COLS/2))
    {
        return (COLS/2);
    }
    else 
    {
        int temp = std::rand() % 7;

        int counter = 0;
        while (!canMove(temp) && counter < 7)
        {
            temp = (temp + 1) % 7;
            counter++;
        }

        return temp;
    }
}
/*
returns 1 if the X player, the first player wins
returns 2 if the O player, the second player wins
returns -1 if there is a draw
*/
int play(Connect& game, Network& first, Network& second)
{
    double* move;
    while (game.playerWon == 0 && game.boardfull == false)
    {
        move = first.run(game.board);
        game.move(move);


        if (game.playerWon == 0)
        {
            move = second.run(game.board);
            game.move(move);
        }
        //game.print();
    }
    return game.playerWon;
}

/*
if order == 1, then we say that the network is going first.
if order == -1, then we say that the network is going second.
*/
int playRandom(Connect& game, Network& first, int order)
{
    double* move;
    int temp;
    if (order == 1)
    {
        move = first.run(game.board);
        game.move(move);
    }
    while (game.playerWon == 0 && game.boardfull == false)
    {
        temp = std::rand() % 7;

        int counter = 0;
        while (!game.canMove(temp) && counter < 7)
        {
            temp = (temp + 1) % 7;
            counter++;
        }
        game.move(temp);

        move = first.run(game.board);
        game.move(move);
    }
    if (game.playerWon == order)
        return 1;
    else return 0;
}