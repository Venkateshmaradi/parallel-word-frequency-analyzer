#include "WordFrequency.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <algorithm>
#include <vector>
#include <sstream>
#include <cctype>

// Constructor
WordFrequency::WordFrequency(const std::string& file1,
                             const std::string& file2)
    : filePath1(file1),
      filePath2(file2)
{
}

// Remove punctuation + lowercase
std::string WordFrequency::cleanWord(const std::string& word)
{
    std::string cleaned;

    for (char c : word)
    {
        if (std::isalnum(static_cast<unsigned char>(c)))
            cleaned += std::tolower(static_cast<unsigned char>(c));
    }

    return cleaned;
}

// Basic RTF formatting remover
std::string WordFrequency::removeRTFFormatting(const std::string& content)
{
    std::string result;
    bool inControl = false;

    for (size_t i = 0; i < content.size(); ++i)
    {
        char c = content[i];

        if (c == '{' || c == '}')
            continue;

        if (c == '\\')
        {
            inControl = true;
            continue;
        }

        if (inControl)
        {
            if (c == ' ')
                inControl = false;
            continue;
        }

        result += c;
    }

    return result;
}

// Process one file and return word frequency map
std::unordered_map<std::string, int>
WordFrequency::processSingleFile(const std::string& filename)
{
    std::unordered_map<std::string, int> wordMap;

    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return wordMap;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string content = buffer.str();

    std::string cleanContent = removeRTFFormatting(content);

    std::stringstream textStream(cleanContent);
    std::string word;

    while (textStream >> word)
    {
        std::string cleaned = cleanWord(word);
        if (!cleaned.empty())
            wordMap[cleaned]++;
    }

    return wordMap;
}

// Process both files in parallel
void WordFrequency::processFiles(int topN)
{
    std::unordered_map<std::string, int> map1;
    std::unordered_map<std::string, int> map2;

    std::thread t1([&]() {
        map1 = processSingleFile(filePath1);
    });

    std::thread t2([&]() {
        map2 = processSingleFile(filePath2);
    });

    t1.join();
    t2.join();

    // Merge both maps
    for (const auto& pair : map2)
    {
        map1[pair.first] += pair.second;
    }

    // Move to vector for sorting
    std::vector<std::pair<std::string, int>> wordVector;

    for (const auto& pair : map1)
    {
        if (pair.second > 1)
            wordVector.push_back(pair);
    }

    std::sort(wordVector.begin(), wordVector.end(),
              [](const auto& a, const auto& b)
              {
                  return a.second > b.second;
              });

    std::cout << "\nTop " << topN << " Frequent Words:\n";
    std::cout << "---------------------------------\n";

    int limit = std::min(topN, (int)wordVector.size());

    for (int i = 0; i < limit; ++i)
    {
        std::cout << wordVector[i].first
                  << " : "
                  << wordVector[i].second
                  << std::endl;
    }
}