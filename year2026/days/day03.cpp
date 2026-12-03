#include <iostream>
#include <unordered_set>
#include <complex>

const std::complex<int> I(0, 1);

struct ComplexHash {
    size_t operator()(const std::complex<int>& c) const {
        size_t h1 = std::hash<int>()(c.real());
        size_t h2 = std::hash<int>()(c.imag());
        return h1 ^ (h2 << 1);
    }
};

using Data = std::unordered_set<std::complex<int>, ComplexHash>;

bool is_square(const Data& trees, std::complex<int> pos, std::complex<int> delta)
{
    for (int i = 0; i < 4; ++i)
    {
        if (!trees.contains(pos))
            return false;
        pos += delta;
        delta *= I;
    }
    return true;
}

int main()
{
    Data trees;
    
    std::string line;
    std::complex<int> pos(0, 0);
    while (std::getline(std::cin, line))
    {
        for (char c : line)
        {
            if (c == '#')
                trees.insert(pos);
            pos += 1;
        }
        pos = I * (pos.imag() + 1);
    }

    int part1 = 0;
    int part2 = 0;

    for (const auto& pos1 : trees)
    {
        for (const auto& pos2 : trees)
        {
            std::complex<int> delta = pos2 - pos1;
            if (delta.real() <= 0 || delta.imag() < 0)
                continue;
            
            if (is_square(trees, pos1, delta))
            {
                if (delta.imag() == 0)
                    part1++;
                part2++;
            }    
        }
    }

    // PART 1
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
