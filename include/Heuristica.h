#pragma once
#include "Tablero.h"

// Clase abstracta (Abstracción) que define qué debe hacer una heurística.
// Una heurística estima qué tan lejos está un tablero de la meta.
class Heuristica
{
public:
    virtual ~Heuristica() = default;

    // Método virtual puro: las clases hijas están obligadas a implementarlo (Polimorfismo)
    virtual int Calcular(const Tablero &actual, const Tablero &meta) const = 0;
};

// Clase hija (Herencia): suma las distancias |fila| + |columna| de cada pieza a su lugar meta
class HeuristicaManhattan : public Heuristica
{
public:
    int Calcular(const Tablero &actual, const Tablero &meta) const override;
};

// Clase hija (Herencia): cuenta cuántas piezas no están en su lugar (Hamming).
// Es más simple que Manhattan y sirve para comparar ambas heurísticas.
class HeuristicaHamming : public Heuristica
{
public:
    int Calcular(const Tablero &actual, const Tablero &meta) const override;
};
