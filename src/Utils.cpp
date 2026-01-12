#include "Utils.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>

namespace Utils {

    const std::unordered_set<std::string> STOPWORDS = {
        "a", "about", "above", "after", "again", "against", "all", "am", "an", "and", 
        "any", "are", "as", "at", "be", "because", "been", "before", "being", "below", 
        "between", "both", "but", "by", "can", "did", "do", "does", "doing", "don", 
        "down", "during", "each", "few", "for", "from", "further", "had", "has", 
        "have", "having", "he", "her", "here", "hers", "herself", "him", "himself", 
        "his", "how", "i", "if", "in", "into", "is", "it", "its", "itself", "just", 
        "me", "more", "most", "my", "myself", "now", "of", "off", "on", "once", 
        "only", "or", "other", "our", "ours", "ourselves", "out", "over", "own", 
        "s", "same", "she", "should", "so", "some", "such", "t", "than", "that", 
        "the", "their", "theirs", "them", "themselves", "then", "there", "these", 
        "they", "this", "those", "through", "to", "too", "under", "until", "up", 
        "very", "was", "we", "were", "what", "when", "where", "which", "while", 
        "who", "whom", "why", "will", "with", "you", "your", "yours", "yourself", 
        "yourselves"
    };    

    std::string toLower(const std::string& text) {
        std::string result = text;
        std::transform(result.begin(), result.end(), result.begin(),[](unsigned char c) { 
            return std::tolower(c); 
        });
        return result;
    }

    std::string removePunctuation(const std::string& text) {
        std::string result;
        for (char c : text) {
            if (std::isalpha(c) || std::isspace(c)) {
                result += c;
            } else {
                result += ' ';
            }
        }
        return result;
    }

    std::vector<std::string> tokenize(const std::string& text) {
        std::vector<std::string> tokens;
        std::stringstream ss(text);
        std::string word;

        while (ss >> word) {
            if (word.length() <= 1 && word != "i") continue;
            if (STOPWORDS.find(word) != STOPWORDS.end()) {
                continue;
            }
            tokens.push_back(word);
        }
        return tokens;
    }

    std::vector<std::string> generateBigrams(const std::vector<std::string>& tokens) {
        std::vector<std::string> bigrams;
        if (tokens.empty()) return bigrams;
        for (size_t i = 0; i < tokens.size() - 1; ++i) {
            std::string bigram = tokens[i] + "_" + tokens[i+1];
            bigrams.push_back(bigram);
        }
        return bigrams;
    }

    std::vector<std::string> preprocess(const std::string& text) {
        std::string cleaned = toLower(text);
        cleaned = removePunctuation(cleaned);
        std::vector<std::string> unigrams = tokenize(cleaned);
        std::vector<std::string> bigrams = generateBigrams(unigrams);
        unigrams.insert(unigrams.end(), bigrams.begin(), bigrams.end());
        return unigrams;
    }

}
