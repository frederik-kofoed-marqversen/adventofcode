#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <complex>
#include <numeric>

struct ComplexCompare {
    bool operator()(const std::complex<int>& a, const std::complex<int>& b) const {
        if (a.real() != b.real()) {return a.real() < b.real();}
        return a.imag() < b.imag();
    }
};

using Vec2D = std::complex<int>;
using Board = std::map<Vec2D, char, ComplexCompare>;
using CellSet = std::set<Vec2D, ComplexCompare>;

static const Vec2D up{-1, 0};
static const Vec2D down{1, 0};
static const Vec2D left{0, -1};
static const Vec2D right{0, 1};

static const std::map<char, std::set<Vec2D, ComplexCompare>> trace_directions = {
    {'|', {up, down}},
    {'-', {left, right}},
    {'F', {down, right}},
    {'7', {down, left}},
    {'L', {up, right}},
    {'J', {up, left}},
    {'#', {}},
};

static const std::map<char, int> trace_print_time = {
    {'.', 0},
    {'#', 0},
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13}
};

void print_board(const Board& board, int N, int M)
{
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            Vec2D pos{i, j};
            char c = board.contains(pos) ? board.at(pos) : '.';
            std::cout << c;
        }
        std::cout << "\n";
    }
}

uint64_t board_print_time(const Board& board)
{    
    uint64_t total_time = 0;
    for (const auto& [pos, c] : board)
    {
        int i = pos.real(), j = pos.imag();
        uint64_t position_factor = 1 + i + j * 1'000;
        total_time += trace_print_time.at(c) * position_factor;
    }
    return total_time;
}

// Check if two traces are compatible given their relative position vector r12.
// Traces are NOT compatible when exactly one points to the other.
bool trace_compatibility(char t1, char t2, Vec2D r12)
{
    if (t1 == '.' || t2 == '.')
        return true;
    
    bool t1_points_to_t2 = trace_directions.at(t1).contains(r12);
    bool t2_points_to_t1 = trace_directions.at(t2).contains(-r12);
    return !(t1_points_to_t2 ^ t2_points_to_t1);
}

std::set<char> trace_options(const Board& board, Vec2D pos)
{
    if (board.at(pos) != '.')
        return {board.at(pos)};
    
    std::set<char> options = {'|', '-', 'F', '7', 'L', 'J'};
    
    // Check compatibility with all neighbouring cells
    for (const auto& dir : {up, down, left, right})
    {
        Vec2D neighbour_pos = pos + dir;
        char neighbour = board.contains(neighbour_pos) ? board.at(neighbour_pos) : '#';
        
        // Check compatibility of each remaining option against neighbour
        for (auto it = options.begin(); it != options.end();)
        {
            if (!trace_compatibility(*it, neighbour, dir))
                it = options.erase(it);
            else
                it++;
        }
    }

    return options;
}

void solve_board_part1(Board& board, CellSet& empty_cells)
{
    bool reduced = true;
    while (reduced)
    {
        reduced = false;
        for (auto it = empty_cells.begin(); it != empty_cells.end();)
        {
            Vec2D pos = *it;

            std::set<char> options = trace_options(board, pos);
            if (options.size() == 1)
            {
                board.at(pos) = *options.begin();
                reduced = true;
                it = empty_cells.erase(it);
            }
            else
                ++it;
        }
    }
}

void step(char trace, Vec2D& pos, Vec2D& in_dir)
{
    if (trace == '#' || trace == '.')
        throw std::runtime_error("Cannot step from empty or blocked cell");
    
    auto out_dirs = trace_directions.at(trace);
    out_dirs.erase(-in_dir);

    Vec2D out_dir = *out_dirs.begin();
    pos += out_dir;
    in_dir = out_dir;
}

int loop_length(const Board& board, Vec2D start)
{
    Vec2D pos = start;
    Vec2D dir{0, 0};

    step(board.at(pos), pos, dir);
    int length = 1;
    while (pos != start)
    {
        char trace = board.at(pos);
        if (trace == '.')
            return 0;
        if (trace == '#')
            throw std::runtime_error("Invalid trace encountered");

        step(trace, pos, dir);
        ++length;
    }

    return length;
}

bool solve_board_part2(Board& board, std::set<Vec2D, ComplexCompare>& empty_cells, int L)
{
    if (empty_cells.empty())
        return loop_length(board, {0, 0}) == L;
    
    Vec2D pos = *empty_cells.begin();
    if (board.at(pos) != '.')
        throw std::runtime_error("Expected empty cell");
    
    empty_cells.erase(pos);
    for (char option : trace_options(board, pos))
    {
        board[pos] = option;
        if (!empty_cells.empty() && loop_length(board, pos) > 0)
            continue;
        if (solve_board_part2(board, empty_cells, L))
            return true;
    }
    board[pos] = '.';
    empty_cells.insert(pos);
    return false;
}

int main()
{
    Board board;
    CellSet empty_cells;
    
    std::string line;
    int N = 0;
    int M = 0;
    int L = 0;
    while (std::getline(std::cin, line))
    {
        M = 0;
        for (char c : line)
        {
            Vec2D pos{N, M};
            board[{N, M}] = c;
            if (c == '.')
                empty_cells.insert(pos);
            if (c != '#')
                L++;
            M++;
        }
        N++;
    }
    // print_board(board, N, M);
    
    // PART 1
    solve_board_part1(board, empty_cells);
    // print_board(board, N, M);
    uint64_t part1 = board_print_time(board);
    std::cout << "Part 1: " << part1 << "\n";
    
    // PART 2
    bool found = solve_board_part2(board, empty_cells, L);
    // print_board(board, N, M);
    uint64_t part2 = found ? board_print_time(board) : 0;
    std::cout << "Part 2: " << part2 << "\n";
    
    return 0;
}
