#include <iostream>
#include "WordFrequency.h"

int main()
{
    // Using the relative path for file 
    std::string file1 = "../sample/file1.rtf";
    std::string file2 = "../sample/file1.rtf";

    WordFrequency wf(file1, file2);

    int topN;

    std::cout << "Enter Top N words to display: ";
    std::cin >> topN;

    wf.processFiles(topN);

    return 0;
}