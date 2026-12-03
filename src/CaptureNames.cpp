#include "CaptureName.h"
#include "Palette.h" // Colores de la pantalla de alias
#include "raylib.h"

namespace
{
    constexpr int kWidth = 800; // Ancho de la ventana, para centrar el texto

    // Dibuja texto centrado horizontalmente en una coordenada Y dada
    void DrawCenteredText(const std::string &text, int y, int fontSize, Color color)
    {
        int width = MeasureText(text.c_str(), fontSize); // Calcula el ancho del texto en píxeles
        DrawText(text.c_str(), (kWidth - width) / 2, y, fontSize, color);
    }
}

// Reinicia el estado del componente: borra el texto escrito y quita la confirmación
void AliasInput::Reset()
{
    text.clear();
    confirmed = false;
}

// Actualiza la entrada de texto y las teclas de control en el fotograma actual
void AliasInput::Update()
{
    // GetCharPressed entrega los caracteres escritos en este frame (vacía la cola de entrada)
    int key = GetCharPressed();
    while (key > 0)
    {
        // Solo caracteres imprimibles de ASCII. El ';' se excluye porque separa campos en el archivo
        bool valid = key >= 32 && key <= 126 && key != ';';
        if (valid && static_cast<int>(text.size()) < kMaxLength)
        {
            text += static_cast<char>(key);
        }
        key = GetCharPressed(); // Obtiene el siguiente carácter en cola si hubo más de uno en el frame
    }

    // Borra el último carácter si se pulsa retroceso y hay texto disponible
    if (IsKeyPressed(KEY_BACKSPACE) && !text.empty())
    {
        text.pop_back();
    }

    // Confirma el alias si se pulsa Enter y el campo no está vacío
    if (IsKeyPressed(KEY_ENTER) && !text.empty())
    {
        confirmed = true;
    }
}

// Renderiza la pantalla de captura de alias
void AliasInput::Draw() const
{
    ClearBackground(Palette::kLilac); // Fondo lila de la paleta
    DrawCenteredText("Escribe tu alias", 150, 30, Palette::kDark);

    // Dibuja el recuadro del campo de texto y muestra lo que el usuario ha escrito
    Rectangle box{200.0f, 260.0f, 400.0f, 50.0f};
    DrawRectangleLinesEx(box, 2, Palette::kDark);
    DrawText(text.c_str(), 215, 272, 26, Palette::kDark);

    // Muestra las instrucciones de teclas en la parte inferior
    DrawCenteredText("ENTER: confirmar   BORRAR: corregir   ESC: cancelar", 360, 18, Palette::kMuted);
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