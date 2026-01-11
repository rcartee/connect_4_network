#ifndef __nLayer_h__
#define __nLayer_h__

#include <string>

class nLayer
{
public:
    nLayer(const std::string& fileName);
    const double* run(const double*  input, int size);
    void train();
    void saveWeights(const std::string& fileName);
    void loadWeights(const std::string& fileName);
    ~nLayer() {destroy();};

private:
    void setConfigurationParameters();
    void reportResults();
    void printCaseResults(int caseNumber, double* runOutput);
    void echoConfigurationParameters();
    void allocateMemoryForTheArrays();
    void populateTheArrays();
    double* run();
    double* runTraining(int caseNumber);
    double averageError();
    double activationFunction(double number);
    double sigmoid(double number);
    double fPrimeOfTheta(double theta);
    double sigmoidPrime(double theta);
    double theta(double*  layer, int layerLength, double*  weights);
    double randomize(double low, double high);
    void setTruthTableFromFile();
    void setNetworkConfigurationFromFile();
    void printTime(double seconds);

    void destroy();

    const int NUM_DIGITS_DISPLAYED = 5;
    const std::string DEFAULT_CONFIG_FILE ="2-5-5-5-3_AND_OR_XOR_configuration_file.txt";

    std::string weightFile;
    std::string truthFile;
    std::string configFile;

    double lambda; 
    int maxIterations;
    double errorThreshold;
    int keepAlive;

    bool randomizeVar;
    double highRan;
    double lowRan;

    int layerNum;
    int* nodeNum;
    double** a;
    int outputLayer;
    const int ACTIVATION_LAYER = 0;

    double*** w;

    double** thetaValues;

    double** psi;

    int currentIterations;
    double errorValue;
    
    double** casesInput;
    double** casesOutput;
    int caseNum;

    bool isTraining;
    bool isSavingWeights;

    const double MILLISECONDS_PER_SECOND = 1000.0;
    const double SECONDS_PER_MINUTE = 60.0;
    const double MINUTES_PER_HOUR = 60.0;
    const double HOURS_PER_DAY = 24.0;
    const double DAYS_PER_WEEK = 7.0;
    static long startTime;
};

#endif