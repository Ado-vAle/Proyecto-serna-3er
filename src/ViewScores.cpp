#include "ViewScores.h"
#include <string>
#include "Palette.h" // Colores del ranking
#include "raylib.h"

namespace
{
    constexpr int kWidth = 800;

    // Dibuja texto centrado horizontalmente
    void DrawCenteredText(const std::string &text, int y, int fontSize, Color color)
    {
        int width = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), (kWidth - width) / 2, y, fontSize, color);
    }
}

// Dibuja el encabezado y las 10 mejores filas del registro, que ya viene ordenado de mayor a menor
void ScoresView::Draw(const ScoreRegistry &registry) const
{
    ClearBackground(Palette::kLilac);
    DrawCenteredText("MEJORES PUNTUACIONES", 40, 30, Palette::kDark);

    // Encabezados de columna
    DrawText("#", 150, 110, 20, Palette::kDark);
    DrawText("Nombre", 200, 110, 20, Palette::kDark);
    DrawText("Puntuacio", 450, 110, 20, Palette::kDark);
    DrawText("Fecha", 600, 110, 20, Palette::kDark);

    if (registry.First() == nullptr)
    {
        DrawCenteredText("No hay puntuaciones", 280, 24, Palette::kViolet);
    }

    // Recorre la lista y se detiene al llegar a 10 filas
    int y = 145;
    int position = 1;
    for (const Node *current = registry.First();
         current != nullptr && position <= kTopCount;
         current = current->next)
    {
        DrawText(std::to_string(position).c_str(), 150, y, 20, Palette::kDark);
        DrawText(current->data.alias.c_str(), 200, y, 20, Palette::kDark);
        DrawText(std::to_string(current->data.points).c_str(), 450, y, 20, Palette::kDark);
        DrawText(current->data.date.c_str(), 600, y, 20, Palette::kDark);
        y += 30;
        ++position;
    }

    DrawCenteredText("ESC: volver al menú", 560, 18, Palette::kMuted);
}