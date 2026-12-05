#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <set>

// Given the Elves forest map, we can convert it to something our rc cars can understand
std::vector<std::string> fileToGrid(const std::string filePath)
{
    std::ifstream file(filePath);

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) 
    {
        lines.push_back(line);
    }

    return lines;
}

// Ensures that string contains all unique chars to be valid
int countMissing(const std::string& str, const std::set<char>& vars) 
{
    int missing = 0;
    for (char ch : vars) 
    {
        if (str.find(ch) == std::string::npos) 
        {
            missing++;
        }
    }

    return missing;
}

// Build every possibility given a set of characters and the length you want a string
std::vector<std::string> getAllPossibleCombos(const std::set<char>& vars, int size) 
{
    std::vector<std::string> results = {""};

    for (int i = 0; i < size; ++i) 
    {
        std::vector<std::string> nextResults;
        int slotsRemaining = size - (i + 1); // Spots left after adding this letter

        for (const std::string& current : results) 
        {
            for (char ch : vars) 
            {
                std::string candidate = current + ch;

                // Only keep this string if the remaining slots can still fit all missing chars
                if (countMissing(candidate, vars) <= slotsRemaining) 
                {
                    nextResults.push_back(candidate);
                }
            }
        }

        results = nextResults;
    }

    return results;
}

// Walk the instruction set to check valid solution
bool checkForRepeating(const std::string& instruction, const std::string& substring)
{
    int subIndex = 0;

    for(int i = 0 ; i < instruction.size() ; ++i, ++subIndex)
    {
        if(subIndex == substring.size())
        {
            subIndex = 0;
        }

        if(substring.at(subIndex) != instruction.at(i) &&
           instruction.at(i) != '?')
        {
            return false;
        }
    }

    return true;
}

int brute(const std::vector<std::string>& instructionSet)
{
    int total = 0;
    
    for(int i = 0 ; i < instructionSet.size() ; ++i)
    {
        std::string instruction = instructionSet.at(i);
        std::set<char> unique;

        for(int j = 0 ; j < instruction.size() ; ++j)
        {
            unique.insert(instruction.at(j));
        }
        unique.erase('?'); // ? is blank not valid solution

        // if all ?s then 1 instruction
        if(unique.empty())
        {
            total += 1;
            continue;
        }

        // set gives min, build all combos until full instruction is only possible
        bool foundAny = false;
        for(int j = unique.size() ; j < instruction.size(); ++j)
        {
            std::vector<std::string> combos = getAllPossibleCombos(unique, j);
            bool found = false;
            for(auto subString : combos)
            {
                if(checkForRepeating(instruction, subString))
                {
                    found = true;
                    break;
                }
            }

            if(found)
            {
                total += j;
                foundAny = true;
                break;
            }

        }

        // no shorter repeat works, so the full instruction is the min
        if(!foundAny)
        {
            total += instruction.size();
        }
    }

    return total;
}

// given a size, calculate if a substring can repeat
bool checkWindow(const std::string& instruction, int windowSize)
{
    for(int i = 0 ; i < windowSize ; ++i)
    {
        char key = instruction.at(i);
        for(int j = i ; j < instruction.size() ; j+=windowSize)
        {
            if(key != instruction.at(j))
            {
                if(instruction.at(j) == '?') //wildcard can be anything
                {
                    continue;
                }
                else if(key == '?') //grab first non wildcard to check rest
                {
                    key = instruction.at(j);
                    continue;
                }

                //Does not match
                return false;
            }
        }

    }
    
    return true;
}

// slide up on size of substrings and check repeating
int slidingWindow(const std::string& instruction) 
{
    for(int i = 1 ; i < instruction.size(); ++i)
    {
        if(checkWindow(instruction, i))
        {
            return i;
        }
    }

    return instruction.size();
}

int main() 
{
    std::vector<std::string> instructionSet = fileToGrid("example.txt");

    // Part 1
    std::cout << "Part 1: " << brute(instructionSet) << std::endl;

    // Part 2
    std::string newInstruction = "";
    for(int i = 0 ; i < instructionSet.size() ; ++i)
    {
        newInstruction += instructionSet.at(i);
    }
    std::cout << "Part 2: "<< slidingWindow(newInstruction) << std::endl;

    return 0;
}
