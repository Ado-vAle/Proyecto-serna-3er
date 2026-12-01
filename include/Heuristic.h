#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include "Board.h" // Define el tipo Tablero usado para evaluar el estado actual frente a la meta

/**
- Interfaz abstracta para heurísticas de búsqueda en el 8-puzzle.
- Estima el costo restante desde actual hasta meta para guiar algoritmos como A*.
- Incluye destructor virtual por defecto para liberar correctamente objetos derivados
- destruidos a través de un puntero o referencia a Heuristica.
 */
class Heuristic
{
public:
    virtual ~Heuristic() = default;

    // Método virtual puro: obliga a las subclases a definir su cálculo heurístico 
    // y habilita el despacho dinámico (Polimorfismo) al recibir `const Heuristica &`.
    // Es const porque evaluar una heurística no altera ni `actual` ni `meta` ni el objeto.
    virtual int Calculate(const Board &current, const Board &goal) const = 0;
};

/**
- Heurística de distancia Manhattan.
- Suma la distancia en cuadrícula (|fila_actual - fila_meta| + |col_actual - col_meta|)
- de cada ficha hasta su posición objetivo. Es admisible en el 8-puzzle
- y más informada que Hamming, por que suele expandir menos nodos en A*.
 */
class ManhattanHeuristic : public Heuristic
{
public:
    // Calcula la distancia Manhattan total de las fichas respecto a `meta`
    int Calculate(const Board &current, const Board &goal) const override;
};

/**
- Heurística de fichas mal colocadas / Hamming.
- Cuenta cuántas fichas no ocupan su casilla final en meta.
- También es admisible, pero menos informada que Manhattan, lo que suele implicar
- mayor exploración de estados para llegar a la solución óptima.
 */
class HammingHeuristic : public Heuristic
{
public:
    // Cuenta las fichas que difieren de su posición en meta
    int Calculate(const Board &current, const Board &goal) const override;
};