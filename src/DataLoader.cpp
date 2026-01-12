#include "../include/DataLoader.hpp"

DataLoader::DataLoader(const std::string& filepath) {
    file.open(filepath);
}

DataLoader::~DataLoader() {
    if (file.is_open()) file.close();
}

bool DataLoader::getNextExample(RawData& data) {
    std::string line;
    if (std::getline(file, line)) {
        if (line.empty()) return false;
        if (line.find("__label__2") == 0) {
            data.label = 1;
            data.text = line.substr(11);
        } else if (line.find("__label__1") == 0) {
            data.label = 0;
            data.text = line.substr(11);
        }
        return true;
    }
    return false;
}