#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include "Puntuaciones.h" // Provee RegistroPuntuaciones y los nodos/datos de puntuación para mostrar

/**
 * Componente de presentación encargado de renderizar el reporte de puntuaciones.
 * Recibe una referencia constante a `RegistroPuntuaciones` para leer los datos sin
 * modificar el historial ni asumir propiedad sobre la memoria de la lista enlazada.
 */
class VistaPuntuaciones
{
public:
    // Renderiza en pantalla el encabezado y la tabla con puesto/posición, alias,
    // puntos acumulados y fecha de cada entrada recorrida en registro.
    // Es const porque dibujar la vista no altera el estado de VistaPuntuaciones.
    void Draw(const RegistroPuntuaciones &registro) const;
};