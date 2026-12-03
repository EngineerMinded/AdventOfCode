// Wayne Mack
// Advent of Code 2026 - Day 2
// Brute force in C++: Because I am fucking stubborn and I wanted to suffer

#include <iostream>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

const int MAX_SIZE = 10000;
#define FILENAME "puzzle.txt"
const char* track = "roygbv";

int getDistance(char* data);
std::vector<std::string> collatePermutations(const std::string& input);
void part2(std::string input);

int main()
{
    char data[MAX_SIZE];
    int count = 0;

    std::ifstream file(FILENAME, std::ios::binary);

    if (!file){
        std::cerr << "Could not open file.\n";
        return 1;
    }

    while (file.get(data[count]) && count < MAX_SIZE - 1){
        count++;
    }

    data[count] = '\0'; // Null-terminate for string-style usage
    file.close();

    // tally numbers here starting at 0
    int part1Count = getDistance(data);
    std::cout << "Part 1 Count: " << part1Count << std::endl;
    part2(data);
    return 0;
}

int getDistance(char* data) {
    int part1Count = 0;
    int index = 0;
    
    for (int c = 0; data[c] != '\0'; c++)
    {
        if (data[c] == track[index]) {
            part1Count+= 6;
        }
        while (data[c] != track[index]) {
            part1Count++;
            if (index >= 5) {
                index = 0;
            }
            else {
                index++;
            }
        } 
    }
    return part1Count;  
}

std::vector<std::string> collatePermutations(const std::string& input){
    std::unordered_map<char, int> freq;

    for (char c : input)
        ++freq[c];

    std::vector<std::pair<char, int>> groups;
    for (const auto& [ch, count] : freq)
        groups.emplace_back(ch, count);

    std::sort(groups.begin(), groups.end());

    std::vector<std::string> results;

    do{
        std::string s;
        for (const auto& [ch, count] : groups)
            s.append(count, ch);

        results.push_back(s);

    } while (std::next_permutation(groups.begin(), groups.end()));

    return results;
}

void part2(std::string input){
    std::vector<std::string> results = collatePermutations(input);
    int highestDistance = 0;
    for ( const std::string& s : results){
        int distance = getDistance(const_cast<char*>(s.c_str()));
        if (distance > highestDistance){
            highestDistance = distance;
        }   
    }
    std::cout << "Highest Distance: " << highestDistance << std::endl;
}
