#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include "Scores.h" // Provee RegistroPuntuaciones y los nodos/datos de puntuación para mostrar

/**
- Componente de presentación encargado de renderizar el ranking de puntuaciones.
- Muestra solo las 10 mejores entradas, que deben estar ordenadas antes de dibujar.
 */
class ScoresView
{
public:
    // Cantidad máxima de puntuaciones que se muestran en el ranking
    static constexpr int kTopCount = 10;

    // Renderiza en pantalla el encabezado y la tabla con puesto/posición, alias,
    // puntos acumulados y fecha de cada entrada recorrida en registro.
    // Es const porque dibujar la vista no altera el estado de VistaPuntuaciones.
    void Draw(const ScoreRegistry &registry) const;
};