//declara un solucionador A* para el 8-puzzle que puede resolver el puzzle completoo sugerir un único movimiento con un presupuesto limitado de nodos
#pragma once 
#include <vector>
#include <queue>
#include <string>
#include "Board.h" 
#include "Heuristic.h"

// Nodo del árbol de búsqueda de A*

struct AStarNode
{
    Board board;  
    int g;            
    int h;            
    int f;           
    AStarNode *parent; 

    // Constructor: calcula f automáticamente a partir de g y h
    AStarNode(const Board &b, int _g, int _h, AStarNode *p)
        : board(b), g(_g), h(_h), f(_g + _h), parent(p) {}
};


struct NodeComparator
{
    bool operator()(const AStarNode *a, const AStarNode *b) const
    {
        if (a->f != b->f)
        {
            return a->f > b->f; 
        }
        return a->h > b->h;
    }
};

/**
- Motor de búsqueda A* para resolver o asistir en el 8-puzzle.
- Todos sus métodos son estáticos, por lo que no requiere instanciar un objeto.
 */
class AStarSolver
{
public:
   
    static constexpr int kSuggestionLimit = 2000;

  
    static std::vector<Board> Solve(const Board &start, const Board &goal);

    static std::vector<Board> Solve(const Board &start, const Board &goal,
                                      const Heuristic &heuristic);

   
    static Board SuggestMove(const Board &current, const Board &goal);

private:
    static std::vector<Board> Search(const Board &start, const Board &goal,
                                     const Heuristic &heuristic, int nodeLimit,
                                     bool &reachedGoal);

   
    static std::vector<Board> BuildPath(const AStarNode *end);

    static std::string BoardToString(const Board &b);
};