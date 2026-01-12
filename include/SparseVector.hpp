#ifndef SPARSEVECTOR_HPP
#define SPARSEVECTOR_HPP

#include <vector>

struct FeatureNode {
    int ID;  
    double value;
};

typedef std::vector<FeatureNode> SparseVector;
struct TrainingExample {
    int label;
    SparseVector features;
};

#endif