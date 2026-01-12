#include "../include/LogisticRegression.hpp"
#include <cmath>
#include <fstream>
#include <iostream>

LogisticRegression::LogisticRegression(int numFeatures, double learningRate) {
    weights.resize(numFeatures, 0.0);
    bias = 0.0;
    alpha = learningRate;
}

double LogisticRegression::sigmoid(double z) {
    if (z < -45.0) return 0.0;
    if (z > 45.0) return 1.0;
    return 1.0 / (1.0 + std::exp(-z));
}

double LogisticRegression::predict(const SparseVector& x) {
    double z = bias;
    for (const auto& node : x) {
        if (node.ID < weights.size()) {
            z += weights[node.ID] * node.value;
        }
    }
    return sigmoid(z);
}

void LogisticRegression::update(const SparseVector& x, int label) {
    double y_hat = predict(x);
    double error = label - y_hat;
    for (const auto& node : x) {
        if (node.ID < weights.size()) {
            weights[node.ID] += alpha * error * node.value;
        }
    }
    bias += alpha * error;
}

void LogisticRegression::saveModel(const std::string& filename) {
    std::ofstream outFile(filename, std::ios::binary);
    outFile.write(reinterpret_cast<char*>(&bias), sizeof(double));
    size_t size = weights.size();
    outFile.write(reinterpret_cast<char*>(&size), sizeof(size_t));
    outFile.write(reinterpret_cast<char*>(weights.data()), size * sizeof(double));
    outFile.close();
}

void LogisticRegression::loadModel(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (inFile.is_open()) {
        inFile.read(reinterpret_cast<char*>(&bias), sizeof(double));
        size_t size;
        inFile.read(reinterpret_cast<char*>(&size), sizeof(size_t));
        weights.resize(size);
        inFile.read(reinterpret_cast<char*>(weights.data()), size * sizeof(double));
        inFile.close();
    }
}

double LogisticRegression::computeLoss(const SparseVector& x, int label) {
    double y_hat = predict(x);
    y_hat = std::max(1e-15, std::min(1.0 - 1e-15, y_hat));
    if (label == 1) return -std::log(y_hat);
    else return -std::log(1.0 - y_hat);
}