#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <vector>
#include <queue>
#include <string>
#include "Tablero.h" // Representación del estado del 8-puzzle y generación de movimientos
#include "Heuristica.h"// Interfaz base para calcular h(n) (ej. distancia Manhattan)

// Nodo del árbol de búsqueda de A*
/**
 * Representa un estado explorado dentro del árbol/grafo de búsqueda A*.
 * Cada nodo guarda el tablero, los costos de evaluación y un enlace al predecesor
 * para reconstruir la ruta desde la meta hasta el inicio.
 */
struct NodoAStar
{
    Tablero tablero;  // Configuración actual de las fichas del puzzle
    int g;            // Costo acumulado desde el nodo inicial (número de pasos realizados)
    int h;            // Costo heurístico estimado desde este estado hasta el estado meta
    int f;            // Costo total estimado: f(n) = g(n) + h(n)
    NodoAStar *padre; // Puntero al nodo padre para reconstruir el camino (nullptr en la raíz)

    // Constructor: calcula f automáticamente a partir de g y h
    NodoAStar(const Tablero &t, int _g, int _h, NodoAStar *p)
        : tablero(t), g(_g), h(_h), f(_g + _h), padre(p) {}
};

/**
 * Funtor de comparación para std::priority_queue.
 * Nota: std::priority_queue es por defecto un max-heap (pone al frente lo que evalúe
 * como "mayor"). Al devolver `a->f > b->f`, se invierte el orden para que el nodo
 * con MENOR f tenga mayor prioridad y salga primero.
 */
struct ComparadorNodo
{
    bool operator()(const NodoAStar *a, const NodoAStar *b) const
    {
        if (a->f != b->f)
        {
            return a->f > b->f; // Prioriza menor costo total f(n)
        }
        return a->h > b->h;// Desempate: prioriza menor h(n) (más cerca en estimación)
    }
};

/**
 * Motor de búsqueda A* para resolver o asistir en el 8-puzzle.
 * Todos sus métodos son estáticos, por lo que no requiere instanciar un objeto.
 */
class BuscadorAStar
{
public:
    // Límite de expansiones en modo sugerencia para evitar latencia en partidas interactivas
    static constexpr int kLimiteSugerencia = 2000;

    // Sobrecarga por defecto: resuelve usando la heurística estándar (ej. Manhattan)
    static std::vector<Tablero> Resolver(const Tablero &inicio, const Tablero &meta);

    // Sobrecarga polimórfica: permite inyectar cualquier estrategia que herede de Heuristica
    static std::vector<Tablero> Resolver(const Tablero &inicio, const Tablero &meta,
                                         const Heuristica &heuristica);

    // Calcula el siguiente estado recomendado desde `actual` hacia `meta`
    // (útil para pistas o modo asistido; devuelve `actual` si no hay movimiento válido)
    static Tablero SugerirMovimiento(const Tablero &actual, const Tablero &meta);

private:
   // Núcleo interno de búsqueda A*:
    // - limiteNodos == 0 significa búsqueda sin tope de expansiones.
    // - llegoMeta indica si se alcanzó exactamente `meta`.
    // - Si se agota limiteNodos sin llegar a `meta`, construye la ruta hacia el mejor nodo visto.
    static std::vector<Tablero> Buscar(const Tablero &inicio, const Tablero &meta,
                                       const Heuristica &heuristica, int limiteNodos,
                                       bool &llegoMeta);

    // Recorre punteros `padre` desde `final` hasta la raíz e invierte el orden para
    // devolver el camino de [inicio ... meta]
    static std::vector<Tablero> ConstruirCamino(const NodoAStar *final);

    // Serializa el tablero a std::string para usarlo como clave en estructuras de visitados
    // (como std::unordered_set o std::set)
    static std::string TableroToString(const Tablero &t);
};
