#include "Heuristica.h"
#include <cstdlib>

// Distancia Manhattan: para cada pieza (sin contar el vacío) suma
// |fila actual - fila meta| + |columna actual - columna meta|
int HeuristicaManhattan::Calcular(const Tablero &actual, const Tablero &meta) const
{
    const int totalPiezas = Tablero::kFilas * Tablero::kColumnas;

    // Primero guardamos dónde va cada pieza en la meta (se recorre solo una vez)
    int filaMeta[totalPiezas];
    int columnaMeta[totalPiezas];
    for (int f = 0; f < Tablero::kFilas; f++)
    {
        for (int c = 0; c < Tablero::kColumnas; c++)
        {
            int pieza = meta.ObtenerPieza(f, c);
            filaMeta[pieza] = f;
            columnaMeta[pieza] = c;
        }
    }

    // Después sumamos la distancia de cada pieza del tablero actual
    int distancia = 0;
    for (int f = 0; f < Tablero::kFilas; f++)
    {
        for (int c = 0; c < Tablero::kColumnas; c++)
        {
            int pieza = actual.ObtenerPieza(f, c);
            if (pieza != Tablero::kVacio)
            {
                distancia += std::abs(f - filaMeta[pieza]) + std::abs(c - columnaMeta[pieza]);
            }
        }
    }
    return distancia;
}

// Piezas mal colocadas: cuenta las piezas (sin el vacío) que no coinciden con la meta
int HeuristicaHamming::Calcular(const Tablero &actual, const Tablero &meta) const
{
    int malColocadas = 0;
    for (int f = 0; f < Tablero::kFilas; f++)
    {
        for (int c = 0; c < Tablero::kColumnas; c++)
        {
            int pieza = actual.ObtenerPieza(f, c);
            if (pieza != Tablero::kVacio && pieza != meta.ObtenerPieza(f, c))
            {
                malColocadas++;
            }
        }
    }
    return malColocadas;
}
