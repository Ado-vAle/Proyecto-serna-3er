#include "CaptureName.h"
#include "raylib.h"

namespace
{
    constexpr int kWidth = 800; // Ancho de la ventana, para centrar el texto

    // Dibuja texto centrado horizontalmente
    void DrawCenteredText(const std::string &text, int y, int fontSize, Color color)
    {
        int width = MeasureText(text.c_str(), fontSize);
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
    // GetCharPressed entrega los caracteres escritos en este frame
    int key = GetCharPressed();
    while (key > 0)
    {
        // Solo caracteres imprimibles de ASCII. El ';' se excluye porque separa campos en el archivo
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

void AliasInput::Draw() const
{
    ClearBackground(RAYWHITE);
    DrawCenteredText("Escribe tu alias", 150, 30, BLACK);

    Rectangle box{200.0f, 260.0f, 400.0f, 50.0f};
    DrawRectangleLinesEx(box, 2, DARKGRAY);
    DrawText(text.c_str(), 215, 272, 26, DARKGRAY);

    DrawCenteredText("ENTER: confirmar   BORRAR: corregir   ESC: cancelar", 360, 18, GRAY);
}

bool AliasInput::IsConfirmed() const
{
    return confirmed;
}

const std::string &AliasInput::GetAlias() const
{
    return text;
}