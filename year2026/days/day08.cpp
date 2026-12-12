#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdfloat>
#include <cmath>

// Compute the predecessor position of position x
uint64_t step_back(uint64_t x) // x = p - s
{
    std::float64_t xf = static_cast<std::float64_t>(x);

    // Find smallest n such that n * (n + 1) / 2 = N >= x
    std::float64_t nf = (-1.0 + std::sqrt(1.0 + 8.0 * xf)) / 2.0;
    uint64_t n = static_cast<uint64_t>(std::ceil(nf));
    uint64_t N = n * (n + 1) / 2;

    return n + (N - x);
}

// Reduce position p to its corresponding position in the initial seed
// of length s, by repeatedly computing its predecessor.
uint64_t reduce(uint64_t p, uint64_t s)
{
    while (p > s)
        p = step_back(p - s);
    return p;
}

int main()
{
    // Test input
    // std::string seed = "abcde";
    // size_t password_start = 60;
    // size_t password_length = 8;

    // True input
    std::string seed = "tgvndjps";
    size_t password_start = 1404;
    size_t password_length = 16;

    size_t password_end = password_start + password_length;

    
    // PART 1
    // Expand seed until it contains the entire password
    // Rule:
    // On each step N (starting with N=1), find the N letters that start 
    // from the Nth letter in the string, and copy those letters in the 
    // reverse order to the end of the string.
    std::string sequence = seed;
    size_t n = 1;
    while (sequence.size() < password_end)
    {
        std::string subsequence = sequence.substr(n-1, n);
        std::reverse(subsequence.begin(), subsequence.end());
        sequence += subsequence;
        n++;
    }
    std::string part1 = sequence.substr(password_start-1, password_length);
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    // For each character in the password, compute its location in the 
    // starting seed and fetch the charactor from there.
    std::string part2;
    for (size_t i = password_start; i < password_end; i++)
    {
        const uint64_t N = 100'000'000'000'000;
        uint64_t p = N + i;
        size_t p0 = reduce(p, seed.size());
        part2 += seed[p0 - 1];
    }
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
