#include "Heuristic.h"
#include <cstdlib>

// Distancia Manhattan: suma |fila actual - fila meta| + |columna actual - columna meta|
// de cada pieza (sin contar el vacío)
int ManhattanHeuristic::Calculate(const Board &current, const Board &goal) const
{
    constexpr int cols = Board::kCols;
    constexpr int total = Board::kRows * Board::kCols; // 9 casillas, tamaño conocido en compilación

    // Posición (0 a 8) de cada pieza en el tablero actual y en la meta.
    // Son arreglos de tamaño fijo, válidos en C++ estándar
    int currentPos[total] = {};
    int goalPos[total] = {};
    for (int i = 0; i < total; i++)
    {
        currentPos[current.GetTile(i / cols, i % cols)] = i;
        goalPos[goal.GetTile(i / cols, i % cols)] = i;
    }

    int distance = 0;
    for (int tile = 1; tile < total; tile++) // Se salta el 0 (espacio vacío)
    {
        distance += std::abs(currentPos[tile] / cols - goalPos[tile] / cols) +
                    std::abs(currentPos[tile] % cols - goalPos[tile] % cols);
    }
    return distance;
}


// Piezas mal colocadas: cuenta las piezas (sin el vacío) que no están en su lugar meta
int HammingHeuristic::Calculate(const Board &current, const Board &goal) const
{
    const int cols = Board::kCols;
    int misplaced = 0;
    for (int i = 0; i < Board::kRows * cols; i++)
    {
        int tile = current.GetTile(i / cols, i % cols);
        if (tile != Board::kEmpty && tile != goal.GetTile(i / cols, i % cols))
        {
            misplaced++;
        }
    }
    return misplaced;
}