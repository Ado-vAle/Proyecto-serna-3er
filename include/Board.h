#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción

/**
- Representa el estado y las reglas de movimiento de un tablero de 8-puzzle 
- Utiliza el valor 0 (`kVacio`) para modelar el hueco o espacio libre donde se deslizan fichas
- ortogonalmente adyacentes 
 */
class Board
{
public:
    static constexpr int kRows = 3;    // Cantidad de filas de la cuadrícula 
    static constexpr int kCols = 3; // Cantidad de columnas de la cuadrícula 
    static constexpr int kEmpty = 0;    // Valor centinela que identifica la casilla vacía

    // Construye el tablero inicializado en el estado objetivo estándar:
    // [1, 2, 3]
    // [4, 5, 6]
    // [7, 8, 0]
    Board();

    // Devuelve el valor almacenado en (fila, columna) (o `kVacio` si está vacía).
    // Es const porque consultar el tablero no modifica su estado.
    int GetTile(int row, int col) const;

    // Comprueba que `(fila, columna)` esté dentro de límites y sea ortogonalmente
    // adyacente a kVacio (distancia Manhattan de 1 respecto al hueco).
    bool IsValidMove(int row, int col) const;

    // Si `EsMovimientoValido(fila, columna)` es true, intercambia la ficha en
    // con el hueco kVacio y devuelve true; si no es válido, deja el tablero intacto y devuelve false.
    bool MoveTile(int row, int col);

    // Verifica si todas las casillas coinciden con la configuración meta esperada
    bool IsSolved() const;

    // Evalúa si el estado actual pertenece a la componente conexa resoluble del 8-puzzle
    // (mediante paridad de inversiones en la secuencia lineal sin el 0)
    bool IsSolvable() const;

    // Restaura el tablero a la configuración meta
    void Reset();

    // Aplica cantidadMovimientos válidos consecutivos desde la meta; al partir de un estado
    // resoluble y mover legalmente, garantiza que el tablero resultante siempre tenga solución
    void ShuffleRandom(int moveCount);

    // Compara casilla por casilla si este tablero y otro tienen exactamente la misma distribución
    bool IsEqualTo(const Board &other) const;

    // Valida e instala un arreglo plano de 9 enteros (debe contener cada dígito 0..8 exactamente una vez).
    // Si la entrada es inválida o incompleta, rechaza el cambio y devuelve false sin alterar piezas.
    bool SetTiles(const int values[kRows * kCols]);

private:
    // Localiza las coordenadas `(fila, columna)` donde se encuentra `kVacio`
    void FindEmpty(int &row, int &col) const;

    int tiles[kRows][kCols]; // Matriz 3x3 con el estado actual de fichas y espacio vacío
};