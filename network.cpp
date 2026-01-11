#include <random>
#include <cmath>
#include "network.h"
#include <fstream>
#include <iomanip>

#include <iostream>


//note: if you want to make sense of this code, good luck

Network::Network(int layers, int* nodes, double high, double low, double highB, double lowB)
{
    construct(layers, nodes, high, low, highB, lowB);
}

void Network::construct(int layers, int* nodes, double high, double low, double highB, double lowB)
{
    layerNum = layers;
    nodeNum = new int[layerNum];
    for (int i = 0; i < layers; ++i)
    {
        nodeNum[i] = nodes[i];
    }
    lowRan = low;
    highRan = high;
    lowBias = lowB;
    highBias = highB;

    int j, k, n;

    w = new double**[layerNum];
    b = new double**[layerNum];

    for (n = 0; n < layerNum - 1; ++n)
    {
        w[n] = new double*[nodeNum[n + 1]];
        b[n] = new double*[nodeNum[n + 1]];
        
        //set each element in w[n] (which is an array of length nodeNum[n + 1]) to length nodeNum[n]
        for (k = 0; k < nodeNum[n + 1]; ++k)
        {
            w[n][k] = new double[nodeNum[n]];
            b[n][k] = new double[nodeNum[n]];
        }
    }

    a = new double*[layerNum];
    for (n = 0; n < layerNum; ++n)
    {
        a[n] = new double[nodeNum[n]];
    }

    for (n = 0; n < layerNum - 1; ++n)
    {
        for (k = 0; k < nodeNum[n]; ++k)
        {
            for  (j = 0; j < nodeNum[n + 1]; ++j)
            {
                w[n][j][k] = randomize(highRan, lowRan);
                b[n][j][k] = randomize(highBias, lowBias);
            }
        }
    }
}

double Network::randomize(const double& high, const double& low)
{
    std::random_device(rd);
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(low, high);
    return dis(gen);
}


double* Network::run(double* inputArray)
{
    for (int i = 0; i < nodeNum[0]; ++i)
    {
        a[0][i] = inputArray[i];
    }

    int runIterator, n;

    for (n = 1; n < layerNum - 1; ++n)
    {
        for (runIterator = 0; runIterator < nodeNum[n]; ++runIterator)
        {
            a[n][runIterator] = activationFunction(layerSum(a[n - 1], nodeNum[n - 1], w[n - 1][runIterator], b[n-1][runIterator]));
        }
    }

    n = layerNum - 1;
    for (runIterator = 0; runIterator < nodeNum[layerNum - 1]; ++runIterator)
    {
        a[n][runIterator] = unboundedActivationFunction(layerSum(a[n - 1], nodeNum[n - 1], w[n - 1][runIterator], b[n - 1][runIterator]));
    }
    return a[n];
}


double Network::layerSum(double* layer, int layerLength, double* weights, double* biases)
{
    double layerSum;
    int layerIterator;

    for (layerSum = 0.0, layerIterator = 0; layerIterator < layerLength; ++layerIterator)
    {
        layerSum += layer[layerIterator] * weights[layerIterator] + biases[layerIterator];
    }

    return layerSum;
}

Network::Network(const Network& other)
{
    int n, k, j;

    highRan = other.highRan;
    highBias = other.highBias;
    lowRan = other.lowRan;
    lowBias = other.lowBias;

    layerNum = other.layerNum;
    nodeNum = new int[layerNum];
    for (n = 0; n < layerNum; ++n)
    {
        nodeNum[n] = other.nodeNum[n];
    }

    w = new double**[layerNum];
    b = new double**[layerNum];

    for (n = 0; n < layerNum - 1; ++n)
    {
        w[n] = new double*[nodeNum[n + 1]];
        b[n] = new double*[nodeNum[n + 1]];
        
        //set each element in w[n] (which is an array of length nodeNum[n + 1]) to length nodeNum[n]
        for (k = 0; k < nodeNum[n + 1]; ++k)
        {
            w[n][k] = new double[nodeNum[n]];
            b[n][k] = new double[nodeNum[n]];
        }
    }


    for (n = 0; n < layerNum - 1; ++n)
    {
        for (k = 0; k < nodeNum[n]; ++k)
        {
            for  (j = 0; j < nodeNum[n + 1]; ++j)
            {
                w[n][j][k] = other.w[n][j][k];
                b[n][j][k] = other.b[n][j][k];
            }
        }
    }

    a = new double*[layerNum];
    for (n = 0; n < layerNum; ++n)
    {
        a[n] = new double[nodeNum[n]];
    }
}

double Network::activationFunction(const double& in)
{

    if (in > 1.0) return in;
    else if (in > 0.0) return in;
    else return 0.0; //relu

    return 1.0/(1.0 + std::exp(-in)); //sigmoid sucks
}

double Network::unboundedActivationFunction(const double& in)
{
    if (in > 0.0) return in;
    else return 0;

    //return 1.0/(1.0 + std::exp(-in)); //sigmoid sucks

}

int Network::getInputSize()
{
    return nodeNum[0];
}

int Network::getOutputSize()
{
    return nodeNum[layerNum - 1];
}

void Network::destroy()
{
    int n, k;
    for (n = 0; n < layerNum - 1; ++n)
    {
        for (k = 0; k < nodeNum[n + 1]; ++k)
        {
            delete[] w[n][k];
            delete[] b[n][k];
        }
        delete[] w[n];
        delete[] b[n];
    }
    delete[] w;
    delete[] b;

    delete[] nodeNum;

    for (n = 0; n < layerNum; ++n)
    {
        delete[] a[n];
    }
    delete[] a;
}

void Network::copyWeights(const Network& other)
{
    int n, k, j;
    for (n = 0; n < layerNum - 1; ++n)
    {
        for (k = 0; k < nodeNum[n]; ++k)
        {
            for  (j = 0; j < nodeNum[n + 1]; ++j)
            {
                w[n][j][k] = other.w[n][j][k];
                b[n][j][k] = other.b[n][j][k];
            }
        }
    }
}

void Network::mutate(double& in)
{
    int temp = std::rand() % 31;
    temp -= 15;
    in = in * (1 + (0.01*temp));
}

void Network::mutateNetwork()
{
    int n, k, j;

    for (n = 0; n < layerNum - 1; ++n)
    {
        for (k = 0; k < nodeNum[n]; ++k)
        {
            for (j = 0; j < nodeNum[n + 1]; ++j)
            {
                mutate(w[n][j][k]);
                mutate(b[n][j][k]);
            }
        }
    }
}

void Network::saveWeights(const std::string& fileName)
{
    std::ofstream ostr(fileName);
    int j, k, n;

    for (n = 0; n < layerNum - 1; ++n)
    {
        for (j = 0; j < nodeNum[n]; ++j)
        {
            for (k = 0; k < nodeNum[n + 1]; ++k)
            {
                ostr << std::fixed << std::setprecision(100) << w[n][k][j] << '\n';
            }
        }
        ostr << '\n';
    }
    ostr << std::endl;


    for (n = 0; n < layerNum - 1; ++n)
    {
        for (j = 0; j < nodeNum[n]; ++j)
        {
            for (k = 0; k < nodeNum[n + 1]; ++k)
            {
                ostr << std::fixed << std::setprecision(100) << b[n][k][j] << '\n';
            }
        }
        ostr << '\n';
    }
    ostr << std::endl;


}

void Network::loadWeights(const std::string& fileName)
{
    std::ifstream istr(fileName);
    std::string temp;
    int j, k, n;

    for (n = 0; n < layerNum - 1; ++n)
    {
        for (j = 0; j < nodeNum[n]; ++j)
        {
            for (k = 0; k < nodeNum[n + 1]; ++k)
            {
                istr >> temp;
                w[n][k][j]= std::stod(temp);
            }
        }
    }

    for (n = 0; n < layerNum - 1; ++n)
    {
        for (j = 0; j < nodeNum[n]; ++j)
        {
            for (k = 0; k < nodeNum[n + 1]; ++k)
            {
                istr >> temp;
                b[n][k][j]= std::stod(temp);
            }
        }
    }
}