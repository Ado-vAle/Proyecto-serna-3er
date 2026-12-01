//Alexa Dileny González Nieto 22/11/1016 - 29/11/2026
#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <string>
#include <vector>
#include "raylib.h"  // Tipos gráficos y funciones de entrada/dibujo (
#include "Board.h" // Estado del 8-puzzle y validación/resolución de configuraciones

// Define las etapas del flujo interactivo en el modo inteligente 
enum class SmartPhase
{
    EditingStart, // El usuario configura o ajusta el tablero inicial
    EditingGoal,  // El usuario configura o ajusta el tablero objetivo 
    Playing       // Se recorre y anima la secuencia de tableros hallada por A*
};

/**
- Controla y dibuja el modo inteligente del 8-puzzle.
- Permite preparar tableros de inicio y meta (aleatorios, estándar o editados a mano),
- ejecutar la búsqueda A* y reproducir la solución paso a paso o en reproducción automática.
 */
class SmartView
{
public:
    static constexpr int kTotalCells = Board::kRows * Board::kCols; // Total de celdas del 3x3 (9)
    static constexpr int kCellSize = 100;       // Lado en píxeles de cada casilla dibujada
    static constexpr int kBoardY = 130;          // Coordenada Y superior donde inicia la cuadrícula
    static constexpr int kButtonsY = 460;        // Coordenada Y superior de la fila de botones de acción
    static constexpr int kShuffleMoves = 50;     // Cantidad de movimientos aleatorios al generar inicio
    static constexpr float kSecondsPerStep = 0.6f;// Intervalo de tiempo entre pasos en reproducción automática

    // Configura una nueva sesión: `aleatorio` decide si el inicio se mezcla automáticamente,
    // y `estandar` decide si se usa la meta clásica o se pasa por `EditandoMeta`
    void Start(bool random, bool standard);

    // Lee entrada del usuario (teclado, clics en celdas/botones) y avanza temporizadores del frame
    void Update();

    // Renderiza la fase activa (tablero editable o reproducción del camino) junto con controles y avisos
    // Es const porque dibujar no modifica el estado interno de VistaInteligente
    void Draw() const;

    // Devuelve true si el usuario solicitó regresar al menú (p. ej. presionando ESC)
    bool IsReturnToMenuRequested() const;

private:
    // Gestiona la selección de casillas, edición de valores y acciones en `EditandoInicio`/`EditandoMeta`
    void UpdateEditing();

    // Gestiona avances manuales (paso atrás/adelante), pausa/play y temporizador en Reproduciendo
    void UpdatePlayback();

    // Valida el arreglo valores actual, lo aplica a inicio o meta y avanza a la siguiente fase
    void ConfirmEditing();

    // Invoca el buscador A* entre inicio y meta, guarda la ruta en pasos y entra a Reproduciendo
    void StartSolving();

    // Copia las 9 piezas de un Tablero hacia el arreglo editable valores
    void LoadValues(const Board &board);

    // Posiciona el visor en el índice paso dentro de pasos 
    void GoToStep(int step);

    // Dibuja las 9 celdas del puzzle, su selección y los valores numéricos
    void DrawGrid() const;

    // Calcula el Rectangle en pantalla de la celda indice (0..8)
    static Rectangle CellRect(int index);

    // Calcula el `Rectangle` del botón en `posicion` dentro de una fila de totalBotones
    static Rectangle ButtonRect(int position, int totalButtons);

    // Dibuja `texto` centrado horizontalmente en pantalla a la altura `y`
    static void DrawCenteredText(const std::string &text, int y, int fontSize, Color color);

    SmartPhase phase = SmartPhase::EditingStart; // Etapa actual de la máquina de estados
    Board start;                                 // Estado inicial del puzzle
    Board goal;                                  // Estado objetivo del puzzle
    int values[kTotalCells] = {1, 2, 3, 4, 5, 6, 7, 8, 0}; // Búfer temporal editado en pantalla
    int selectedCell = -1;       // Índice de celda activa para editar (-1 si ninguna está seleccionada)
    bool standardGoal = true;    // Indica si se omite edición de meta usando la meta estándar
    std::vector<Board> steps;    // Secuencia de estados desde inicio hasta meta calculada por A*
    int currentStep = 0;         // Índice del paso actualmente visible en pasos
    bool autoPlay = false;       // true para avanzar automáticamente cada `kSegundosPorPaso`
    float elapsedTime = 0.0f;    // Acumulador de GetFrameTime() para temporizar el avance automático
    bool returnToMenu = false;   // Bandera activada al pulsar ESC para que el controlador regrese al menú
    std::string message = "";    // Mensaje de retroalimentación o error (p. ej. tablero inválido o sin solución)
};