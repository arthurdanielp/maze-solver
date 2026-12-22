#pragma once

#include <istream>
#include <optional>
#include <string>
#include <vector>

using Maze = std::vector<std::string>;
enum class Algorithm { BFS, DFS };

struct Solution {
    Maze maze;
    std::size_t steps;
};

Maze readMaze(std::istream& input);
std::optional<Solution> solve(Maze maze, Algorithm algorithm);
