# Maze Solver

[![CI](https://github.com/arthurdanielp/maze-solver/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/arthurdanielp/maze-solver/actions/workflows/ci.yml)
[![Última release](https://img.shields.io/github/v/release/arthurdanielp/maze-solver)](https://github.com/arthurdanielp/maze-solver/releases/latest)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
[![Licença MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-287745)](LICENSE)

O Maze Solver lê um labirinto de um arquivo de texto, encontra uma rota entre `S` e `E` e exibe o caminho e o número de passos no terminal. O projeto usa **C++17** e apenas a biblioteca padrão.

## Download para Windows

**[Baixar o Maze Solver para Windows x64 (.exe)](https://github.com/arthurdanielp/maze-solver/releases/latest/download/maze-solver-windows-x64.exe)**

Salve o [labirinto de exemplo](https://raw.githubusercontent.com/arthurdanielp/maze-solver/main/examples/maze.txt) como `maze.txt` na mesma pasta do executável. Abra o PowerShell nessa pasta e execute um dos comandos abaixo.

```powershell
.\maze-solver-windows-x64.exe bfs maze.txt
.\maze-solver-windows-x64.exe dfs maze.txt
```

## Como compilar e executar

É necessário um compilador com suporte a C++17. Os comandos abaixo usam o G++ e devem ser executados na raiz do projeto.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/maze.cpp -o maze-solver
./maze-solver bfs examples/maze.txt
./maze-solver dfs examples/maze.txt
```

## Comparação das buscas

Cada movimento horizontal ou vertical custa um passo. O programa usa uma `std::deque` como fila na busca em largura e como pilha na busca em profundidade.

- **BFS** explora as células por distância e garante um caminho com o menor número de passos.
- **DFS** segue um ramo em profundidade antes de tentar os demais. O caminho encontrado depende da ordem de exploração e pode ser mais longo.

No [labirinto de exemplo](examples/maze.txt), a BFS segue pelo corredor superior e a DFS começa descendo.

```text
BFS             DFS

###########     ###########
#S*******E#     #S.......E#
#.#######.#     #*#######*#
#...#.....#     #***#*****#
###.#.#####     ###*#*#####
#.....#...#     #..***#...#
###########     ###########

8 passos        16 passos
```

## Como criar um labirinto

Salve um arquivo de texto com linhas de mesma largura, um único início e uma única saída. Use somente os quatro símbolos abaixo.

| Símbolo | Significado |
| --- | --- |
| `S` | Início |
| `E` | Saída |
| `.` | Célula livre |
| `#` | Parede |

Substitua `examples/maze.txt` pelo caminho do seu arquivo. O programa marca a rota com `*` apenas na saída do terminal e preserva o arquivo original.

O código de saída é `0` quando há uma solução, `1` para erros de argumentos, leitura ou formato e `2` quando o labirinto é válido e não há caminho.

## Testes automatizados

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_maze.cpp src/maze.cpp -o maze-tests
./maze-tests
```

Os testes verificam as rotas de BFS e DFS, a contagem de passos, extremos adjacentes, becos sem saída, ausência de caminho e rejeição de entradas inválidas.

## Publicar uma versão

No commit que deseja publicar, escolha uma tag inédita no formato `vX.Y.Z`. Substitua `v1.0.3` nos dois comandos abaixo pela versão escolhida.

```sh
git tag v1.0.3
git push origin v1.0.3
```

Depois que os testes passam no Ubuntu e no Windows, o GitHub Actions cria a release com notas automáticas e anexa `maze-solver-windows-x64.exe`. Branches e tags de pré-lançamento, como `v1.0.3-rc.1`, não publicam releases.

## Licença

Distribuído sob a [licença MIT](LICENSE).
