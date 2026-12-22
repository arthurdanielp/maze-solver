#include "maze.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

int main() {
    int failures = 0;
    auto check = [&](bool ok, const char* name) {
        if (!ok) {
            std::cerr << "Falhou: " << name << '\n';
            ++failures;
        }
    };

    std::istringstream input("S...E\r\n.###.\r\n.....\r\n");
    const Maze maze = readMaze(input);
    const auto bfs = solve(maze, Algorithm::BFS);
    check(bfs && bfs->steps == 4 && bfs->maze == Maze{"S***E", ".###.", "....."},
          "BFS encontra o menor caminho");

    const auto dfs = solve(maze, Algorithm::DFS);
    check(dfs && dfs->steps == 8 && dfs->maze == Maze{"S...E", "*###*", "*****"},
          "DFS percorre o ramo inferior");

    // O ramo inferior deve poder chegar à célula à direita de S pelo ciclo.
    const Maze cycle{"S.E", "..#"};
    const auto cycleDfs = solve(cycle, Algorithm::DFS);
    check(cycleDfs && cycleDfs->steps == 4 && cycleDfs->maze == Maze{"S*E", "**#"},
          "DFS explora o ramo inferior antes de voltar ao inicio");
    const auto cycleBfs = solve(cycle, Algorithm::BFS);
    check(cycleBfs && cycleBfs->steps == 2 && cycleBfs->maze == Maze{"S*E", "..#"},
          "BFS preserva o caminho curto no ciclo");

    for (auto algorithm : {Algorithm::BFS, Algorithm::DFS}) {
        check(!solve({"S#", "#E"}, algorithm), "sem caminho diagonal");
        const auto adjacent = solve({"ES"}, algorithm);
        check(adjacent && adjacent->steps == 1 && adjacent->maze == Maze{"ES"},
              "extremos adjacentes");
        const auto detour = solve({"S..", ".##", "..E"}, algorithm);
        check(detour && detour->maze == Maze{"S..", "*##", "**E"}, "ignora beco sem saida");
    }

    const Maze invalid[] = {{}, {""}, {"S.", "E"}, {"S?E"}, {"S."}, {".E"}, {"SSE"}, {"SEE"}};
    for (const Maze& sample : invalid) {
        try {
            solve(sample, Algorithm::BFS);
            check(false, "entrada invalida aceita");
        } catch (const std::invalid_argument&) {
            // Erro esperado.
        }
    }
    if (failures != 0) {
        return 1;
    }
    std::cout << "Todos os testes passaram.\n";
}
