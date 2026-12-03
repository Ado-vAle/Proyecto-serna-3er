#include "Heuristic.h"
#include <cstdlib> 

// Calcula dos heurísticas admisibles para tableros comparando el estado actual con el objetivo:
// 1. ManhattanHeuristic::Calculate: mapea el índice de cada ficha en ambos tableros
//    y suma la distancia en filas y columnas de las fichas 1 a total-1.
// 2. HammingHeuristic::Calculate: recorre todas las celdas y cuenta cuántas fichas
//    distintas de Board::kEmpty están en una posición diferente a la de origen.
int ManhattanHeuristic::Calculate(const Board &current, const Board &goal) const
{
    const int cols = Board::kCols;
    const int total = Board::kRows * cols;

    int currentPos[total];
    int goalPos[total];

    for (int i = 0; i < total; i++)
    {
        currentPos[current.GetTile(i / cols, i % cols)] = i;
        goalPos[goal.GetTile(i / cols, i % cols)] = i;
    }

    int distance = 0;

    for (int tile = 1; tile < total; tile++)
    {
        distance += std::abs(currentPos[tile] / cols - goalPos[tile] / cols) +
                    std::abs(currentPos[tile] % cols - goalPos[tile] % cols);
    }

    return distance;
}

// Calcula la heurística de Hamming, cuenta cuántas fichas
// no vacías ocupan una celda distinta a la que tienen en el tablero objetivo.
int HammingHeuristic::Calculate(const Board &current, const Board &goal) const
{
    const int cols = Board::kCols;
    int misplaced = 0;

    for (int i = 0; i < Board::kRows * cols; i++)
    {
        int tile = current.GetTile(i / cols, i % cols);

        // Solo contabiliza fichas reales (excluye Board::kEmpty) que difieren de `goal`.
        if (tile != Board::kEmpty && tile != goal.GetTile(i / cols, i % cols))
        {
            misplaced++;
        }
    }

    return misplaced;
}