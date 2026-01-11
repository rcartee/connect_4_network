#ifndef __network_h__
#define __network_h__

#include <string>

class Network
{
public:
    Network() {};
    Network(int layers, int* nodes, double high, double low, double highB, double lowB); //default constructor, autogenerates
    Network(const Network& other);
    void mutateNetwork();

    void saveWeights(const std::string& weightFile);
    void loadWeights(const std::string& weightFile);    
    void copyWeights(const Network& other);

    double* run(double* inputArray);

    ~Network() {destroy();};
    void destroy();

    int getInputSize();
    int getOutputSize();

    void construct(int layers, int* nodes, double high, double low, double highB, double lowB);
private:

    double** a; 
    double*** w;
    double*** b;
    int layerNum;
    int* nodeNum;

    double lowRan;
    double highRan;
    double lowBias;
    double highBias;
    
    double activationFunction(const double& in);
    double unboundedActivationFunction(const double& in);
    void mutate(double& in);
    double randomize(const double& high, const double& low);
    double layerSum(double* layer, int layerLength, double* weights, double* biases);
};

#endif