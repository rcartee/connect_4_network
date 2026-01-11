#include "nLayer.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <random>
#include <cassert>

nLayer::nLayer(const std::string& fileName)
{
    if (fileName != "")
    {
        configFile = fileName;
    }
    else configFile = DEFAULT_CONFIG_FILE;

    setNetworkConfigurationFromFile();
    echoConfigurationParameters();
    allocateMemoryForTheArrays();
    populateTheArrays();

    if (isTraining)
    {
        train();
    }
    else run();
    
    if (isSavingWeights)
    {
        saveWeights(weightFile);
    }
    
    reportResults();
}

void nLayer::reportResults()
{
    int caseIterator, n;
    double* runValue;

    if (currentIterations > maxIterations)
    {
        std::cout << "Iterations threshold reached" << std::endl;
    }

    if (errorValue < errorThreshold)
    {
        std::cout << "Error threshold reached" << std::endl;
    }

    std::cout << "Iterations to Train: " << currentIterations << std::endl;
    std::cout << "Final Error Reached: " << averageError() << std::endl;

    for (n = ACTIVATION_LAYER, caseIterator = 0; caseIterator < caseNum; caseIterator++)
    {
        a[n] = casesInput[caseIterator];
        runValue = run();
        printCaseResults(caseIterator, runValue);
    }
}

void nLayer::saveWeights(const std::string& fileName)
{
    std::ofstream ostr(fileName);
    int j, k, n;

    for (n = 0; n < layerNum - 1; n++)
    {
        for (j = 0; j < nodeNum[n]; j++)
        {
            for (k = 0; k < nodeNum[n + 1]; k++)
            {
                ostr << w[n][k][j] << '\n';
            }
        }
        ostr << '\n';
    }
    ostr << std::endl;
}

//note: can change std::string weightholder into a double, and read in using istr >>, may do later once it works
void nLayer::loadWeights(const std::string& fileName)
{
    std::ifstream istr(fileName);
    std::string weightHolder;
    int j, k, n;

    for (n = 0; n < layerNum - 1; n++)
    {
        for (k = 0; k < nodeNum[n]; k++)
        {
            for (j = 0; j < nodeNum[n + 1]; j++)
            {
                std::getline(istr, weightHolder);

                if (weightHolder == "")
                {
                    std::cerr << "weight file is incorrectly formatted" << std::endl;
                    exit(1);
                }
                else w[n][j][k] = std::atof(weightHolder.c_str());
            }
        }

        std::getline(istr, weightHolder);
        if (weightHolder != "")
        {
            std::cerr << "weight file is incorrectly formatted" << std::endl;
            exit(1);
        }
    }
}

void nLayer::printCaseResults(int caseNumber, double* runOutput)
{
    std::string output;
    int caseListIterator, addZeroesIterator;

    std::stringstream stream;

    output = "Case " + caseNumber;

    output += "  expected output: [ ";

    for (caseListIterator = 0; caseListIterator < nodeNum[outputLayer]; caseListIterator++)    //iterate through expected output
    {
        output += std::to_string(casesOutput[caseNumber][caseListIterator]) + " ";
    }

    output += "]   output: [ ";

    for (caseListIterator = 0; caseListIterator < nodeNum[outputLayer]; caseListIterator++)    //iterate through network output
    {
        stream << std::fixed << std::setprecision(NUM_DIGITS_DISPLAYED) << runOutput[caseListIterator];
        output += stream.str() + " ";
        stream.clear();
    }

    output += "]";

    std::cout << output << std::endl;
}

void nLayer::echoConfigurationParameters()
{
    std::string layerPrintSum;
    int n;

    if (isTraining)
    {
        std::cout << "lambda = " << lambda << '\n';
        std::cout << "maxIterations = " << maxIterations << '\n';
        std::cout << "errorThreshold = " << errorThreshold << '\n';
        std::cout << "keepAlive Interval = " << keepAlive << '\n';
    }

    std::cout << "isSavingWeights = " << isSavingWeights << '\n';

    if (isSavingWeights)
    {
        std::cout << "weight file = " << weightFile << '\n';
    }

    std::cout << "config file = " << configFile << '\n';
    std::cout << "isTraining = " << isTraining << '\n';
    std::cout << "randomize = " << randomizeVar << '\n';

    if (randomizeVar)
    {
        std::cout << "highRan = " << highRan << '\n';
        std::cout << "lowRan = " << lowRan << '\n';
    }

    layerPrintSum = "network node count = ";
    layerPrintSum += std::to_string(nodeNum[ACTIVATION_LAYER]);

    for (n = ACTIVATION_LAYER + 1; n < layerNum; n++)
    {
        layerPrintSum += "-" + std::to_string(nodeNum[n]);
    }

    std::cout << layerPrintSum << '\n';
    std::cout << std::endl;
}

void nLayer::allocateMemoryForTheArrays()
{
    int n, n2;
    casesInput = new double*[caseNum];
    casesOutput = new double*[caseNum];

    for (n = 0; n < caseNum; n++)
    {
        casesInput[n] = new double[nodeNum[ACTIVATION_LAYER]];
        casesOutput[n] = new double[nodeNum[ACTIVATION_LAYER]];
    }

    a = new double*[layerNum];
    
    for (n = 0; n < layerNum; n++)
    {
        a[n] = new double[nodeNum[n]];
    }

    w = new double**[layerNum];

    for (n = 0; n < layerNum - 1; n++)
    {
        w[n] = new double*[nodeNum[n + 1]];
        
        //set each element in w[n] (which is an array of length nodeNum[n + 1]) to length nodeNum[n]
        for (n2 = 0; n2 < nodeNum[n + 1]; n2++)
        {
            w[n][n2] = new double[nodeNum[n]];
        }
    }

    if (isTraining)
    {
        thetaValues = new double*[layerNum];
        psi = new double*[layerNum];

        for (n = ACTIVATION_LAYER + 1; n < layerNum - 1; n++)
        {
            thetaValues[n] = new double[nodeNum[n]];
            psi[n] = new double[nodeNum[n + 1]];
        }
    }
    //i need to loop through to define wtf c++ sucks
}

void nLayer::populateTheArrays()
{
    setTruthTableFromFile();
    
    if (randomizeVar)
    {
        int j, k, n;

        for (n = 0; n < layerNum - 1; n++)
        {
            for (k = 0; k < nodeNum[n]; k++)
            {
                for  (j = 0; j < nodeNum[n + 1]; j++)
                {
                    w[n][j][k] = randomize(lowRan, highRan);
                }
            }
        }
    }
    else loadWeights(weightFile);
}

void nLayer::train()
{
    int j, k, m, n, caseIterator;
    double omega, psiK, error;

    currentIterations = 0;
    errorValue = averageError();

    while (errorValue > errorThreshold && currentIterations <= maxIterations)
    {
        currentIterations++;

        for (errorValue = 0.0, caseIterator = 0; caseIterator < caseNum; caseIterator++)
        {
            n = ACTIVATION_LAYER;
            a[n] = casesInput[caseIterator];
            runTraining(caseIterator);

            for (n = outputLayer - 1; n > 1; n--)
            {
                for (k = 0; k < nodeNum[n]; k++)
                {
                    for (omega = 0.0, j = 0; j < nodeNum[n + 1]; j++)
                    {
                        omega += psi[n][j] * w[n][j][k];
                        w[n][j][k] += lambda * a[n][k] * psi[n][j];
                    }

                    psi[n - 1][k] = omega * fPrimeOfTheta(thetaValues[n][k]);
                }
            }

            for (k = 0; k < nodeNum[n]; k++)
            {
                for (omega = 0.0, j = 0; j < nodeNum[n + 1]; j++)
                {
                    omega += psi[n][j] * w[n][j][k];
                    w[n][j][k] += lambda * a[n][k] * psi[n][j];
                }

                psiK = omega * fPrimeOfTheta(thetaValues[n][k]);

                for (m = 0; m < nodeNum[ACTIVATION_LAYER]; m++)
                {
                    w[ACTIVATION_LAYER][k][m] += lambda * a[ACTIVATION_LAYER][m] * psiK; 
                }
            }

            for (n = outputLayer, j = 0; j < nodeNum[outputLayer]; j++)
            {
                error = casesOutput[caseIterator][j] - a[n][j];
                errorValue += 0.5 * error * error / double(caseNum);
            }
        }

        if ((keepAlive != 0) && currentIterations % keepAlive == 0)
        {
            std::cout << "current iterations = " << currentIterations << "      error = " << errorValue << std::endl;
            saveWeights(weightFile);
        }
    }
}

double* nLayer::run()
{
    int runIterator, n;

    for (n = ACTIVATION_LAYER + 1; n < layerNum; n++)
    {
        for (runIterator = 0; runIterator < nodeNum[n]; runIterator++)
        {
            a[n][runIterator] = activationFunction(theta(a[n - 1], nodeNum[n - 1], w[n - 1][runIterator]));
        }
    }
    return a[n - 1];
}

double* nLayer::runTraining(int caseNumber)
{
    int runIterator, n;
    double runTheta;

    for (n = ACTIVATION_LAYER + 1; n < layerNum - 1; n++)
    {
        for (runIterator = 0; runIterator < nodeNum[n]; runIterator++)
        {
            thetaValues[n][runIterator] = theta(a[n - 1], nodeNum[n - 1], w[n - 1][runIterator]);
            a[n][runIterator] = activationFunction(thetaValues[n][runIterator]);
        }
    }

    for (runIterator = 0; runIterator < nodeNum[n]; runIterator++)
    {
        runTheta = theta(a[n - 1], nodeNum[n - 1], w[n - 1][runIterator]);
        a[n][runIterator] = activationFunction(runTheta);
        psi[n - 1][runIterator] = (casesOutput[caseNumber][runIterator] - a[n][runIterator]) * fPrimeOfTheta(runTheta);
    }

    return a[n];
}

double nLayer::averageError()
{
    int errorIterator, fIterator, n;
    double error, errorSum;
    double* runValue;

    for (n = ACTIVATION_LAYER, errorSum = 0.0, errorIterator = 0; errorIterator < caseNum; errorIterator++)
    {
        a[n] = casesInput[errorIterator];
        runValue = run();

        for (fIterator = 0; fIterator < nodeNum[outputLayer]; fIterator++)
        {
        error = casesOutput[errorIterator][fIterator] - runValue[fIterator]; 
        errorSum += 0.5 * error * error;
        }
    }

    return errorSum/double(caseNum);
}

double nLayer::activationFunction(double number)
{
    return sigmoid(number);
}

double nLayer::sigmoid(double theta)
{
    return 1.0/(1.0 + std::exp(-theta));
}

double nLayer::fPrimeOfTheta(double number)
{
    return sigmoidPrime(number);
}

double nLayer::sigmoidPrime(double theta)
{
    double sigmoidValueForFPrime;

    sigmoidValueForFPrime = sigmoid(theta);

    return sigmoidValueForFPrime * (1.0 - sigmoidValueForFPrime);
}

double nLayer::theta(double* layer, int layerLength, double* weights)
{
    double thetaSum;
    int thetaIterator;

    for (thetaSum = 0.0, thetaIterator = 0; thetaIterator < layerLength; thetaIterator++)
    {
        thetaSum += layer[thetaIterator] * weights[thetaIterator];
    }

    return thetaSum;
}

double nLayer::randomize(double low, double high)
{
    std::random_device(rd);
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(low, high);
    return dis(gen);
}

//note: becuase this code is not copied 1 for 1, it is likely to have many errors
void nLayer::setTruthTableFromFile()
{
    std::ifstream istr(truthFile);

    int temp;
    istr >> temp;
    if (temp != caseNum) 
    {
        std::cerr << "issue with caseNum matching" << std::endl;
        caseNum = temp;
    }
    std::string line;
    std::getline(istr, line); //clear end of line after the istream

    std::string token;
    for (int caseIterator = 0; caseIterator < caseNum; ++caseIterator)
    {
        if (!istr.good())
        {
            std::cerr << "incorrect number of lines for the specified caseNum" << std::endl;
            exit(1);
        }

        std::getline(istr, line);
        std::stringstream stream(line);

        for (int caseInput = 0; caseInput < nodeNum[ACTIVATION_LAYER]; ++caseInput)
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

        for (int caseOutput = 0; caseOutput < nodeNum[outputLayer]; ++caseOutput)
        {
            stream >> token;

            casesOutput[caseIterator][caseOutput] = std::stod(token);
        }
    }
}

void nLayer::setNetworkConfigurationFromFile()
{
    int n;
    std::string currentLine;
    std::string token, value;

    std::ifstream istr(configFile);

    if (!istr)
    {
        std::cerr << "invalid configuration file: " << configFile << std::endl;
        exit(1);
    }

    while (istr)
    {
        std::getline(istr, currentLine);

        if (currentLine.find("//") == std::string::npos)
        {
            if (currentLine.find("/*") != std::string::npos)
            {
                while (currentLine.find("*/") == std::string::npos)
                {
                    std::getline(istr, currentLine);
                }
                std::getline(istr, currentLine);
            }

            token = currentLine.substr(0, 2);
            value = currentLine.substr(4);

            if (token == "#0")
            {
                layerNum = 1;
                for (int dashCounter = 0; dashCounter < value.size(); ++dashCounter)
                {
                    if (value[dashCounter] == '-')
                        ++layerNum;
                }
                nodeNum = new int[layerNum];

                n = 0;
                while(value.find_first_of('-') != std::string::npos)
                {
                    nodeNum[n] = std::stoi(value.substr(0, value.find_first_of('-')));
                    ++n;
                    value = value.substr(value.find_first_of('-') + 1);
                }
                nodeNum[layerNum - 1] = std::stoi(value);

                outputLayer = layerNum - 1;
            }
            else if (token == "#1")
            {
                if (value.find("true") != std::string::npos)
                    isTraining = true;
                else if (value.find("false") != std::string::npos)
                    isTraining = false;
                else 
                {
                    std::cerr << "configuration does not specify whether to train or not" << std::endl;
                    exit(1);
                }
            }
            else if (token == "#2")
            {
                if (value.find("true") != std::string::npos)
                    randomizeVar = true;
                else if (value.find("false") != std::string::npos)
                    randomizeVar = false;
                else
                {
                    std::cerr << "configuration does not specify whether to randomize or not" << std::endl;
                    exit(1);
                }
            }
            else if (token == "#3")
            {
                highRan = std::stod(value);
            }
            else if (token == "4")
            {
                lowRan = std::stod(value);
                if (lowRan > highRan)
                {
                    std::cerr << "low randomize bound is higher than the high bound" << std::endl;
                    exit(1);  
                }
            }
            else if (token == "#5")
            {
                weightFile = value;
            }
            else if (token == "#6")
            {
                if (value.find("true") != std::string::npos)
                    isSavingWeights = true;
                else if (value.find("false") != std::string::npos)
                    isSavingWeights = false;
                else
                {
                    std::cerr << "configuration does not specify whether to save weights or not" << std::endl;
                    exit(1);
                }
            }
            else if (token == "#7")
            {
                truthFile = value;
            }
            else if (token == "#8")
            {
                lambda = std::stod(value);
            }
            else if (token == "#9")
            {
                maxIterations = std::stoi(value);
                if (maxIterations < 0)
                {
                    std::cerr << "configuration specifies negative iterations" << std::endl;
                    exit(1);
                }
            }
            else if (token == "#a")
            {
                errorThreshold = std::stod(value);

                if (errorThreshold <= 0)
                {
                    std::cerr << "configuration specifies negative (impossible) error" << std::endl;
                    exit(1);
                }
            }
            else if (token == "#b")
            {
                keepAlive = std::stoi(value);

                if (keepAlive < 0)
                {
                    std::cerr << "set alive has been set to below zero, will be set to zero instead" << std::endl;
                    keepAlive = 0;
                }
            }
            //note: code for the java project has a check for the format of the truth table file, but since this function is called directly before the setTruthTable from configuration, that should catch all possible errors
        }
    }

    std::ifstream istr2(truthFile);
    int temp;
    if (istr2) 
    {
        istr2 >> temp;
        caseNum = temp;
    }
}

void nLayer::destroy()
{
    int n, k, j;

    if (isTraining)
    {
        for (n = ACTIVATION_LAYER + 1; n < layerNum - 1; n++)
        {
            delete[] thetaValues[n];
            delete[] psi[n];
        }

        delete[] thetaValues;
        delete[] psi;
    }

    for (n = 0; n < layerNum - 1; n++)
    {
        for (j = 0; j < nodeNum[n + 1]; j++)
        {
            delete[] w[n][j];
        }
        delete[] w[n];
    }
    delete[] w;

    delete[] nodeNum;
    
    for (n = 0; n < caseNum; ++n)
    {
        delete[] casesInput[n];
        delete[] casesOutput[n];
    }
    delete[] casesInput;
    delete[] casesOutput;

    for (n = 0; n < layerNum; ++n)
    {
        delete[] a[n];
    }
    delete[] a;

}