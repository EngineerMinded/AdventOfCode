// Wayne Mack
// Advent of Code 2026 - Day 4


#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

#define FILE_NAME "puzzle.txt"


std::vector<std::string> ReadLines()
{
    std::vector<std::string> lines;
    std::ifstream file(FILE_NAME);

    if (!file.is_open())
        return lines; // Return empty vector if file cannot be opened

    std::string line;
    while (std::getline(file, line))
    {
        lines.push_back(line);
    }

    return lines;
}

int MinRepeatingPattern(const std::string& s)
{
    const int n = static_cast<int>(s.size());

    // Collect letters that already exist in the string.
    std::unordered_set<char> validLetters;
    for (char c : s)
    {
        if (c != '?')
            validLetters.insert(c);
    }

    // Try pattern lengths from smallest to largest.
    for (int len = 1; len <= n; ++len)
    {
        std::string pattern(len, '?');
        bool valid = true;

        // Determine what character each pattern position must be.
        for (int i = 0; i < n && valid; ++i)
        {
            if (s[i] == '?')
                continue;

            int p = i % len;

            if (pattern[p] == '?')
            {
                pattern[p] = s[i];
            }
            else if (pattern[p] != s[i])
            {
                valid = false;
            }
        }

        if (!valid)
            continue;

        // Fill unresolved pattern positions with any existing letter.
        char fill = validLetters.empty() ? 'a' : *validLetters.begin();

        for (char& c : pattern)
        {
            if (c == '?')
                c = fill;
        }

        // Verify pattern can generate the string.
        for (int i = 0; i < n && valid; ++i)
        {
            if (s[i] != '?' && s[i] != pattern[i % len])
                valid = false;
        }

        if (valid)
            return len;
    }

    return n;
}

std::string CombineLines(const std::vector<std::string>& lines)
{
    std::string result;

    for (const auto& line : lines)
    {
        result += line;
    }
    return result;
}

int main()
{
    std::vector<std::string> lines = ReadLines();

    int part1 = 0;

    for (const std::string& line : lines)
    {
        part1 += MinRepeatingPattern(line);
    }
    std::cout << "Part 1: " << part1 << std::endl;  // Part One Answer
    std::string combined = CombineLines(lines);
    int part2 = MinRepeatingPattern(combined);
    std::cout << "Part 2: " << part2 << std::endl; // Part Two Answer
    return 0;
}

