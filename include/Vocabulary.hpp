#ifndef VOCABULARY_HPP
#define VOCABULARY_HPP

#include <string>
#include <unordered_map>
#include <vector>

class Vocabulary {
public:
    void addToken(const std::string& token);
    void buildAndFilter(int maxFeatures);
    int getID(const std::string& token);
    int size() const { return wordToID.size(); }
    void save(const std::string& filename);
    void load(const std::string& filename);

private:
    std::unordered_map<std::string, int> wordCounts;
    std::unordered_map<std::string, int> wordToID;   
    int nextID = 0;
};

#endif