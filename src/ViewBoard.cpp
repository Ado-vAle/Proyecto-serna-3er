#include "ViewBoard.h"
#include <string>
#include "raylib.h"

namespace
{
    constexpr int kCellSize = 100;     // Ancho y alto de cada casilla en pixeles
    constexpr int kOriginX = 250;      // Esquina superior izquierda del tablero (centrado en 800)
    constexpr int kOriginY = 130;
    constexpr int kFontSize = 40;      // Tamano de los numeros de las fichas
    constexpr int kShuffleMoves = 30;  // Movimientos con los que se mezcla la partida

    // Dibuja texto centrado horizontalmente en la pantalla de 800 pixeles
    void DrawCenteredText(const std::string &text, int y, int fontSize, Color color)
    {
        int width = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), (800 - width) / 2, y, fontSize, color);
    }
}

BoardView::BoardView(Board &gameBoard)
    : board(gameBoard), moves(0), returnToMenu(false), finishConfirmed(false) {}

void BoardView::StartGame()
{
    board.ShuffleRandom(kShuffleMoves);
    moves = 0;
    returnToMenu = false;
    finishConfirmed = false;
}

void BoardView::Update()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        returnToMenu = true;
        return;
    }

    if (board.IsSolved())
    {
        // Con el tablero resuelto los clics no mueven piezas; ENTER confirma el puntaje
        if (IsKeyPressed(KEY_ENTER))
        {
            finishConfirmed = true;
        }
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        ProcessClick();
    }
}

void BoardView::Draw() const
{
    ClearBackground(RAYWHITE);
    DrawCenteredText("PARTIDA MANUAL", 40, 30, BLACK);

    for (int row = 0; row < Board::kRows; ++row)
    {
        for (int col = 0; col < Board::kCols; ++col)
        {
            DrawCell(row, col);
        }
    }

    DrawCenteredText("Movimientos: " + std::to_string(moves), 470, 24, DARKGRAY);

    if (board.IsSolved())
    {
        DrawCenteredText("Resuelto! Puntos: " + std::to_string(GetPointsEarned()), 505, 30, DARKGREEN);
        DrawCenteredText("ENTER: guardar puntaje   ESC: salir sin guardar", 555, 18, GRAY);
    }
    else
    {
        DrawCenteredText("Clic en una ficha junto al espacio libre  |  ESC: menu", 555, 18, GRAY);
    }
}

bool BoardView::IsFinishConfirmed() const
{
    return finishConfirmed;
}

int BoardView::GetPointsEarned() const
{
    return CalculatePoints(moves);
}

int BoardView::CalculatePoints(int moves)
{
    int points = 1000 - 10 * moves;
    return points < 100 ? 100 : points;
}

void BoardView::ProcessClick()
{
    // Calcula la posición relativa al tablero; si cae fuera, no hay nada que hacer
    Vector2 mouse = GetMousePosition();
    int x = static_cast<int>(mouse.x) - kOriginX;
    int y = static_cast<int>(mouse.y) - kOriginY;
    if (x < 0 || y < 0)
    {
        return;
    }

    int col = x / kCellSize;
    int row = y / kCellSize;
    if (row >= Board::kRows || col >= Board::kCols)
    {
        return;
    }

    // Solo cuenta el movimiento si Tablero lo aceptó
    if (board.MoveTile(row, col))
    {
        ++moves;
    }
}

void BoardView::DrawCell(int row, int col) const
{
    Rectangle area{
        static_cast<float>(kOriginX + col * kCellSize),
        static_cast<float>(kOriginY + row * kCellSize),
        static_cast<float>(kCellSize),
        static_cast<float>(kCellSize)};

    int value = board.GetTile(row, col);
    if (value == Board::kEmpty)
    {
        // El espacio libre solo se marca con un contorno suave
        DrawRectangleLinesEx(area, 1, LIGHTGRAY);
        return;
    }

    // Azul si la ficha se puede mover, gris si no
    bool movable = board.IsValidMove(row, col);
    Color background = movable ? SKYBLUE : LIGHTGRAY;
    DrawRectangleRec(area, background);
    DrawRectangleLinesEx(area, 3, DARKGRAY);

    std::string number = std::to_string(value);
    int width = MeasureText(number.c_str(), kFontSize);
    int textX = static_cast<int>(area.x) + (kCellSize - width) / 2;
    int textY = static_cast<int>(area.y) + (kCellSize - kFontSize) / 2;
    DrawText(number.c_str(), textX, textY, kFontSize, DARKGRAY);
}

bool BoardView::IsReturnToMenuRequested() const
{
    return returnToMenu;
}