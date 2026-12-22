#include "maze.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: maze-solver <bfs|dfs> <arquivo.txt>\n";
        return 1;
    }

    try {
        const std::string mode = argv[1];
        if (mode != "bfs" && mode != "dfs") {
            throw std::invalid_argument("Escolha bfs ou dfs.");
        }
        std::ifstream file(argv[2]);
        if (!file) {
            throw std::runtime_error("Nao foi possivel abrir: " + std::string(argv[2]));
        }

        const auto algorithm = mode == "bfs" ? Algorithm::BFS : Algorithm::DFS;
        const auto result = solve(readMaze(file), algorithm);
        std::cout << "Maze Solver | " << (mode == "bfs" ? "BFS" : "DFS") << "\n\n";
        if (!result) {
            std::cout << "Nenhum caminho encontrado.\n";
            return 2;
        }
        for (const auto& row : result->maze) {
            std::cout << row << '\n';
        }
        std::cout << "\nPassos: " << result->steps << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        return 1;
    }
}
