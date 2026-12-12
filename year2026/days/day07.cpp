#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <complex>
#include <unordered_set>

using Coordinate = std::complex<int>;
using Cache = std::map<std::string, Coordinate>;
using Data = std::map<std::string, std::vector<std::string>>;

Coordinate coordinate_from_string(const std::string& s)
{
    std::stringstream ss(s);
    int x, y;
    char comma;
    ss >> x >> comma >> y;
    return Coordinate(x, y);
}

Coordinate resolve_coordinate(std::string id, const Data& data, Cache& cache)
{
    if (cache.contains(id))
        return cache[id];
    
    // std::cout << id << "\n";
    std::vector<std::string> args = data.at(id);

    if (args[1] == "at")
    {
        cache[id] = coordinate_from_string(args[2]);
        return cache[id];
    }

    if (args[1] == "between")
    {
        Coordinate c1 = resolve_coordinate(args[2], data, cache);
        Coordinate c2 = resolve_coordinate(args[4], data, cache);
        cache[id] = (c1 + c2) / 2;
        return cache[id];
    }

    if (args[2] == "from")
    {
        Coordinate delta = coordinate_from_string(args[1]);
        Coordinate c = resolve_coordinate(args[3], data, cache);
        cache[id] = c + delta;
        return cache[id];
    }

    if (args[2] == "from-")
    {
        Coordinate delta = coordinate_from_string(args[1]);
        Coordinate c = resolve_coordinate(args[3], data, cache);
        cache[id] = c - delta;
        return cache[id];
    }
    
    throw std::runtime_error("Unknown instruction for id: " + id);
}

int main()
{
    Data instructions;

    std::string line;
    while (std::getline(std::cin, line))
    {
        std::stringstream ss(line);
        std::string id;
        std::getline(ss, id, ' ');
        std::vector<std::string> args;
        std::string arg;
        while (std::getline(ss, arg, ' '))
        {
            args.push_back(arg);
        }

        instructions[id] = args;
    }

    Cache cache;
    
    // PART 1
    std::string shovel = "SHOVEL";
    Coordinate part1 = resolve_coordinate(shovel, instructions, cache);
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    // std::string x = "X";
    // Coordinate part2 = resolve_coordinate(x, instructions, cache);
    // std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
