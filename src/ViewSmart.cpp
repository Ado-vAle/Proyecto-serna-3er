//Alexa Dileny González Nieto 25/11/2026 - 29/11/2026
#include "ViewSmart.h"
#include "AlgorithmAstar.h"
#include "Button.h"
#include "Palette.h" // Colores del modo inteligente
#include <utility>

// Prepara la sesión; si el inicio es aleatorio se confirma de una vez
void SmartView::Start(bool random, bool standard)
{
    standardGoal = standard;
    phase = SmartPhase::EditingStart;
    steps.clear();
    currentStep = 0;
    autoPlay = false;
    message = "";
    returnToMenu = false;

    Board initialBoard;
    if (random)
    {
        initialBoard.ShuffleRandom(kShuffleMoves);
    }
    LoadValues(initialBoard);
    if (random)
    {
        ConfirmEditing();
    }
}

bool SmartView::IsReturnToMenuRequested() const
{
    return returnToMenu;
}

// Copia un tablero al arreglo que se muestra en pantalla
void SmartView::LoadValues(const Board &board)
{
    for (int i = 0; i < kTotalCells; i++)
    {
        values[i] = board.GetTile(i / Board::kCols, i % Board::kCols);
    }
    selectedCell = -1;
}

// Valida el tablero armado y pasa a la siguiente fase
void SmartView::ConfirmEditing()
{
    Board chosen;
    if (!chosen.SetTiles(values))
    {
        message = "El tablero no es valido.";
        return;
    }
    message = "";

    if (phase == SmartPhase::EditingStart)
    {
        start = chosen;
        if (!standardGoal)
        {
            phase = SmartPhase::EditingGoal;
            LoadValues(Board());
            return;
        }
        goal = Board();
    }
    else
    {
        goal = chosen;
    }

    // Si la paridad es distinta, no se puede llegar de un tablero al otro
    if (start.IsSolvable() != goal.IsSolvable())
    {
        message = "No se puede llegar de ese inicio a esa meta. Intercambia dos fichas.";
        return;
    }
    StartSolving();
}

// Calcula la solución con A* y muestra el primer paso
void SmartView::StartSolving()
{
    steps = AStarSolver::Solve(start, goal);
    if (steps.empty())
    {
        message = "No se encontro solucion.";
        return;
    }
    phase = SmartPhase::Playing;
    autoPlay = false;
    GoToStep(0);
}

// Muestra el paso indicado sin salirse del rango de la solución
void SmartView::GoToStep(int step)
{
    int last = static_cast<int>(steps.size()) - 1;
    if (step < 0)
    {
        step = 0;
    }
    if (step > last)
    {
        step = last;
    }
    currentStep = step;
    LoadValues(steps[currentStep]);
}

void SmartView::Update()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        returnToMenu = true;
        return;
    }
    if (phase == SmartPhase::Playing)
    {
        UpdatePlayback();
    }
    else
    {
        UpdateEditing();
    }
}

// Clic en una casilla la elige; clic en otra las intercambia
void SmartView::UpdateEditing()
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < kTotalCells; i++)
        {
            if (CheckCollisionPointRec(GetMousePosition(), CellRect(i)))
            {
                message = "";
                if (selectedCell == -1)
                {
                    selectedCell = i;
                }
                else
                {
                    std::swap(values[selectedCell], values[i]);
                    selectedCell = -1;
                }
            }
        }
    }

    if (Button(ButtonRect(0, 1), "Confirmar").IsClicked() || IsKeyPressed(KEY_ENTER))
    {
        ConfirmEditing();
    }
}

// Botones Anterior, Auto y Siguiente, y avance automático
void SmartView::UpdatePlayback()
{
    int last = static_cast<int>(steps.size()) - 1;

    if (Button(ButtonRect(0, 3), "Anterior").IsClicked() || IsKeyPressed(KEY_LEFT))
    {
        autoPlay = false;
        GoToStep(currentStep - 1);
    }
    if (Button(ButtonRect(2, 3), "Siguiente").IsClicked() || IsKeyPressed(KEY_RIGHT) ||
        IsKeyPressed(KEY_ENTER))
    {
        autoPlay = false;
        GoToStep(currentStep + 1);
    }
    if (Button(ButtonRect(1, 3), autoPlay ? "Pausa" : "Auto").IsClicked() ||
        IsKeyPressed(KEY_SPACE))
    {
        if (currentStep == last)
        {
            GoToStep(0);
        }
        autoPlay = !autoPlay;
        elapsedTime = 0.0f;
    }

    if (autoPlay)
    {
        elapsedTime += GetFrameTime();
        if (elapsedTime >= kSecondsPerStep)
        {
            elapsedTime = 0.0f;
            GoToStep(currentStep + 1);
            autoPlay = currentStep < last;
        }
    }
}

void SmartView::Draw() const
{
    ClearBackground(Palette::kLilac);
    DrawCenteredText("MODO INTELIGENTE", 30, 32, Palette::kDark);
    DrawGrid();

    if (phase == SmartPhase::Playing)
    {
        int last = static_cast<int>(steps.size()) - 1;
        DrawCenteredText("Paso " + std::to_string(currentStep) + " de " + std::to_string(last),
                         90, 22, Palette::kDark);
        if (currentStep == last)
        {
            DrawCenteredText("Meta alcanzada en " + std::to_string(last) + " movimientos",
                             435, 20, Palette::kSuccess);
        }
        Button(ButtonRect(0, 3), "Anterior").Draw();
        Button(ButtonRect(1, 3), autoPlay ? "Pausa" : "Auto").Draw();
        Button(ButtonRect(2, 3), "Siguiente").Draw();
        DrawCenteredText("Flechas: paso | ESPACIO: auto | ESC: menu", 520, 18, Palette::kMuted);
    }
    else
    {
        std::string titulo = "Decide la META a resolver";
        if (phase == SmartPhase::EditingStart)
        {
            titulo = "Decide el punto de INICIO";
        }
        DrawCenteredText(titulo, 80, 22, Palette::kDark);
        DrawCenteredText("Haz clic en dos casillas para intercambiarlas", 105, 18, Palette::kMuted);
        DrawCenteredText(message, 435, 18, Palette::kWarning);
        Button(ButtonRect(0, 1), "Confirmar").Draw();
        DrawCenteredText("ENTER: confirmar | ESC: menu", 520, 18, Palette::kMuted);
    }
}

// Dibuja las 9 casillas; la elegida va en amarillo suave y el vacío casi transparente
void SmartView::DrawGrid() const
{
    for (int i = 0; i < kTotalCells; i++)
    {
        Rectangle celda = CellRect(i);
        Rectangle interior = {celda.x + 3, celda.y + 3, celda.width - 6, celda.height - 6};

        Color fondo = Palette::kPeriwinkle;
        if (values[i] == Board::kEmpty)
        {
            fondo = Fade(Palette::kLavender, 0.4f);
        }
        if (i == selectedCell)
        {
            fondo = Palette::kSelected;
        }
        DrawRectangleRec(interior, fondo);
        DrawRectangleLinesEx(interior, 2, Palette::kDark);

        if (values[i] != Board::kEmpty)
        {
            std::string numero = std::to_string(values[i]);
            int x = static_cast<int>(celda.x) + (kCellSize - MeasureText(numero.c_str(), 48)) / 2;
            int y = static_cast<int>(celda.y) + (kCellSize - 48) / 2;
            DrawText(numero.c_str(), x, y, 48, Palette::kDark);
        }
    }
}

// Área de una casilla (índice de 0 a 8)
Rectangle SmartView::CellRect(int index)
{
    float tamano = kCellSize;
    float x = (GetScreenWidth() - Board::kCols * tamano) / 2 +
              (index % Board::kCols) * tamano;
    float y = kBoardY + (index / Board::kCols) * tamano;
    return {x, y, tamano, tamano};
}

// Área de un botón de la fila inferior, centrada según cuántos hay
Rectangle SmartView::ButtonRect(int position, int totalButtons)
{
    const float ancho = 150, alto = 45, separacion = 20;
    float anchoTotal = totalButtons * ancho + (totalButtons - 1) * separacion;
    float x = (GetScreenWidth() - anchoTotal) / 2 + position * (ancho + separacion);
    return {x, static_cast<float>(kButtonsY), ancho, alto};
}

void SmartView::DrawCenteredText(const std::string &texto, int y, int fontSize, Color color)
{
    int ancho = MeasureText(texto.c_str(), fontSize);
    DrawText(texto.c_str(), (GetScreenWidth() - ancho) / 2, y, fontSize, color);
}