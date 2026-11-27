#pragma once
#include <vector>
#include <queue>
#include <string>
#include "Tablero.h"
#include "Heuristica.h"

// Nodo del árbol de búsqueda de A*
struct NodoAStar
{
    Tablero tablero; // Estado del juego en este nodo
    int g;           // Costo real: movimientos desde el inicio (profundidad)
    int h;           // Heurística: estimación de lo que falta para la meta
    int f;           // f(n) = g(n) + h(n)
    NodoAStar *padre; // Nodo del que viene (nullptr en la raíz)

    NodoAStar(const Tablero &t, int _g, int _h, NodoAStar *p)
        : tablero(t), g(_g), h(_h), f(_g + _h), padre(p) {}
};

// Comparador para que la cola de prioridad saque primero el menor f
// (si hay empate, saca el que tenga menor h, es decir, el más cercano a la meta)
struct ComparadorNodo
{
    bool operator()(const NodoAStar *a, const NodoAStar *b) const
    {
        if (a->f != b->f)
        {
            return a->f > b->f;
        }
        return a->h > b->h;
    }
};

// Busca soluciones del 8-puzzle con el algoritmo A*
class BuscadorAStar
{
public:
    // Máximo de nodos que se expanden al sugerir un movimiento (controla el tamaño del árbol)
    static constexpr int kLimiteSugerencia = 2000;

    // Resuelve el puzzle usando Manhattan y regresa los tableros del camino
    // (el primero es el inicio y el último la meta). Regresa vacío si no hay solución.
    static std::vector<Tablero> Resolver(const Tablero &inicio, const Tablero &meta);

    // Igual que el anterior, pero con la heurística que se le indique (Polimorfismo)
    static std::vector<Tablero> Resolver(const Tablero &inicio, const Tablero &meta,
                                         const Heuristica &heuristica);

    // Para el modo manual: regresa el tablero que resulta del siguiente movimiento sugerido.
    // Si no hay sugerencia, regresa el mismo tablero.
    static Tablero SugerirMovimiento(const Tablero &actual, const Tablero &meta);

private:
    // Busca el camino. Si limiteNodos es 0 no hay límite. llegoMeta indica si se encontró la meta;
    // si se acaba el límite, el camino regresado va hacia el nodo más cercano a la meta.
    static std::vector<Tablero> Buscar(const Tablero &inicio, const Tablero &meta,
                                       const Heuristica &heuristica, int limiteNodos,
                                       bool &llegoMeta);

    // Sigue los padres desde un nodo hasta la raíz y regresa el camino en orden
    static std::vector<Tablero> ConstruirCamino(const NodoAStar *final);

    // Convierte un tablero a texto para guardarlo en el conjunto de visitados
    static std::string TableroToString(const Tablero &t);
};
