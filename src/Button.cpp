#include "Button.h"
#include <utility>

// Implementa la clase Button con raylib para gestionar un botón interactivo:
// Constructor: inicializa el rectángulo y mueve la etiqueta.
// Draw: cambia el fondo, dibuja el borde negro y centra el texto dentro del botón.
// IsClicked: devuelve verdadero si el cursor está sobre el botón y se presiona el clic izquierdo.

Button::Button(Rectangle bounds, std::string label)
    : bounds(bounds), label(std::move(label)) {}

void Button::Draw() const
{
    bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);
    Color background = hovered ? SKYBLUE : LIGHTGRAY;

    DrawRectangleRec(bounds, background);
    DrawRectangleLinesEx(bounds, 2, BLACK); // Borde negro de 2 píxeles

    // Centra el texto horizontal y verticalmente dentro del botón
    const int fontSize = 24;
    int textWidth = MeasureText(label.c_str(), fontSize);
    int textX = static_cast<int>(bounds.x + (bounds.width - textWidth) / 2);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) / 2);
    DrawText(label.c_str(), textX, textY, fontSize, DARKGRAY);
}

bool Button::IsClicked() const
{
    return CheckCollisionPointRec(GetMousePosition(), bounds) &&
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}