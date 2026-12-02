#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>

std::string fileToString(const std::string filePath)
{
    std::ifstream file(filePath);

    std::string line;
    std::getline(file, line);
    return line;
}

int distanceTraveled(std::string instructions)
{
    const std::string waypoints = "roygbv";
    int distance = 0;
    int currentIndex = 1; //If at r you must travel all the around to get back to r
    
    for(int i = 0 ; i < instructions.size() ; ++i)
    {
        bool found = false;
        for(currentIndex ; !found ; ++currentIndex, ++distance)
        {
            if(currentIndex >= waypoints.size())
            {
                currentIndex = 0;
            }
            
            if(instructions.at(i) == waypoints.at(currentIndex))
            {
                found = true;
            }
        }
    }

    return distance;
}

//Using a weight map, rearrange the instructions so that you always take the longest path
void rearrangeProgram(std::string& instructions)
{
    static const std::unordered_map<char, int> waypointsWeight = {{'r',5},{'o',0},{'y',1},{'g',2},{'b',3},{'v',4}};

    std::sort(instructions.begin(), instructions.end(), [](char a, char b) 
    {
            return waypointsWeight.at(a) > waypointsWeight.at(b);
    });
}

int main() 
{
    std::string instructions = fileToString("example.txt");

    //Part 1
    std::cout << "Distance: " << distanceTraveled(instructions) << std::endl;

    //Part 2
    rearrangeProgram(instructions);
    std::cout << "Distance: " << distanceTraveled(instructions) << std::endl;

    return 0; 
}
