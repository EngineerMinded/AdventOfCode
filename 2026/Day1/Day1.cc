// Advent of Code 2026 : Day 1
// Wayne Mack
#include <iostream>
#include <fstream>
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define INPUT_FILE "puzzle.txt"

class Container{
    public:
    int identification;
    int quantity;

    Container(int id) {
        this->identification = id;
        this->quantity = 1;
    };
};

vector<Container> containers;

void getContainerData(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file)
    {
        std::cerr << "Failed to open file: " << filename << '\n';
        return;
    }

    int value;

    while (file >> value)
    {
        for (Container& container : containers) {
            if (container.identification == value) {
                container.quantity++;
                goto next_value; // Skip adding a new container
            }
        }
            containers.push_back(Container(value));
            next_value:
    }
}
void multiplyTop3containerIdentifications()
{
    if (containers.size() < 3) {
        std::cerr << "Not enough containers to multiply top 3 identifications.\n";
        return;
    }

    // Sort containers by quantity in descending order
    std::sort(containers.begin(), containers.end(), [](const Container& a, const Container& b) {
        return a.quantity > b.quantity;
    });

    int product = containers[0].identification * containers[1].identification * containers[2].identification;
    std::cout << "Product of top 3 container identifications: " << product << '\n';

    int leastProduct = containers[containers.size() - 1].identification * containers[containers.size() - 2].identification * containers[containers.size() - 3].identification;
    std::cout << "Product of least 3 container identifications: " << leastProduct << '\n';
}

int main()
{
    getContainerData(INPUT_FILE);
    multiplyTop3containerIdentifications();
    return 0;
}   

