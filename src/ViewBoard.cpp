#include "ViewBoard.h"
#include <string>
#include "AlgorithmAstar.h" // Motor A* usado para sugerir jugadas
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

// Inicializa la vista con el botón Sugerir debajo del contador de movimientos
BoardView::BoardView(Board &gameBoard)
    : board(gameBoard),
      moves(0),
      returnToMenu(false),
      finishConfirmed(false),
      suggestButton(Rectangle{300.0f, 500.0f, 200.0f, 36.0f}, "Sugerir"),
      suggestedRow(-1),
      suggestedCol(-1) {}

// Mezcla el tablero y reinicia contadores, banderas y sugerencia
void BoardView::StartGame()
{
    board.ShuffleRandom(kShuffleMoves);
    moves = 0;
    returnToMenu = false;
    finishConfirmed = false;
    ClearSuggestion();
}

// Revisa ESC, el botón Sugerir o la tecla H, el resultado y los clics del frame actual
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

    // Pedir sugerencia no mueve ninguna ficha, por eso se atiende antes que los clics
    if (suggestButton.IsClicked() || IsKeyPressed(KEY_H))
    {
        RequestSuggestion();
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        ProcessClick();
    }
}

// Dibuja el tablero, la sugerencia activa y los controles inferiores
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

    // Marco naranja alrededor de la ficha que A* sugiere mover
    if (suggestedRow >= 0)
    {
        Rectangle area{
            static_cast<float>(kOriginX + suggestedCol * kCellSize),
            static_cast<float>(kOriginY + suggestedRow * kCellSize),
            static_cast<float>(kCellSize),
            static_cast<float>(kCellSize)};
        DrawRectangleLinesEx(area, 5, ORANGE);
    }

    DrawCenteredText("Movimientos: " + std::to_string(moves), 470, 24, DARKGRAY);

    if (board.IsSolved())
    {
        DrawCenteredText("Resuelto! Puntos: " + std::to_string(GetPointsEarned()), 505, 30, DARKGREEN);
        DrawCenteredText("ENTER: guardar puntaje   ESC: salir sin guardar", 555, 18, GRAY);
    }
    else
    {
        suggestButton.Draw();
        if (!hint.empty())
        {
            DrawCenteredText(hint, 542, 18, DARKBLUE);
        }
        DrawCenteredText("Clic en una ficha junto al hueco  |  H: sugerencia  |  ESC: menu", 568, 18, GRAY);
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

// Convierte el clic en una casilla y, si el movimiento es válido, lo aplica y borra la sugerencia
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

    // Solo cuenta el movimiento si Tablero lo aceptó; la sugerencia ya no aplica después
    if (board.MoveTile(row, col))
    {
        ++moves;
        ClearSuggestion();
    }
}

// Pide a A* el siguiente paso hacia la meta estándar y marca la ficha que debe moverse
void BoardView::RequestSuggestion()
{
    ClearSuggestion();

    // Meta estándar: 1 2 3 / 4 5 6 / 7 8 _
    Board goal;
    Board suggested = AStarSolver::SuggestMove(board, goal);

    if (suggested.IsEqualTo(board))
    {
        hint = "No hay una jugada sugerida.";
        return;
    }

    // La ficha a mover es la que ocupa en el tablero actual la casilla que en la
    // sugerencia queda vacía (ahí se movió el hueco)
    for (int row = 0; row < Board::kRows; ++row)
    {
        for (int col = 0; col < Board::kCols; ++col)
        {
            if (board.GetTile(row, col) != suggested.GetTile(row, col) &&
                suggested.GetTile(row, col) == Board::kEmpty)
            {
                suggestedRow = row;
                suggestedCol = col;
            }
        }
    }
    hint = "Sugerencia: haz clic en la ficha resaltada.";
}

// Quita la marca naranja y el mensaje de sugerencia
void BoardView::ClearSuggestion()
{
    suggestedRow = -1;
    suggestedCol = -1;
    hint.clear();
}

// Dibuja una celda individual del tablero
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

// Indica si el usuario pidió volver al menú con ESC
bool BoardView::IsReturnToMenuRequested() const
{
    return returnToMenu;
}