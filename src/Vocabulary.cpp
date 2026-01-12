#include "../include/Vocabulary.hpp"
#include <fstream>
#include <algorithm>
#include <iostream>

void Vocabulary::addToken(const std::string& token) {
    wordCounts[token]++;
}

void Vocabulary::buildAndFilter(int maxFeatures) {
    std::vector<std::pair<std::string, int>> vec(wordCounts.begin(), wordCounts.end());
    std::sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    wordToID.clear();
    nextID = 0;
    int limit = std::min((int)vec.size(), maxFeatures);
    for (int i = 0; i < limit; ++i) {
        wordToID[vec[i].first] = nextID++;
    }
    wordCounts.clear();
}

int Vocabulary::getID(const std::string& token) {
    auto it = wordToID.find(token);
    return (it != wordToID.end()) ? it->second : -1;
}

void Vocabulary::save(const std::string& filename) {
    std::ofstream outFile(filename);
    for (auto const& [word, id] : wordToID) {
        outFile << id << " " << word << "\n";
    }
}

void Vocabulary::load(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "Khong the mo file tu dien: " << filename << std::endl;
        return;
    }

    wordToID.clear();
    int id;
    std::string word;
    while (inFile >> id >> word) {
        wordToID[word] = id;
    }
    nextID = wordToID.size();
    inFile.close();
}