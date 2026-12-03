#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <utility> 

// Given the Elves forest map, we can convert it to something our rc cars can understand
std::vector<std::string> fileToGrid(const std::string filePath)
{
    std::ifstream file(filePath);

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    return lines;
}

// The Elves have made an "automated RC" car to help them determine artifitial forests!
// Using the instruction set below, this car can find straight squares made by trees starting at a given tree.
int squareHunter(std::vector<std::string>& treeMap, const int firstRow, const int firstCol, const char tree)
{
    int found = 0;
    for(int col = firstCol + 1 ; col < treeMap.at(firstRow).size() ; ++col)
    {
        int sideDistance = col -firstCol;
        int bottomRow = firstRow + sideDistance;
        if(treeMap.at(firstRow).at(col) == tree)
        {
            if(treeMap.size() > bottomRow && 
               treeMap.at(bottomRow).at(firstCol) == tree && 
               treeMap.at(bottomRow).at(col) == tree)
            {
                ++found;
            }
        }
    }
    
    return found;
}

// Turns out when planting these trees the Elves did not have to plant on a fixed grid!
// Using this instruction set below, a second RC car can find diagonal tree squares in the forest.
int diagSquareHunter(std::vector<std::string>& treeMap, const int firstRow, const int firstCol, const char tree)
{
    int found = 0;
    for (int row = firstRow + 1; row < treeMap.size(); ++row)
    {
        // Fun accident I found! If you make this col = firstCol instead, You will count straight squares as well!
        // This happens because at the top right of the square you can go "stright down"
        for (int col = firstCol + 1 ; col < treeMap.at(row).size(); ++col)
        {
            if(treeMap.at(row).at(col) == tree)
            {
                int distanceCol = col - firstCol;
                int distanceRow = row - firstRow;

                std::pair<int, int> corner1 = {row + distanceCol , col - distanceRow};
                std::pair<int, int> corner2 = {corner1.first - distanceRow , corner1.second - distanceCol};

                if(corner1.first >= 0  && treeMap.size() > corner1.first && 
                   corner2.first >= 0  && treeMap.size() > corner2.first && 
                   corner1.second >= 0 && treeMap.at(corner1.first).size() > corner1.second && 
                   corner2.second >= 0 && treeMap.at(corner2.first).size() > corner2.second && 
                   treeMap.at(corner1.first).at(corner1.second) == tree && 
                   treeMap.at(corner2.first).at(corner2.second) == tree)
                {
                    ++found;
                }
            }
        }
    }
    
    return found;
}

int main() 
{
    std::vector<std::string> treeMap = fileToGrid("example.txt");
    const char tree = '#';

    int squares = 0;
    int diagSquares = 0;

    // The Elves are going to walk the forest and drop their cars at every tree
    for(int row = 0 ; row < treeMap.size() ; ++row)
    {
        for(int col = 0 ; col < treeMap.at(row).size() ; ++col)
        {
            if(treeMap.at(row).at(col) == tree)
            {
                squares += squareHunter(treeMap, row, col, tree); //RC car SquareHunterV1
                diagSquares += diagSquareHunter(treeMap, row, col, tree); //RC car SquareHunterV2
            }
        }
    }

    std::cout << "Total squares Part1: " << squares << std::endl;;
    std::cout << "Total squares Part2: " << squares + diagSquares << std::endl;

    return 0;
}
