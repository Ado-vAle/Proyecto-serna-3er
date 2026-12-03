//Alexa Dileny González Nieto 22/11/1016 - 29/11/2026
//es la clase que gestiona la vista del modo inteligente, donde el usuario puede editar el tablero inicial y final, y luego ver la solución paso a paso.
#pragma once 
#include <string>
#include <vector>
#include "raylib.h"  
#include "Board.h" 


enum class SmartPhase
{
    EditingStart, 
    EditingGoal,  
    Playing       
};


class SmartView
{
public:
    static constexpr int kTotalCells = Board::kRows * Board::kCols; 
    static constexpr int kCellSize = 100;       
    static constexpr int kBoardY = 130;          
    static constexpr int kButtonsY = 460;      
    static constexpr int kShuffleMoves = 50;     
    static constexpr float kSecondsPerStep = 0.6f;

 
    void Start(bool random, bool standard);

    
    void Update();

   
    void Draw() const;

    
    bool IsReturnToMenuRequested() const;

private:
    
    void UpdateEditing();

   
    void UpdatePlayback();


    void ConfirmEditing();

    void StartSolving();

    void LoadValues(const Board &board);

    void GoToStep(int step);

   
    void DrawGrid() const;

    static Rectangle CellRect(int index);

  
    static Rectangle ButtonRect(int position, int totalButtons);

    // Dibuja `texto` centrado horizontalmente en pantalla a la altura `y`
    static void DrawCenteredText(const std::string &text, int y, int fontSize, Color color);

    SmartPhase phase = SmartPhase::EditingStart; 
    Board start;                                 
    Board goal;                                  
    int values[kTotalCells] = {1, 2, 3, 4, 5, 6, 7, 8, 0}; 
    int selectedCell = -1;       
    bool standardGoal = true;    
    std::vector<Board> steps;   
    int currentStep = 0;         
    bool autoPlay = false;      
    float elapsedTime = 0.0f;    
    bool returnToMenu = false;   
    std::string message = "";   
};