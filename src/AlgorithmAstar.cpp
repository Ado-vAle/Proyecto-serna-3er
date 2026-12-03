#include "AlgorithmAstar.h"
#include <set>       
#include <algorithm> 

// Implementa AStarSolver para buscar soluciones o sugerencias en tableros deslizantes
// mediante el algoritmo A* (`f = g + h`):
// - BoardToString / BuildPath: serializa un tablero como clave y reconstruye el camino
//   desde el nodo objetivo (o más cercano) hasta el estado inicial.
// - Search: descarta estados con paridad incompatible, expande nodos según menor f
//   usando una cola de prioridad y un conjunto de visitados, respeta nodeLimit y libera
//   toda la memoria asignada (`todosLosNodos`) al finalizar.
// - Solve: ejecuta la búsqueda sin límite (usando Manhattan por defecto o una heurística dada)
//   y devuelve el camino completo si se alcanza goal, o un vector vacío en caso contrario.
// - SuggestMove: ejecuta una búsqueda acotada con Manhattan y devuelve
//   el siguiente tablero recomendado (o el actual si no hay avance).


std::string AStarSolver::BoardToString(const Board &b)
{
    std::string texto = "";
    for (int f = 0; f < Board::kRows; f++)
    {
        for (int c = 0; c < Board::kCols; c++)
        {
            texto += std::to_string(b.GetTile(f, c));
        }
    }
    return texto;
}

std::vector<Board> AStarSolver::BuildPath(const AStarNode *end)
{
    std::vector<Board> camino;
    const AStarNode *temporal = end;
    while (temporal != nullptr)
    {
        camino.push_back(temporal->board);
        temporal = temporal->parent;
    }
    std::reverse(camino.begin(), camino.end()); 
    return camino;
}


std::vector<Board> AStarSolver::Search(const Board &start, const Board &goal,
                                       const Heuristic &heuristic, int nodeLimit,
                                       bool &reachedGoal)
{
    reachedGoal = false;

    if (start.IsSolvable() != goal.IsSolvable())
    {
        return std::vector<Board>();
    }

    std::priority_queue<AStarNode *, std::vector<AStarNode *>, NodeComparator> abiertos;
    std::set<std::string> visitados;       // Estados ya expandidos para evitar ciclos y trabajo repetido
    std::vector<AStarNode *> todosLosNodos; // Aquí se guardan todos para liberarlos al final

    const int cambioFila[4] = {-1, 1, 0, 0};
    const int cambioColumna[4] = {0, 0, -1, 1};

    AStarNode *raiz = new AStarNode(start, 0, heuristic.Calculate(start, goal), nullptr);
    todosLosNodos.push_back(raiz);
    abiertos.push(raiz);

    AStarNode *nodoMeta = nullptr;
    AStarNode *nodoMasCercano = raiz; 
    int nodosExpandidos = 0;

    while (!abiertos.empty() && (nodeLimit == 0 || nodosExpandidos < nodeLimit))
    {
        AStarNode *actual = abiertos.top();
        abiertos.pop();

        if (actual->board.IsEqualTo(goal))
        {
            nodoMeta = actual;
            break;
        }

        std::string llave = BoardToString(actual->board);
        if (visitados.count(llave) > 0)
        {
            continue;
        }
        visitados.insert(llave);
        nodosExpandidos++;

        if (actual->h < nodoMasCercano->h)
        {
            nodoMasCercano = actual;
        }

        int filaVacio = 0;
        int columnaVacio = 0;
        for (int f = 0; f < Board::kRows; f++)
        {
            for (int c = 0; c < Board::kCols; c++)
            {
                if (actual->board.GetTile(f, c) == Board::kEmpty)
                {
                    filaVacio = f;
                    columnaVacio = c;
                }
            }
        }
        for (int i = 0; i < 4; i++)
        {
            int nuevaFila = filaVacio + cambioFila[i];
            int nuevaColumna = columnaVacio + cambioColumna[i];

            // Verifica que la casilla vecina esté dentro de los límites del tablero
            bool dentroDelTablero = nuevaFila >= 0 && nuevaFila < Board::kRows &&
                                    nuevaColumna >= 0 && nuevaColumna < Board::kCols;
            if (!dentroDelTablero)
            {
                continue;
            }

            Board sucesor = actual->board;
            // Mueve la ficha adyacente al espacio vacío y comprueba que el nuevo estado no esté visitado
            if (sucesor.MoveTile(nuevaFila, nuevaColumna) &&
                visitados.count(BoardToString(sucesor)) == 0)
            {
                int g = actual->g + 1;                        
                int h = heuristic.Calculate(sucesor, goal); 
                AStarNode *nuevo = new AStarNode(sucesor, g, h, actual);
                todosLosNodos.push_back(nuevo);
                abiertos.push(nuevo);
            }
        }
    }

    std::vector<Board> camino;
    if (nodoMeta != nullptr)
    {
        reachedGoal = true;
        camino = BuildPath(nodoMeta);
    }
    else if (nodeLimit != 0)
    {
        camino = BuildPath(nodoMasCercano);
    }

    for (size_t i = 0; i < todosLosNodos.size(); i++)
    {
        delete todosLosNodos[i];
    }

    return camino;
}

// Resuelve con la heurística de Manhattan por defecto
std::vector<Board> AStarSolver::Solve(const Board &start, const Board &goal)
{
    ManhattanHeuristic manhattan;
    return Solve(start, goal, manhattan);
}

std::vector<Board> AStarSolver::Solve(const Board &start, const Board &goal,
                                      const Heuristic &heuristic)
{
    bool reachedGoal = false;
    std::vector<Board> camino = Search(start, goal, heuristic, 0, reachedGoal);
    if (!reachedGoal)
    {
        return std::vector<Board>();
    }
    return camino;
}

Board AStarSolver::SuggestMove(const Board &current, const Board &goal)
{
    ManhattanHeuristic manhattan;
    bool reachedGoal = false;
    std::vector<Board> camino = Search(current, goal, manhattan, kSuggestionLimit, reachedGoal);

    if (camino.size() > 1)
    {
        return camino[1]; 
    }
    return current; 
}