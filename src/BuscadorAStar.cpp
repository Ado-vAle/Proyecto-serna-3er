#include "BuscadorAStar.h"
#include <set>
#include <algorithm>

// Convierte el tablero en un texto como "123456780" para identificarlo
std::string BuscadorAStar::TableroToString(const Tablero &t)
{
    std::string texto = "";
    for (int f = 0; f < Tablero::kFilas; f++)
    {
        for (int c = 0; c < Tablero::kColumnas; c++)
        {
            texto += std::to_string(t.ObtenerPieza(f, c));
        }
    }
    return texto;
}

// Recorre los padres desde el nodo final hasta la raíz y voltea la lista
std::vector<Tablero> BuscadorAStar::ConstruirCamino(const NodoAStar *final)
{
    std::vector<Tablero> camino;
    const NodoAStar *temporal = final;
    while (temporal != nullptr)
    {
        camino.push_back(temporal->tablero);
        temporal = temporal->padre;
    }
    std::reverse(camino.begin(), camino.end());
    return camino;
}

// Algoritmo A*: siempre expande el nodo con menor f = g + h
std::vector<Tablero> BuscadorAStar::Buscar(const Tablero &inicio, const Tablero &meta,
                                           const Heuristica &heuristica, int limiteNodos,
                                           bool &llegoMeta)
{
    llegoMeta = false;

    // Si inicio y meta tienen distinta paridad es imposible llegar, así que ni se busca
    if (inicio.EsResoluble() != meta.EsResoluble())
    {
        return std::vector<Tablero>();
    }

    std::priority_queue<NodoAStar *, std::vector<NodoAStar *>, ComparadorNodo> abiertos;
    std::set<std::string> visitados;
    std::vector<NodoAStar *> todosLosNodos; // Aquí se guardan todos para liberarlos al final

    // Direcciones en las que se puede mover el vacío: arriba, abajo, izquierda, derecha
    const int cambioFila[4] = {-1, 1, 0, 0};
    const int cambioColumna[4] = {0, 0, -1, 1};

    // Nodo raíz
    NodoAStar *raiz = new NodoAStar(inicio, 0, heuristica.Calcular(inicio, meta), nullptr);
    todosLosNodos.push_back(raiz);
    abiertos.push(raiz);

    NodoAStar *nodoMeta = nullptr;
    NodoAStar *nodoMasCercano = raiz; // Nodo con menor h, por si se acaba el límite
    int nodosExpandidos = 0;

    while (!abiertos.empty() && (limiteNodos == 0 || nodosExpandidos < limiteNodos))
    {
        // 1. Selección: sacamos el nodo con menor f
        NodoAStar *actual = abiertos.top();
        abiertos.pop();

        // ¿Ya llegamos a la meta?
        if (actual->tablero.EsIgualA(meta))
        {
            nodoMeta = actual;
            break;
        }

        // Si este estado ya se expandió antes, lo ignoramos
        std::string llave = TableroToString(actual->tablero);
        if (visitados.count(llave) > 0)
        {
            continue;
        }
        visitados.insert(llave);
        nodosExpandidos++;

        if (actual->h < nodoMasCercano->h)
        {
            nodoMasCercano = actual;
        }

        // 2. Buscamos dónde está el espacio vacío
        int filaVacio = 0;
        int columnaVacio = 0;
        for (int f = 0; f < Tablero::kFilas; f++)
        {
            for (int c = 0; c < Tablero::kColumnas; c++)
            {
                if (actual->tablero.ObtenerPieza(f, c) == Tablero::kVacio)
                {
                    filaVacio = f;
                    columnaVacio = c;
                }
            }
        }

        // 3. Expansión: generamos un sucesor por cada pieza vecina del vacío
        for (int i = 0; i < 4; i++)
        {
            int nuevaFila = filaVacio + cambioFila[i];
            int nuevaColumna = columnaVacio + cambioColumna[i];

            bool dentroDelTablero = nuevaFila >= 0 && nuevaFila < Tablero::kFilas &&
                                    nuevaColumna >= 0 && nuevaColumna < Tablero::kColumnas;
            if (!dentroDelTablero)
            {
                continue;
            }

            Tablero sucesor = actual->tablero;
            if (sucesor.MoverPieza(nuevaFila, nuevaColumna) &&
                visitados.count(TableroToString(sucesor)) == 0)
            {
                int g = actual->g + 1;
                int h = heuristica.Calcular(sucesor, meta);
                NodoAStar *nuevo = new NodoAStar(sucesor, g, h, actual);
                todosLosNodos.push_back(nuevo);
                abiertos.push(nuevo);
            }
        }
    }

    // Armamos el camino antes de liberar la memoria
    std::vector<Tablero> camino;
    if (nodoMeta != nullptr)
    {
        llegoMeta = true;
        camino = ConstruirCamino(nodoMeta);
    }
    else if (limiteNodos != 0)
    {
        // Se acabó el límite: nos quedamos con el camino al nodo más cercano a la meta
        camino = ConstruirCamino(nodoMasCercano);
    }

    // Liberamos todos los nodos creados
    for (size_t i = 0; i < todosLosNodos.size(); i++)
    {
        delete todosLosNodos[i];
    }

    return camino;
}

// Resuelve con la heurística de Manhattan
std::vector<Tablero> BuscadorAStar::Resolver(const Tablero &inicio, const Tablero &meta)
{
    HeuristicaManhattan manhattan;
    return Resolver(inicio, meta, manhattan);
}

// Resuelve con la heurística indicada; regresa vacío si no hay solución
std::vector<Tablero> BuscadorAStar::Resolver(const Tablero &inicio, const Tablero &meta,
                                             const Heuristica &heuristica)
{
    bool llegoMeta = false;
    std::vector<Tablero> camino = Buscar(inicio, meta, heuristica, 0, llegoMeta);
    if (!llegoMeta)
    {
        return std::vector<Tablero>();
    }
    return camino;
}

// Genera un árbol de tamaño limitado y regresa el primer paso hacia el nodo más cercano a la meta
Tablero BuscadorAStar::SugerirMovimiento(const Tablero &actual, const Tablero &meta)
{
    HeuristicaManhattan manhattan;
    bool llegoMeta = false;
    std::vector<Tablero> camino = Buscar(actual, meta, manhattan, kLimiteSugerencia, llegoMeta);

    if (camino.size() > 1)
    {
        return camino[1]; // El paso 0 es el estado actual, el 1 es el siguiente
    }
    return actual; // Sin sugerencia: se regresa el mismo tablero
}
