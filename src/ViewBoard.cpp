#include "ViewBoard.h"
#include <cmath>   // std::ceil para mostrar el tiempo restante
#include <string>
#include <vector>  // std::vector para el camino que devuelve A*
#include "AlgorithmAstar.h" // Motor A* usado para sugerir jugadas y medir la distancia
#include "Palette.h"        // Colores del juego
#include "raylib.h"

namespace
{
    constexpr int kCellSize = 100;    // Ancho y alto de cada casilla en pixeles
    constexpr int kOriginX = 250;     // Esquina superior izquierda del tablero
    constexpr int kOriginY = 130;
    constexpr int kFontSize = 40;     // Tamano de los numeros de las fichas

    // Movimientos de mezcla por nivel: a más movimientos, más lejos queda el tablero de la meta
    constexpr int kEasyShuffleMoves = 10;      // Nivel 1: el tablero empieza cerca de la meta
    constexpr int kChallengeShuffleMoves = 30; // Nivel 2: profundidad máxima de la mezcla

    // Rango de dificultad del nivel 2: distancia óptima (en movimientos) desde el tablero a la meta
    constexpr int kChallengeMinDistance = 20; // Ni tan cerca que sea trivial
    constexpr int kChallengeMaxDistance = 30; // La mezcla de 30 pasos nunca supera este valor

    // Tope de intentos para no repetir mezclas indefinidamente si el rango es muy estrecho
    constexpr int kMaxShuffleAttempts = 100;

    // Dibuja texto centrado horizontalmente en la pantalla de 800 pixeles
    void DrawCenteredText(const std::string &text, int y, int fontSize, Color color)
    {
        int width = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), (800 - width) / 2, y, fontSize, color);
    }

    // Mezcla el tablero y repite hasta que A* confirme que la distancia óptima está en el rango.
    // Cada mezcla parte de la meta, así que el resultado siempre es resoluble.
    void ShuffleChallengeBoard(Board &board)
    {
        for (int attempt = 0; attempt < kMaxShuffleAttempts; ++attempt)
        {
            board.ShuffleRandom(kChallengeShuffleMoves);

            // La meta por defecto de Board es la estándar; A* devuelve el camino óptimo
            std::vector<Board> camino = AStarSolver::Solve(board, Board());
            int distance = static_cast<int>(camino.size()) - 1; // Pasos mínimos reales

            if (distance >= kChallengeMinDistance && distance <= kChallengeMaxDistance)
            {
                return; // Mezcla aceptada
            }
        }
        // Si no se halló en el tope, queda la última mezcla: sigue siendo resoluble
    }
}

// Inicializa la vista; el orden de la lista coincide con el orden de declaración en el encabezado
BoardView::BoardView(Board &gameBoard)
    : board(gameBoard),
      moves(0),
      challenge(false),
      lost(false),
      timeLeft(kChallengeSeconds),
      returnToMenu(false),
      finishConfirmed(false),
      suggestButton(Rectangle{300.0f, 500.0f, 200.0f, 36.0f}, "Sugerir"),
      suggestedRow(-1),
      suggestedCol(-1) {}

// Mezcla el tablero según el nivel y reinicia contadores, tiempo y banderas
void BoardView::StartGame(bool challengeMode)
{
    if (challengeMode)
    {
        ShuffleChallengeBoard(board); // Nivel 2: distancia controlada con A*
    }
    else
    {
        board.ShuffleRandom(kEasyShuffleMoves); // Nivel 1: mezcla libre
    }

    moves = 0;
    challenge = challengeMode;
    lost = false;
    timeLeft = kChallengeSeconds;
    returnToMenu = false;
    finishConfirmed = false;
    ClearSuggestion();
}

// Revisa ESC, la victoria, el tiempo del nivel 2, la sugerencia y los clics del frame actual
void BoardView::Update()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        returnToMenu = true;
        return;
    }

    if (board.IsSolved())
    {
        // Con el tablero resuelto el tiempo se detiene y ENTER confirma el puntaje
        if (IsKeyPressed(KEY_ENTER))
        {
            finishConfirmed = true;
        }
        return;
    }

    // Si la partida ya se perdió, solo sirve ESC
    if (lost)
    {
        return;
    }

    // En el nivel 2 el tiempo corre mientras la partida sigue viva
    if (challenge)
    {
        timeLeft -= GetFrameTime();
        if (timeLeft <= 0.0f)
        {
            timeLeft = 0.0f;
            lost = true;
            ClearSuggestion();
            return;
        }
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

// Dibuja el tablero, el marcador de movimientos y tiempo, y el estado de la partida
void BoardView::Draw() const
{
    ClearBackground(Palette::kLilac);
    DrawCenteredText(challenge ? "NIVEL 2: RETO" : "NIVEL 1: PARTIDA LIBRE", 40, 30, Palette::kDark);

    for (int row = 0; row < Board::kRows; ++row)
    {
        for (int col = 0; col < Board::kCols; ++col)
        {
            DrawCell(row, col);
        }
    }

    // Marco índigo alrededor de la ficha que A* sugiere mover
    if (suggestedRow >= 0)
    {
        Rectangle area{
            static_cast<float>(kOriginX + suggestedCol * kCellSize),
            static_cast<float>(kOriginY + suggestedRow * kCellSize),
            static_cast<float>(kCellSize),
            static_cast<float>(kCellSize)};
        DrawRectangleLinesEx(area, 5, Palette::kWarning);
    }

    // Línea de estado: en el nivel 2 muestra movimientos restantes y tiempo
    std::string status = "Movimientos: " + std::to_string(moves);
    if (challenge)
    {
        status += " / " + std::to_string(kChallengeMaxMoves) +
                  "   Tiempo: " + std::to_string(static_cast<int>(std::ceil(timeLeft))) + " s";
    }
    DrawCenteredText(status, 470, 24, Palette::kDark);

    if (board.IsSolved())
    {
        DrawCenteredText("Resuelto! Puntos: " + std::to_string(GetPointsEarned()), 505, 30, Palette::kSuccess);
        DrawCenteredText("ENTER: guardar puntaje   ESC: salir sin guardar", 555, 18, Palette::kMuted);
    }
    else if (lost)
    {
        std::string reason = timeLeft <= 0.0f ? "Se acabó el tiempo" : "Se acabaron los movimientos";
        DrawCenteredText(reason + ". Partida sin puntaje.", 505, 26, Palette::kWarning);
        DrawCenteredText("ESC: volver al menú", 555, 18, Palette::kMuted);
    }
    else
    {
        suggestButton.Draw();
        if (!hint.empty())
        {
            DrawCenteredText(hint, 542, 18, Palette::kDark);
        }
        DrawCenteredText("Clic en una ficha junto al hueco  |  H: sugerencia  |  ESC: menu", 568, 18, Palette::kMuted);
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

// Convierte el clic en una casilla y, si el movimiento es válido, lo aplica.
// En el nivel 2, si se llega al límite sin resolver, la partida se pierde.
void BoardView::ProcessClick()
{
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
        ClearSuggestion();

        // Llegar al límite sin resolver pierde el nivel 2
        if (!board.IsSolved() && challenge && moves >= kChallengeMaxMoves)
        {
            lost = true;
        }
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

// Quita la marca y el mensaje de sugerencia
void BoardView::ClearSuggestion()
{
    suggestedRow = -1;
    suggestedCol = -1;
    hint.clear();
}

// Dibuja una celda individual del tablero con los colores de la paleta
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
        // El espacio libre solo se marca con un contorno lavanda
        DrawRectangleLinesEx(area, 1, Palette::kLavender);
        return;
    }

    // Periwinkle si la ficha se puede mover, orquídea si no
    bool movable = board.IsValidMove(row, col);
    Color background = movable ? Palette::kPeriwinkle : Palette::kOrchid;
    DrawRectangleRec(area, background);
    DrawRectangleLinesEx(area, 3, Palette::kDark);

    std::string number = std::to_string(value);
    int width = MeasureText(number.c_str(), kFontSize);
    int textX = static_cast<int>(area.x) + (kCellSize - width) / 2;
    int textY = static_cast<int>(area.y) + (kCellSize - kFontSize) / 2;
    DrawText(number.c_str(), textX, textY, kFontSize, Palette::kDark);
}

bool BoardView::IsReturnToMenuRequested() const
{
    return returnToMenu;
}