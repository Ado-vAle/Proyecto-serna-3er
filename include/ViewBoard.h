#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <string>
#include "Board.h"  // Provee el estado del tablero y las operaciones válidas de movimiento
#include "Button.h" // Botón "Sugerir" que pide una jugada al algoritmo A*

/**
- Controlador de vista e interacción para el modo de juego manual del 8-puzzle.
- Dibuja el tablero, traduce los clics del jugador en movimientos legales, lleva el
- conteo de pasos, muestra sugerencias de A* y calcula la puntuación final.
 */
class BoardView
{
public:
    // Enlaza la vista al Tablero de la partida mediante referencia
    // para que los movimientos se reflejen directamente sobre el estado compartido.
    // explicit evita conversiones implícitas accidentales desde un Tablero.
    explicit BoardView(Board &gameBoard);

    // Prepara una nueva partida: mezcla el tablero, reinicia movimientos a 0
    // y limpia las banderas de salida/confirmación y la sugerencia activa.
    void StartGame();

    // Procesa la entrada del frame actual: clic en el botón Sugerir (o tecla H),
    // clic izquierdo sobre el tablero, ESC para volver al menú y ENTER para confirmar
    // la victoria cuando esté resuelto.
    void Update();

    // Renderiza el tablero completo, la sugerencia, el contador de movimientos, el mensaje
    // de victoria y las instrucciones. Es const porque dibujar no altera el estado de la vista.
    void Draw() const;

    // Devuelve true si el usuario presionó ESC para abandonar la partida y volver al menú
    bool IsReturnToMenuRequested() const;

    // Devuelve true únicamente cuando el tablero ya está resuelto y el jugador
    // presionó ENTER para confirmar el cierre y pasar al registro/resumen.
    bool IsFinishConfirmed() const;

    // Calcula y devuelve los puntos ganados según los `movimientos` acumulados en la partida
    int GetPointsEarned() const;

    // Regla estática de puntuación: base de 1000 puntos, resta 10 puntos por cada movimiento
    // realizado y aplica un piso mínimo de 100 puntos (evita puntuaciones negativas o nulas).
    static int CalculatePoints(int moves);

private:
    // Traduce las coordenadas del clic del mouse a índices (fila, columna) de la cuadrícula;
    // si el movimiento es válido, actualiza tablero e incrementa movimientos.
    void ProcessClick();

    // Pide a A* la siguiente jugada hacia la meta estándar y resalta la ficha que debe moverse.
    void RequestSuggestion();

    // Quita el resaltado de la sugerencia y el mensaje asociado.
    void ClearSuggestion();

    // Dibuja una celda individual (fila, columna), mostrando su valor y destacando visualmente
    // las fichas adyacentes al espacio vacío que pueden moverse en el turno actual.
    void DrawCell(int row, int col) const;

    Board &board;             // Referencia al tablero activo de la partida (propiedad externa)
    int moves;                // Contador de movimientos válidos ejecutados desde StartGame()
    bool returnToMenu;        // Bandera activada al solicitar retorno al menú con ESC
    bool finishConfirmed;     // Bandera activada al confirmar con ENTER una vez resuelto el tablero
    Button suggestButton;     // Botón "Sugerir" que solicita una jugada a A*
    int suggestedRow;         // Fila de la ficha sugerida (-1 si no hay sugerencia activa)
    int suggestedCol;         // Columna de la ficha sugerida (-1 si no hay sugerencia activa)
    std::string hint;         // Mensaje que explica la sugerencia o su ausencia
};