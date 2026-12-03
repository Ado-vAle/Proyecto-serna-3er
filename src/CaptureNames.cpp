#include "CaptureName.h"
#include "raylib.h"
#include "Palette.h"

// Implementa AliasInput con raylib para capturar, validar y dibujar el alias del
// usuario en una pantalla:
// Reset: limpia el texto y restablece la confirmación.
// Update: lee caracteres ASCII imprimibles hasta el limite,
// borra con retroceso y confirma con enter si no está vacío.
// Draw: dibuja el fondo, el título centrado, el cuadro del texto y las instrucciones.
// IsConfirmed / GetAlias: consultan el estado de confirmación y el alias capturado.

namespace
{
    constexpr int kWidth = 800; 

    void DrawCenteredText(const std::string &text, int y, int fontSize, Color color)
    {
        int width = MeasureText(text.c_str(), fontSize); // Calcula el ancho del texto en píxeles
        DrawText(text.c_str(), (kWidth - width) / 2, y, fontSize, color);
    }
}

void AliasInput::Reset()
{
    text.clear();
    confirmed = false;
}

void AliasInput::Update()
{
    int key = GetCharPressed();
    while (key > 0)
    {
        bool valid = key >= 32 && key <= 126 && key != ';';
        if (valid && static_cast<int>(text.size()) < kMaxLength)
        {
            text += static_cast<char>(key);
        }
        key = GetCharPressed(); 
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !text.empty())
    {
        text.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER) && !text.empty())
    {
        confirmed = true;
    }
}

// Renderiza la pantalla de captura de alias
void AliasInput::Draw() const{
    ClearBackground(WHITE); // Limpia el fondo con blanco suave de raylib
    DrawCenteredText("Escribe tu alias", 150, 30, BLACK);

    Rectangle box{200.0f, 260.0f, 400.0f, 50.0f};
    DrawRectangleLinesEx(box, 2, DARKGRAY);
    DrawText(text.c_str(), 215, 272, 26, DARKGRAY);

    DrawCenteredText("ENTER: confirmar   BORRAR: corregir   ESC: cancelar", 360, 18, GRAY);
}

// Indica si el usuario ya confirmó su alias con ENTER
bool AliasInput::IsConfirmed() const
{
    return confirmed;
}

// Devuelve una referencia constante al alias ingresado para evitar copias
const std::string &AliasInput::GetAlias() const
{
    return text;
}