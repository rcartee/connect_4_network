#include <string>
#include <iostream>
#include <random>
#include "network.h"
#include <fstream>
#include <sstream>
#include <iomanip>

void setTruthTableFromFile(int* nodeNum, double** casesInput, double** casesOutput)
{
    std::ifstream istr("andorxor.txt");

    int temp;
    std::string line;

    std::string token;
    for (int caseIterator = 0; caseIterator < 4; ++caseIterator)
    {
        std::cout << " tejmP" << std::endl;
        if (!istr.good())
        {
            std::cerr << "incorrect number of lines for the specified caseNum" << std::endl;
            exit(1);
        }

        std::getline(istr, line);
        std::stringstream stream(line);

        for (int caseInput = 0; caseInput < nodeNum[0]; ++caseInput)
        {
            stream >> token;
            if (token == "|" || !std::isdigit(token[0]))
            {
                std::cerr << " incorrect number of inputs for the specified activation layer" << std::endl;
                exit(1);
            }
            
            casesInput[caseIterator][caseInput] = std::stod(token);
        }

        stream >> token;
        if (token != "|")
        {
            std::cerr << "incorrectly parsed somehow" << std::endl;
            exit(1);
        }

        for (int caseOutput = 0; caseOutput < nodeNum[3]; ++caseOutput)
        {
            stream >> token;

            casesOutput[caseIterator][caseOutput] = std::stod(token);
        }
    }
}

double error(double** casesInput, double** casesOutput, int cases, Network& n)
{
    double e = 0.0;
    double caseerror;
    for (int i = 0; i < cases; i++)
    {
        double* temp = n.run(casesInput[i]);
        for (int j = 0; j < n.getOutputSize(); j++)
        {
            caseerror = temp[j] - casesOutput[i][j];
            e  += (caseerror * caseerror);
        }
    }
    return e;
}

int main()
{ 
    srand(time(0));
    int* nodes = new int[4];
    int numlayers = 4;
    nodes[0] = 2;
    nodes[1] = 5;
    nodes[2] = 5;
    nodes[3] = 3;

    int numnets = 10;
    int winners = 2;
    int numiterations = 200000;
    int keepalive = 10000;

    double** casesinput = new double*[4];
    double** casesoutput = new double*[4];

    for (int i = 0; i < 4; i++)
    {
        casesinput[i] = new double[nodes[0]];
        casesoutput[i] = new double[nodes[3]];
    }
    setTruthTableFromFile(nodes, casesinput, casesoutput);

    Network nets(4, nodes, 1.0, -1.0);
    Network temp(nets);
    double the;
    double better;


    for (int iterations = 0; iterations < numiterations; iterations++)
    {
        the = error(casesinput, casesoutput, 4, nets);
        temp.copyWeights(nets);
        temp.mutateNetwork();
        better = error(casesinput, casesoutput, 4, temp);
        if (better < the)
        {
            nets.copyWeights(temp);
            the = better;
        }

        if (iterations % keepalive == 0)
            std::cout << "keepalive error " << iterations << ": " << std::setprecision(20) << the << std::endl;
    }

    nets.saveWeights("outputWeights.txt");

    for (int i = 0; i < 4; i++)
    {
        double* temp = nets.run(casesinput[i]);

        for (int j = 0; j < nets.getOutputSize(); j++)
        {
            std::cout << std::fixed << std::setprecision(4) << temp[j] << " ";
        }
        for (int j = 0; j < nets.getInputSize(); j++)
        {
            std::cout << "    input: " << std::fixed << std::setprecision(4) << casesinput[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "final error: " << the << std::endl;
}