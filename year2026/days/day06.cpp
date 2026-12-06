#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <map>
#include <regex>
#include <cmath>
#include <complex>

using Coordinate = std::complex<int>;
using Grid = std::map<int, Coordinate>;
using Graph = std::map<int, std::unordered_set<int>>;

const Coordinate I{0, 1};

Coordinate compute_position(const std::vector<Coordinate> &known)
{
    // Edge: A node with only one known neighbour.
    if (known.size() == 1)
    {
        Coordinate p = known[0];
        if (p.real() == 0) return p + I;
        if (p.imag() == 0) return p + 1;
    }
    // Internal: A node with two known neighbours.
    if (known.size() == 2)
    {
        return {
            std::max(known[0].real(), known[1].real()),
            std::max(known[0].imag(), known[1].imag())
        };
    }
    // Should never reach here if the graph is a valid grid.
    throw std::runtime_error("Invalid number of predecessors");
}

Grid compute_grid(const Graph &graph)
{
    // Find any corner in the grid (a node with exactly 2 neighbours)
    auto corner = std::find_if(graph.begin(), graph.end(),
        [](const auto &entry) { return entry.second.size() == 2; });
    if (corner == graph.end())
        throw std::runtime_error("No grid corner found");

    // Give initial coordinates to the corner and its two neighbours.
    // This defines a consistent coordinate system on the grid.
    auto neighbour = corner->second.begin();
    Grid grid{
        {corner->first, {0, 0}},
        {*neighbour++, {0, 1}},
        {*neighbour, {1, 0}}
    };

    // Expand the grid by assigning coordinates by BFS from the corner.
    std::unordered_set<int> frontier = corner->second;
    while (!frontier.empty())
    {
        std::unordered_set<int> next;
        for (int id : frontier)
        {
            std::vector<Coordinate> known_neighbour_coords;
            for (int neighbour : graph.at(id))
            {
                if (grid.contains(neighbour))
                    known_neighbour_coords.push_back(grid[neighbour]);
                else
                    next.insert(neighbour);
            }

            // Skip needed for the first iteration where coordinates
            // already have been assigned.
            if (grid.contains(id))
                continue;
            grid[id] = compute_position(known_neighbour_coords);
        }
        
        frontier = std::move(next);
    }
    return grid;
}

int main()
{
    Graph graph;

    // Build graph from input
    std::string line;
    std::regex re(R"((\d+)-(.+))");
    while (std::getline(std::cin, line))
    {
        std::smatch match;
        std::regex_match(line, match, re);
        
        int a = std::stoi(match[1].str());
        std::stringstream neighbours(match[2].str());
        
        std::string number;
        while (std::getline(neighbours, number, ','))
        {
            int b = std::stoi(number);
            graph[a].insert(b);
            graph[b].insert(a);
        }
    }

    // Compute grid positions for each point in the graph
    Grid grid = compute_grid(graph);
    
    // PART 1
    // Find the id of the central node
    int n = std::sqrt(graph.size());
    Coordinate center(n / 2, n / 2);
    
    int part1 = -1;
    for (const auto &[key, coord] : grid)
    {
        if (coord == center)
        {
            part1 = key;
            break;
        }
    }
    
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    // Determine the true coordinate system from the given reference points.
    std::vector<Coordinate> us = {grid[1], grid[2], grid[3], grid[2026]};
    std::vector<Coordinate> vs = {{47, 30}, {29, 59}, {56, 35}};

    // Try all the 8 elements of the dihedral group (symmetries of the square)
    bool solved = false;
    for (size_t i = 0; i < 2 && !solved; i++)
    {
        // Mirroring
        for (auto &p : us)
            p = std::conj(p);
        for (size_t j = 0; j < 4 && !solved; j++)
        {
            // Rotation by 90 degrees
            for (auto &p : us)
                p = I * p;
            
            // Translation to match the first point
            Coordinate delta = vs[0] - us[0];
            for (auto &p : us)
                p = p + delta;
            
            // Check if transform reconstructs the true coordinates
            solved = std::equal(vs.begin(), vs.end(), us.begin());
        }
    }

    // Should never happen for valid inputs
    if (!solved)
        throw std::runtime_error("Something went wrong!");

    Coordinate u = us[3];
    std::string part2 = std::to_string(u.real()) + "," + std::to_string(u.imag());
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
