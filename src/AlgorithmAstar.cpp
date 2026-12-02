#include "AlgorithmAstar.h"
#include <set>       // Para llevar el registro de estados ya expandidos (conjunto cerrado)
#include <algorithm> // Para std::reverse al reconstruir el camino

// Convierte el tablero en un texto como "123456780" para identificarlo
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

// Recorre los padres desde el nodo final hasta la raíz y voltea la lista
std::vector<Board> AStarSolver::BuildPath(const AStarNode *end)
{
    std::vector<Board> camino;
    const AStarNode *temporal = end;
    while (temporal != nullptr)
    {
        camino.push_back(temporal->board);
        temporal = temporal->parent;
    }
    std::reverse(camino.begin(), camino.end()); // Deja el orden de inicio -> meta
    return camino;
}

// Algoritmo A*: siempre expande el nodo con menor f = g + h
// nodeLimit == 0 significa búsqueda sin límite de expansiones
std::vector<Board> AStarSolver::Search(const Board &start, const Board &goal,
                                       const Heuristic &heuristic, int nodeLimit,
                                       bool &reachedGoal)
{
    reachedGoal = false;

    // Si inicio y meta tienen distinta paridad es imposible llegar, así que ni se busca
    if (start.IsSolvable() != goal.IsSolvable())
    {
        return std::vector<Board>();
    }

    // Cola de prioridad mínima (según NodeComparator) para extraer el mejor candidato f = g + h
    std::priority_queue<AStarNode *, std::vector<AStarNode *>, NodeComparator> abiertos;
    std::set<std::string> visitados;       // Estados ya expandidos para evitar ciclos y trabajo repetido
    std::vector<AStarNode *> todosLosNodos; // Aquí se guardan todos para liberarlos al final

    // Direcciones en las que se puede mover el vacío: arriba, abajo, izquierda, derecha
    const int cambioFila[4] = {-1, 1, 0, 0};
    const int cambioColumna[4] = {0, 0, -1, 1};

    // Nodo raíz: costo real g = 0 y costo heurístico h desde el inicio a la meta
    AStarNode *raiz = new AStarNode(start, 0, heuristic.Calculate(start, goal), nullptr);
    todosLosNodos.push_back(raiz);
    abiertos.push(raiz);

    AStarNode *nodoMeta = nullptr;
    AStarNode *nodoMasCercano = raiz; // Nodo con menor h, por si se acaba el límite
    int nodosExpandidos = 0;

    while (!abiertos.empty() && (nodeLimit == 0 || nodosExpandidos < nodeLimit))
    {
        // 1. Selección: sacamos el nodo con menor f
        AStarNode *actual = abiertos.top();
        abiertos.pop();

        // ¿Ya llegamos a la meta?
        if (actual->board.IsEqualTo(goal))
        {
            nodoMeta = actual;
            break;
        }

        // Si este estado ya se expandió antes, lo ignoramos
        std::string llave = BoardToString(actual->board);
        if (visitados.count(llave) > 0)
        {
            continue;
        }
        visitados.insert(llave);
        nodosExpandidos++;

        // Actualiza la mejor aproximación encontrada hasta ahora según la heurística h
        if (actual->h < nodoMasCercano->h)
        {
            nodoMasCercano = actual;
        }

        // 2. Buscamos dónde está el espacio vacío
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

        // 3. Expansión: generamos un sucesor por cada pieza vecina del vacío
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
                int g = actual->g + 1;                        // Un movimiento adicional desde el inicio
                int h = heuristic.Calculate(sucesor, goal); // Estimación restante hacia la meta
                AStarNode *nuevo = new AStarNode(sucesor, g, h, actual);
                todosLosNodos.push_back(nuevo);
                abiertos.push(nuevo);
            }
        }
    }

    // Armamos el camino antes de liberar la memoria de los nodos
    std::vector<Board> camino;
    if (nodoMeta != nullptr)
    {
        reachedGoal = true;
        camino = BuildPath(nodoMeta);
    }
    else if (nodeLimit != 0)
    {
        // Se acabó el límite: nos quedamos con el camino al nodo más cercano a la meta
        camino = BuildPath(nodoMasCercano);
    }

    // Liberamos todos los nodos creados con new para evitar fugas de memoria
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

// Resuelve con la heurística indicada; regresa vacío si no hay solución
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

// Genera un árbol de tamaño limitado y regresa el primer paso hacia el nodo más cercano a la meta
Board AStarSolver::SuggestMove(const Board &current, const Board &goal)
{
    ManhattanHeuristic manhattan;
    bool reachedGoal = false;
    std::vector<Board> camino = Search(current, goal, manhattan, kSuggestionLimit, reachedGoal);

    if (camino.size() > 1)
    {
        return camino[1]; // El paso 0 es el estado actual, el 1 es el siguiente
    }
    return current; // Sin sugerencia: se regresa el mismo tablero
}