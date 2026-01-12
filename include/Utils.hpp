#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>
#include <unordered_set>

namespace Utils {
    std::string toLower(const std::string& text);
    std::string removePunctuation(const std::string& text);
    std::vector<std::string> tokenize(const std::string& text);
    std::vector<std::string> preprocess(const std::string& text);
}

#endif
