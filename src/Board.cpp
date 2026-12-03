#include "Board.h"
#include "raylib.h" // Se usa para GetRandomValue en ShuffleRandom

// Implementa la lógica del tablero para un puzzle deslizante:
// - Constructor / Reset: inicializa el tablero en orden resuelto.
// - GetTile / FindEmpty: consulta el valor de una celda o localiza la posición del hueco.
// - IsValidMove / MoveTile: verifica si una ficha es ortogonalmente adyacente al hueco y
//   realiza el intercambio si el movimiento es válido.
// - IsSolved / IsEqualTo: comprueba si el tablero está resuelto o coincide con otro Board.
// - IsSolvable: evalúa la paridad de inversiones entre fichas no vacías para determinar si
//   el estado tiene solución.
// - ShuffleRandom: reinicia el tablero y aplica moveCount movimientos aleatorios válidos.
// - SetTiles: valida que el arreglo contenga una permutación sin duplicados ni fuera de rango
//   antes de cargar las fichas en el tablero.

// Constructor, inicializa el tablero en su estado resuelto por defecto
Board::Board()
{
    Reset();
}

int Board::GetTile(int row, int col) const
{
    return tiles[row][col];
}

void Board::FindEmpty(int &row, int &col) const
{
    for (int f = 0; f < kRows; f++)
    {
        for (int c = 0; c < kCols; c++)
        {
            if (tiles[f][c] == kEmpty)
            {
                row = f;
                col = c;
                return; 
            }
        }
    }
}

bool Board::IsValidMove(int row, int col) const
{

    if (row < 0 || row >= kRows || col < 0 || col >= kCols)
    {
        return false;
    }

    int emptyRow = 0;
    int emptyCol = 0;

    FindEmpty(emptyRow, emptyCol);

    // Calcula la distancia Manhattan entre la casilla elegida y el hueco
    // Es válido si la distancia en filas más la distancia en columnas es 1 (adyacente ortogonal)
    int rowDistance = row > emptyRow ? row - emptyRow : emptyRow - row;
    int colDistance = col > emptyCol ? col - emptyCol : emptyCol - col;

    return rowDistance + colDistance == 1;
}

bool Board::MoveTile(int row, int col)
{
    if (!IsValidMove(row, col))
    {
        return false;
    }

    // Intercambia la pieza con el espacio libre
    int emptyRow = 0;
    int emptyCol = 0;

    FindEmpty(emptyRow, emptyCol);

    tiles[emptyRow][emptyCol] = tiles[row][col];
    tiles[row][col] = kEmpty;

    return true;
}

bool Board::IsSolved() const
{
    for (int f = 0; f < kRows; ++f)
    {
        for (int c = 0; c < kCols; ++c)
        {
            int expected = (f * kCols + c + 1) % (kRows * kCols);
            if (tiles[f][c] != expected)
            {
                return false;
            }
        }
    }
    return true;
}

bool Board::IsSolvable() const
{
    const int total = kRows * kCols;
    int inversions = 0;

    for (int i = 0; i < total; ++i)
    {
        int a = tiles[i / kCols][i % kCols];
        if (a == kEmpty)
        {
            continue;
        }

        for (int j = i + 1; j < total; ++j)
        {
            int b = tiles[j / kCols][j % kCols];
            if (b != kEmpty && a > b)
            {
                ++inversions;
            }
        }
    }
    return inversions % 2 == 0;
}

void Board::Reset()
{
    for (int f = 0; f < kRows; ++f)
    {
        for (int c = 0; c < kCols; ++c)
        {
            tiles[f][c] = (f * kCols + c + 1) % (kRows * kCols);
        }
    }
}

void Board::ShuffleRandom(int moveCount)
{
    Reset();

    int completed = 0;
    while (completed < moveCount)
    {
        int emptyRow = 0;
        int emptyCol = 0;
        FindEmpty(emptyRow, emptyCol);

        int direction = GetRandomValue(0, 3);
        int targetRow = emptyRow + (direction == 0 ? -1 : direction == 1 ? 1
                                                                        : 0);
        int targetCol = emptyCol + (direction == 2 ? -1 : direction == 3 ? 1
                                                                              : 0);

        if (MoveTile(targetRow, targetCol))
        {
            ++completed;
        }
    }
}

bool Board::IsEqualTo(const Board &other) const
{
    for (int f = 0; f < kRows; ++f)
    {
        for (int c = 0; c < kCols; ++c)
        {
            if (tiles[f][c] != other.tiles[f][c])
            {
                return false;
            }
        }
    }
    return true;
}


bool Board::SetTiles(const int values[kRows * kCols])
{
    bool used[kRows * kCols] = {false};
    for (int i = 0; i < kRows * kCols; ++i)
    {
        int value = values[i];
        if (value < 0 || value >= kRows * kCols || used[value])
        {
            return false;
        }
        used[value] = true;
    }

    for (int i = 0; i < kRows * kCols; ++i)
    {
        tiles[i / kCols][i % kCols] = values[i];
    }
    return true;
}