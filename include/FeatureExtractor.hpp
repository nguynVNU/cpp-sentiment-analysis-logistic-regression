#ifndef FEATUREEXTRACTOR_HPP
#define FEATUREEXTRACTOR_HPP

#include <vector>
#include <map>
#include "Vocabulary.hpp"
#include "SparseVector.hpp"
#include "Utils.hpp"

class FeatureExtractor {
private:
    Vocabulary& vocab;

public:
    FeatureExtractor(Vocabulary& v) : vocab(v) {}
    SparseVector extract(const std::string& text) {
        std::vector<std::string> tokens = Utils::preprocess(text); 
        std::map<int, double> counts;
        for (const auto& token : tokens) {
            int id = vocab.getID(token);
            if (id != -1) {
                counts[id] += 1.0;
            }
        }
        SparseVector x;
        for (const auto& pair : counts) {
            x.push_back({pair.first, pair.second});
        }
        return x;
    }
};

#endif