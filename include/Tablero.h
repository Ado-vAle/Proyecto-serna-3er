#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción

/**
 * Representa el estado y las reglas de movimiento de un tablero de 8-puzzle 
 * Utiliza el valor 0 (`kVacio`) para modelar el hueco o espacio libre donde se deslizan fichas
 * ortogonalmente adyacentes 
 */
class Tablero
{
public:
    static constexpr int kFilas = 3;    // Cantidad de filas de la cuadrícula 
    static constexpr int kColumnas = 3; // Cantidad de columnas de la cuadrícula 
    static constexpr int kVacio = 0;    // Valor centinela que identifica la casilla vacía

    // Construye el tablero inicializado en el estado objetivo estándar:
    // [1, 2, 3]
    // [4, 5, 6]
    // [7, 8, 0]
    Tablero();

    // Devuelve el valor almacenado en (fila, columna) (o `kVacio` si está vacía).
    // Es const porque consultar el tablero no modifica su estado.
    int ObtenerPieza(int fila, int columna) const;

    // Comprueba que `(fila, columna)` esté dentro de límites y sea ortogonalmente
    // adyacente a kVacio (distancia Manhattan de 1 respecto al hueco).
    bool EsMovimientoValido(int fila, int columna) const;

    // Si `EsMovimientoValido(fila, columna)` es true, intercambia la ficha en
    // con el hueco kVacio y devuelve true; si no es válido, deja el tablero intacto y devuelve false.
    bool MoverPieza(int fila, int columna);

    // Verifica si todas las casillas coinciden con la configuración meta esperada
    bool EstaResuelto() const;

    // Evalúa si el estado actual pertenece a la componente conexa resoluble del 8-puzzle
    // (mediante paridad de inversiones en la secuencia lineal sin el 0)
    bool EsResoluble() const;

    // Restaura el tablero a la configuración meta
    void Reiniciar();

    // Aplica cantidadMovimientos válidos consecutivos desde la meta; al partir de un estado
    // resoluble y mover legalmente, garantiza que el tablero resultante siempre tenga solución
    void MezclarAleatorio(int cantidadMovimientos);

    // Compara casilla por casilla si este tablero y otro tienen exactamente la misma distribución
    bool EsIgualA(const Tablero &otro) const;

    // Valida e instala un arreglo plano de 9 enteros (debe contener cada dígito 0..8 exactamente una vez).
    // Si la entrada es inválida o incompleta, rechaza el cambio y devuelve false sin alterar piezas.
    bool EstablecerPiezas(const int valores[kFilas * kColumnas]);

private:
    // Localiza las coordenadas `(fila, columna)` donde se encuentra `kVacio`
    void BuscarVacio(int &fila, int &columna) const;

    int piezas[kFilas][kColumnas]; // Matriz 3x3 con el estado actual de fichas y espacio vacío
};