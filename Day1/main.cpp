#include <iostream>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

std::vector<int> fileToList(const std::string filePath)
{
    std::ifstream file(filePath);

    std::vector<int> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(std::stoi(line));
    }

    return lines;
}

std::vector<int> threeLargest(const std::vector<int> numberList)
{
    std::unordered_map<int, int> numberMap;
    std::vector<int> top3;

    for(int i = 0 ; i < numberList.size() ; ++i)
    {
        int currentNumber = numberList.at(i);
        numberMap[currentNumber]++;
        
        if (std::find(top3.begin(), top3.end(), currentNumber) == top3.end()) 
        {
            top3.push_back(currentNumber);
            std::sort(top3.begin(), top3.end(), [&](const int& a, const int& b) 
            {
                return numberMap.at(a) > numberMap.at(b);
            });

            if(top3.size() > 3)
            {
                top3.pop_back();
            }
        }
    }

    return top3;
}

std::vector<int> threeSmallest(const std::vector<int>& numberList)
{
    // Count everything first...
    static std::unordered_map<int, int> numberMap;
    for (int n : numberList)
    {
        numberMap[n]++;
    }

    std::vector<int> keys;
    for (const auto& entry : numberMap)
    {
        keys.push_back(entry.first);
    }

    std::sort(keys.begin(), keys.end(), [](int a, int b) 
    {
        return numberMap[a] < numberMap[b];
    });

    return {keys.at(0), keys.at(1), keys.at(2)};
}

void printAnswer(std::vector<int> vec)
{
    std::cout << "Answer: " 
              << vec.at(0) 
              << " * " << vec.at(1) 
              << " * " << vec.at(2) << 
              " = " << vec.at(0) * vec.at(1) * vec.at(2) << std::endl;
}

int main() 
{
     const std::vector<int> input = fileToList("example.txt");

    //Part 1
    std::vector<int> largest = threeLargest(input);
    printAnswer(largest);

    //Part 2
    std::vector<int> smallest = threeSmallest(input);
    printAnswer(smallest);

    return 0;
}
