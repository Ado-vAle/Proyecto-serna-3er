#pragma once // Evita que este archivo de cabecera se incluya más de una vez al compilar
#include <string>
#include "raylib.h" // Provee Rectangle y funciones de dibujo/entrada (DrawRectangleRec, GetMousePosition, etc.)

/**
 * Componente de interfaz (UI) para un botón rectangular interactivo en raylib.
 * Encapsula la geometría del botón, su etiqueta de texto y la lógica de renderizado y clic.
 */
class Button
{
public:
    // Construye el botón definiendo su rectángulo (x, y, ancho, alto) y el texto visible
    Button(Rectangle bounds, std::string label);
    // Renderiza el botón en el frame actual; cambia de aspecto cuando el cursor está encima (hover)
    // Es const porque dibujar no modifica el estado interno de Button
    void Draw() const;

    // Evalúa en el frame actual si hubo hover y clic izquierdo (p. ej. IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    // Es const porque consultar la entrada del usuario no altera los miembros del botón
    bool IsClicked() const;

private:
    Rectangle bounds;  // Coordenadas (x, y) y dimensiones (width, height) en píxeles dentro de la ventana
    std::string label; // Texto centrado o alineado dentro del rectángulo del botón
};