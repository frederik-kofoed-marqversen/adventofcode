#include <iostream>
#include <map>
#include <string>
#include <vector>

int distance(int from, int to)
{
    // int distance = (to - from + 6) % 6; // Distance modulo 6
    // return (distance + 5) % 6 + 1; // Map 0 to 6
    
    return (to - from + 5) % 6 + 1;
}

int main()
{
    // roygbv
    std::map<char, int> mapping{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    std::vector<int> multiplicities(6, 0);

    std::string line;
    std::cin >> line;
    
    std::vector<int> program;
    for (char c : line)
        program.push_back(mapping.at(c));

    int previous_waypoint = 0;
    int position = 0;
    for (const auto& next_waypoint : program) {
        multiplicities[next_waypoint]++;
        position += distance(previous_waypoint, next_waypoint);
        
        previous_waypoint = next_waypoint;
    }

    // PART 1
    int part1 = position;
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    position = 0;
    previous_waypoint = 0;
    for (const auto& next_waypoint : {0, 5, 4, 3, 2, 1}) {
        if (multiplicities[next_waypoint] == 0)
            continue;
        // Distance to first waypoint of next type
        position += distance(previous_waypoint, next_waypoint);
        // Distance from first to last waypoint of next type
        position += (multiplicities[next_waypoint] - 1) * 6;
        
        previous_waypoint = next_waypoint;
    }
    
    int part2 = position;
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
