#ifndef LOGISTICREGRESSION_HPP
#define LOGISTICREGRESSION_HPP

#include <vector>
#include <string>
#include "SparseVector.hpp"

class LogisticRegression {
public:
    LogisticRegression(int numFeatures, double learningRate = 0.01);
    double predict(const SparseVector& x);
    void update(const SparseVector& x, int label);
    void saveModel(const std::string& filename);
    void loadModel(const std::string& filename);
    double computeLoss(const SparseVector& x, int label);
private:
    std::vector<double> weights; 
    double bias;               
    double alpha;                
    double sigmoid(double z);
};

#endif