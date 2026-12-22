#include "maze.hpp"

#include <algorithm>
#include <array>
#include <deque>
#include <stdexcept>
#include <utility>

Maze readMaze(std::istream& input) {
    Maze maze;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        maze.push_back(line);
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Falha ao ler o labirinto.");
    }
    return maze;
}

namespace {
struct Cell {
    int row;
    int col;
};

Cell validate(const Maze& maze) {
    if (maze.empty() || maze.front().empty()) {
        throw std::invalid_argument("O labirinto esta vazio ou com linha inicial vazia.");
    }

    Cell start{-1, -1};
    int starts = 0;
    int ends = 0;
    for (std::size_t row = 0; row < maze.size(); ++row) {
        if (maze[row].size() != maze.front().size()) {
            throw std::invalid_argument("Todas as linhas devem ter a mesma largura.");
        }
        for (std::size_t col = 0; col < maze[row].size(); ++col) {
            switch (maze[row][col]) {
                case 'S':
                    start = {static_cast<int>(row), static_cast<int>(col)};
                    ++starts;
                    break;
                case 'E':
                    ++ends;
                    break;
                case '#':
                case '.':
                    break;
                default:
                    throw std::invalid_argument("Simbolo invalido. Use apenas S, E, # e .");
            }
        }
    }
    if (starts != 1 || ends != 1) {
        throw std::invalid_argument("Informe exatamente um S e um E.");
    }
    return start;
}
} // namespace

std::optional<Solution> solve(Maze maze, Algorithm algorithm) {
    const Cell start = validate(maze);
    const int rows = static_cast<int>(maze.size());
    const int cols = static_cast<int>(maze.front().size());
    std::array<Cell, 4> directions{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
    if (algorithm == Algorithm::DFS) {
        // Preserva a prioridade da pilha: cima, esquerda, baixo e direita.
        std::reverse(directions.begin(), directions.end());
    }

    // Um predecessor definido indica que a busca ja descobriu a celula.
    std::vector<std::vector<Cell>> parent(rows, std::vector<Cell>(cols, {-1, -1}));
    parent[start.row][start.col] = start;
    std::deque<Cell> pending{start};

    while (!pending.empty()) {
        Cell current = pending.front();
        pending.pop_front();

        if (maze[current.row][current.col] == 'E') {
            std::size_t steps = 0;
            while (maze[current.row][current.col] != 'S') {
                current = parent[current.row][current.col];
                ++steps;
                if (maze[current.row][current.col] == '.') {
                    maze[current.row][current.col] = '*';
                }
            }
            return Solution{std::move(maze), steps};
        }

        for (Cell delta : directions) {
            const int r = current.row + delta.row;
            const int c = current.col + delta.col;
            if (r < 0 || r >= rows || c < 0 || c >= cols ||
                maze[r][c] == '#' || parent[r][c].row != -1) {
                continue;
            }
            parent[r][c] = current;
            if (algorithm == Algorithm::BFS) {
                pending.push_back({r, c});
            } else {
                // Retoma a célula atual só depois de explorar todo o ramo escolhido.
                pending.push_front(current);
                pending.push_front({r, c});
                break;
            }
        }
    }
    return std::nullopt;
}
