#ifndef DATALOADER_HPP
#define DATALOADER_HPP

#include <string>
#include <fstream>
#include <vector>

struct RawData {
    int label;
    std::string text;
};

class DataLoader {
public:
    DataLoader(const std::string& filepath);
    ~DataLoader();
    bool getNextExample(RawData& data);
private:
    std::ifstream file;
};

#endif