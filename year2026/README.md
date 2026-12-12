# Advent of Code 2026 Solutions

First year after having been using C++ for a while.

## Structure

- **`days/`**: Solution files for each day (`day01.cpp`, `day02.cpp`, etc.).
- **`input/`**: Git-ignored puzzle inputs.
  - `dayNN.txt` (real input)
  - `dayNN_test.txt` (test input)
- **`bin/`**: Compiled executables (git-ignored).

## Highlights

- **Day 06**: Spent much too long on trying to come up with an analytical solution for determining the affine transform in part 2, before simply deciding to do brute force search.
- **Day 08**: Really happy with how quickly I came up with the solution for part 2. This is quite an elegantly set puzzle. Very enjoyable.

## Adding a New Solution

To add a new solution, simply run `./setup_day.sh NN` with `NN` the number of the day:

This will create:
- `days/dayNN.cpp` with a template
- `input/dayNN.txt` (empty, for your puzzle input)
- `input/dayNN_test.txt` (empty, for test input)

## Building and Running Solutions

1. Place inputs in `input/dayNN.txt` and `input/dayNN_test.txt`.
2. Run the solution:

```bash
make run DAY=NN [TEST=1]
```
