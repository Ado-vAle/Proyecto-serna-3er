//alexa Dileny González Nieto
#include "Heuristica.h"
#include <cstdlib>

// Distancia Manhattan: suma |fila actual - fila meta| + |columna actual - columna meta|
// de cada pieza (sin contar el vacío)
int HeuristicaManhattan::Calcular(const Tablero &actual, const Tablero &meta) const
{
    const int columnas = Tablero::kColumnas;
    const int total = Tablero::kFilas * columnas;

    // Posición (0 a 8) de cada pieza en el tablero actual y en la meta
    int posicionActual[total];
    int posicionMeta[total];
    for (int i = 0; i < total; i++)
    {
        posicionActual[actual.ObtenerPieza(i / columnas, i % columnas)] = i;
        posicionMeta[meta.ObtenerPieza(i / columnas, i % columnas)] = i;
    }

    int distancia = 0;
    for (int pieza = 1; pieza < total; pieza++) // Se salta el 0 (espacio vacío)
    {
        distancia += std::abs(posicionActual[pieza] / columnas - posicionMeta[pieza] / columnas) +
                     std::abs(posicionActual[pieza] % columnas - posicionMeta[pieza] % columnas);
    }
    return distancia;
}

// Piezas mal colocadas: cuenta las piezas (sin el vacío) que no están en su lugar meta
int HeuristicaHamming::Calcular(const Tablero &actual, const Tablero &meta) const
{
    const int columnas = Tablero::kColumnas;
    int malColocadas = 0;
    for (int i = 0; i < Tablero::kFilas * columnas; i++)
    {
        int pieza = actual.ObtenerPieza(i / columnas, i % columnas);
        if (pieza != Tablero::kVacio && pieza != meta.ObtenerPieza(i / columnas, i % columnas))
        {
            malColocadas++;
        }
    }
    return malColocadas;
}