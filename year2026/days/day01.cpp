#include <iostream>
#include <map>
#include <vector>
#include <algorithm>

int main()
{
    std::map<int, int> multiplicities;
    
    int n;
    while (std::cin >> n)
        multiplicities[n]++;
        
    std::vector<std::pair<int, int>> data(multiplicities.begin(), multiplicities.end());
    
    std::sort(data.begin(), data.end(), 
    [](const auto &a, const auto &b) {return a.second < b.second;});
    
    // PART 1
    n = data.size();
    int part1 = data[n-3].first * data[n-2].first * data[n-1].first;
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    int part2 = data[0].first * data[1].first * data[2].first;
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
