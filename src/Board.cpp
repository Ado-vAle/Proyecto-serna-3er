#include "Board.h"
#include "raylib.h" // Se usa para GetRandomValue en ShuffleRandom

// Constructor, inicializa el tablero en su estado resuelto por defecto
Board::Board()
{
    Reset();
}

// Devuelve el valor almacenado en la posición (row, col)
int Board::GetTile(int row, int col) const
{
    return tiles[row][col];
}

// Busca las coordenadas (row, col) de la casilla vacía 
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
                return; // Sale en cuanto encuentra la casilla vacía
            }
        }
    }
}

// Comprueba si la pieza en (row, col) puede deslizarse hacia el espacio vacío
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

    // Calcula la distancia Manhattan entre la casilla elegida y el hueco
    // Es válido si la distancia en filas más la distancia en columnas es 1 (adyacente ortogonal)
    int rowDistance = row > emptyRow ? row - emptyRow : emptyRow - row;
    int colDistance = col > emptyCol ? col - emptyCol : emptyCol - col;

    return rowDistance + colDistance == 1;
}

// Mueve la pieza en (row, col) al espacio vacío si el movimiento es válido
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

// Verifica si el tablero está en la configuración objetivo (1..8 y 0/vacío al final)
bool Board::IsSolved() const
{
    // Cada casilla debe tener su número: 1, 2, ..., 8 y al final el vacío
    for (int f = 0; f < kRows; ++f)
    {
        for (int c = 0; c < kCols; ++c)
        {
            // Calcula el valor esperado en orden lineal (1..8 y luego 0 para el último espacio)
            int expected = (f * kCols + c + 1) % (kRows * kCols);
            if (tiles[f][c] != expected)
            {
                return false;
            }
        }
    }
    return true;
}

// Determina matemáticamente si el estado actual del puzzle tiene solución
bool Board::IsSolvable() const
{
    // En un tablero de ancho impar, la configuración es resoluble
    // si el número de inversiones (piezas en orden incorrecto) es par.
    // El espacio libre no se cuenta.
    const int total = kRows * kCols;
    int inversions = 0;

    // Recorre el tablero como una secuencia lineal de tamaño kRows * kCols
    for (int i = 0; i < total; ++i)
    {
        int a = tiles[i / kCols][i % kCols];
        if (a == kEmpty)
        {
            continue;
        }

        // Compara 'a' con todas las fichas posteriores 'b'
        for (int j = i + 1; j < total; ++j)
        {
            int b = tiles[j / kCols][j % kCols];
            // Si 'b' no es el hueco y aparece antes de lo que debería respecto a 'a', hay una inversión
            if (b != kEmpty && a > b)
            {
                ++inversions;
            }
        }
    }
    return inversions % 2 == 0;
}

// Restablece el tablero a su estado inicial resuelto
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

// Mezcla el tablero aplicando 'moveCount' movimientos válidos desde el estado resuelto
// (garantiza que la configuración resultante sea resoluble)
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

        // Si el objetivo está dentro de los límites, MoveTile realiza el intercambio y devuelve true
        if (MoveTile(targetRow, targetCol))
        {
            ++completed;
        }
    }
}

// Compara si este tablero tiene exactamente los mismos valores en las mismas posiciones que 'other'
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

// Carga un arreglo unidimensional de fichas en el tablero tras validar que no haya repetidos ni inválidos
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

    // La lista es válida: copia los valores al tablero convirtiendo índice 1D a fila y columna
    for (int i = 0; i < kRows * kCols; ++i)
    {
        tiles[i / kCols][i % kCols] = values[i];
    }
    return true;
}