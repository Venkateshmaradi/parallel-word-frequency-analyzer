#ifndef WORDFREQUENCY_H
#define WORDFREQUENCY_H

#include <string>
#include <unordered_map>

class WordFrequency
{
public:
    WordFrequency(const std::string& file1,
                  const std::string& file2);

    void processFiles(int topN);

private:
    std::string filePath1;
    std::string filePath2;

    static std::string cleanWord(const std::string& word);
    static std::string removeRTFFormatting(const std::string& content);

    static std::unordered_map<std::string, int>
    processSingleFile(const std::string& filename);
};

#endif