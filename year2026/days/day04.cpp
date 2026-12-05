#include <iostream>
#include <string>

std::string compute_generator_with_length(const std::string& barcode, std::size_t n)
{
    std::string generator(n, '?');

    // Insert characters from the line into the generator at the
    // position it would appear in the repeated generator pattern.
    // If a mismatch occurs, a generator of length n does not exist.
    for (std::size_t i = 0; i < barcode.size(); i++) {
        char c = barcode[i];
        if (c == '?')
            continue;

        char& current = generator[i % n];
        if (current != '?' && current != c)
            return "";

        current = c;
    }
    return generator;
}

std::string compute_generator(const std::string& barcode)
{
    std::string generator;
    for (size_t i = 1; i <= barcode.size(); i++)
    {
        generator = compute_generator_with_length(barcode, i);
        if (!generator.empty())
            return generator;
    }
    
    // Should never reach here since line itself is a valid generator
    throw std::runtime_error("Something went wrong!");
}

int main()
{
    int part1 = 0;
    
    std::string barcode;
    std::string full_barcode;
    while (std::getline(std::cin, barcode))
    {
        full_barcode += barcode;
        part1 += compute_generator(barcode).size();
    }

    // PART 1
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    int part2 = compute_generator(full_barcode).size();
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
