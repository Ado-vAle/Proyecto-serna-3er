#include "Board.h"
#include "raylib.h"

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
    // Recorre el tablero hasta encontrar el espacio libre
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
    // Descarta casillas fuera del tablero
    if (row < 0 || row >= kRows || col < 0 || col >= kCols)
    {
        return false;
    }

    int emptyRow = 0;
    int emptyCol = 0;

    FindEmpty(emptyRow, emptyCol);

    // Es válido si la distancia en filas más la distancia en columnas es 1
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
    // Cada casilla debe tener su número: 1, 2, ..., 8 y al final el vacío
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
    // En un tablero de ancho impar, la configuración es resoluble
    // si el número de inversiones (piezas en orden incorrecto) es par.
    // El espacio libre no se cuenta.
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
    // Llena el tablero con los valores de la meta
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

    // Repite movimientos legales al azar hasta completar la cantidad pedida.
    // Solo cuenta los movimientos que sí se realizaron.
    int completed = 0;
    while (completed < moveCount)
    {
        int emptyRow = 0;
        int emptyCol = 0;
        FindEmpty(emptyRow, emptyCol);

        // Elige una dirección al azar: 0 arriba, 1 abajo, 2 izquierda, 3 derecha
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
    // Marca qué valores ya aparecieron para detectar repetidos o fuera de rango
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

    // La lista es válida: copia los valores al tablero
    for (int i = 0; i < kRows * kCols; ++i)
    {
        tiles[i / kCols][i % kCols] = values[i];
    }
    return true;
}