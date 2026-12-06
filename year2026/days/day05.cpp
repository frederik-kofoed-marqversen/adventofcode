#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

int char_to_int(char c){return c - '0';}
std::string in_base(unsigned int value, unsigned int base)
{   
    if (value == 0) return "0";
    const std::string digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string result;
    while (value > 0) {
        result += digits[value % base];
        value /= base;
    }
    std::reverse(result.begin(), result.end());
    return result;
}
void replace_chars(std::string &value_str, char from, char to)
{
    for (char &c : value_str) {
        if (char_to_int(c) == char_to_int(from)) c = to;
    }
}

using Button = std::function<int(int)>;

Button parse_button(const std::string &button)
{
    std::smatch match;
    // [A]
    if (std::regex_match(button, match, std::regex(R"(\[(\d)\])"))) {
        // Append digit
        int digit = char_to_int(match[1].str()[0]);
        return [digit](int value) { return value * 10 + digit; };
    }
    // [*A]
    if (std::regex_match(button, match, std::regex(R"(\[\*(\d)\])"))) {
        // Multiplication by digit
        int digit = char_to_int(match[1].str()[0]);
        return [digit](int value) { return value * digit; };
    }
    // [/A]
    if (std::regex_match(button, match, std::regex(R"(\[\/(\d)\])"))) {
        // Division by a single digit
        int digit = char_to_int(match[1].str()[0]);
        return [digit](int value) { return value / digit; };
    }
    // [A->B]
    if (std::regex_match(button, match, std::regex(R"(\[(\d)->(\d)\])"))) {
        // Replace digits
        char from = match[1].str()[0];
        char to = match[2].str()[0];
        return [from, to](int value) {
            std::string value_str = std::to_string(value);
            replace_chars(value_str, from, to);
            return std::stoi(value_str);
        };
    }
    // [oct]
    if (button == "[oct]") {
        // Convert to octal
        return [](int value) { return std::stoi(in_base(value, 8)); };
    }
    // [bksp]
    if (button == "[bksp]") {
        // Backspace: Remove the right-most digit
        return [](int value) { return value / 10; };
    }

    throw std::invalid_argument("Unknown button: " + button);
}

int main()
{    
    std::vector<Button> buttons;
    
    // Test input 
    std::string test_input = "[9] [*9] [/2] [1->9] [oct] [bksp]";
    // Real input
    std::string input = "[*8] [8] [oct] [/2] [*9] [1->9] [0->9] [bksp] [2]";
    
    // Parse input into buttons
    std::stringstream ss(input);
    std::string button;
    while (std::getline(ss, button, ' ')) {
        buttons.push_back(parse_button(button));
    }

    // Apply buttons to initial value 0
    std::unordered_set<int> reachable;
    std::unordered_set<int> previous{0};
    int part1 = 0;
    int depth = 0;
    while (previous.size() > 0) {
        if (depth == 3) {
            part1 = std::accumulate(reachable.begin(), reachable.end(), 0);
        }

        std::unordered_set<int> current;
        for (int value : previous) {
            for (const Button &button : buttons) {
                int new_value = button(value);
                if (new_value >= 10000 || reachable.contains(new_value))
                    continue;
                current.insert(new_value);
            }
        }
        previous = current;
        reachable.insert(current.begin(), current.end());
        depth ++;
    }
    reachable.insert(previous.begin(), previous.end());

    // PART 1
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    int part2 = std::accumulate(reachable.begin(), reachable.end(), 0);
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
