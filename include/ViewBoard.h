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
    
    
    static constexpr int kChallengeMaxMoves = 30;
    
    static constexpr float kChallengeSeconds = 60.0f;

    
    explicit BoardView(Board &gameBoard);

   
    void StartGame(bool challengeMode);


    void Update();

    void Draw() const;

    
    bool IsReturnToMenuRequested() const;

  
    bool IsFinishConfirmed() const;

    
    int GetPointsEarned() const;

    
    static int CalculatePoints(int moves);

private:
 
    void ProcessClick();

    
    void RequestSuggestion();

   
    void ClearSuggestion();

  
    void DrawCell(int row, int col) const;

    Board &board;       
    int moves;           
    bool challenge;      
    bool lost;           
    float timeLeft;      
    bool returnToMenu;    
    bool finishConfirmed; 
    Button suggestButton; 
    int suggestedRow;     
    int suggestedCol;     
    std::string hint;     
};