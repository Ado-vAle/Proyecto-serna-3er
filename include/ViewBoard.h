#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <string>
#include "Board.h"  // Provee el estado del tablero y las operaciones válidas de movimiento
#include "Button.h" // Botón "Sugerir" que pide una jugada al algoritmo A*

/**
- Controlador de vista e interacción para el modo de juego manual del 8-puzzle.
- Dibuja el tablero, traduce los clics del jugador en movimientos legales, lleva el
- conteo de movimientos y tiempo (nivel 2), muestra sugerencias de A* y calcula la puntuación final.
 */
class BoardView
{
public:
    
    // Máximo de movimientos permitidos en el nivel 2 
    static constexpr int kChallengeMaxMoves = 36;
    // Segundos disponibles en el nivel 2 
    static constexpr float kChallengeSeconds = 90.0f;

    // Enlaza la vista al Tablero de la partida mediante referencia para que los
    // movimientos se reflejen directamente sobre el estado compartido.
    // explicit evita conversiones implícitas accidentales desde un Tablero.
    explicit BoardView(Board &gameBoard);

    // Prepara una nueva partida: mezcla el tablero con la profundidad del nivel,
    // reinicia movimientos y tiempo. `challengeMode` true activa el nivel 2.
    void StartGame(bool challengeMode);

    // Procesa la entrada del frame actual: sugerencia, clics, tiempo restante,
    // ESC para volver al menú y ENTER para confirmar la victoria.
    void Update();

    // Renderiza el tablero, el estado de la partida y los controles.
    // Es const porque dibujar no altera el estado de la vista.
    void Draw() const;

    // Devuelve true si el usuario presionó ESC para abandonar la partida y volver al menú
    bool IsReturnToMenuRequested() const;

    // Devuelve true únicamente cuando el tablero ya está resuelto y el jugador
    // presionó ENTER para confirmar el cierre y pasar al registro/resumen.
    bool IsFinishConfirmed() const;

    // Calcula y devuelve los puntos ganados según los movimientos acumulados
    int GetPointsEarned() const;

    // Regla estática de puntuación: base de 1000 puntos, resta 10 por movimiento
    // y aplica un piso mínimo de 100 puntos.
    static int CalculatePoints(int moves);

private:
    // Traduce el clic del mouse a (fila, columna); si el movimiento es válido, lo aplica
    // y verifica si el nivel 2 ya se quedó sin movimientos.
    void ProcessClick();

    // Pide a A* el siguiente paso hacia la meta estándar y marca la ficha que debe moverse.
    void RequestSuggestion();

    // Quita la marca naranja y el mensaje de sugerencia.
    void ClearSuggestion();

    // Dibuja una celda individual del tablero, resaltando las fichas que se pueden mover.
    void DrawCell(int row, int col) const;

    Board &board;         // Referencia al tablero activo de la partida (propiedad externa)
    int moves;            // Movimientos válidos realizados en la partida actual
    bool challenge;       // true si la partida es nivel 2 (reto)
    bool lost;            // true cuando se acabaron los movimientos o el tiempo en nivel 2
    float timeLeft;       // Segundos restantes en nivel 2
    bool returnToMenu;    // Bandera activada al solicitar retorno al menú con ESC
    bool finishConfirmed; // Bandera activada al confirmar con ENTER una vez resuelto el tablero
    Button suggestButton; // Botón "Sugerir" que solicita una jugada a A*
    int suggestedRow;     // Fila de la ficha sugerida (-1 si no hay sugerencia activa)
    int suggestedCol;     // Columna de la ficha sugerida (-1 si no hay sugerencia activa)
    std::string hint;     // Mensaje que explica la sugerencia o su ausencia
};