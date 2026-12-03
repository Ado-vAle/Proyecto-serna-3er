#pragma once 
#include <functional> 
#include <string>
#include <vector>
#include <utility>
#include "Button.h"  

// Identifica en qué pantalla del flujo de menús se encuentra el usuario
enum class Screen
{
    Main,          
    Manual,          
    IntelligentStart,
    IntelligentGoal, 
    Summary         
};

enum class GameMode
{
    None,      
    Manual,      
    Intelligent  
};


enum class ManualOption
{
    None,          
    NewRandom,    
};


enum class StartOption
{
    None,        
    UserChoice,  
    Random       
};


enum class GoalOption
{
    None,       
    UserChoice, 
    Standard     
};


enum class Action
{
    None,        
    NewGame,     
    ViewScores,  
    StartSmart  
};

/**
- Controlador de navegación y estado de los menús del juego.
- Mantiene las elecciones del usuario a través de las pantallas, construye
- dinámicamente los botones de cada vista y expone acciones hacia main.
 */
class MenuManager
{
public:
   
    static constexpr int kScreenWidth = 800;

    
    MenuManager();

  
    void Update();

    
    void Draw() const;

   
    bool IsExitRequested() const;

   
    void BackToMain();


    Action GetAction();

   
    bool StartIsRandom() const;

    
    bool GoalIsStandard() const;

  
    bool ChallengeLevel() const;

private:
   
    struct MenuItem
    {
        Button button;
        std::function<void()> onClick;
    };

    
    void GoTo(Screen next);

   
    void BuildButtons();

   
    void AddButton(const std::string &label, std::function<void()> onClick);

  
    std::vector<std::string> SummaryLines() const;

    
    void DrawTitle() const;

    
    static void DrawCenteredText(const std::string &text, int y, int fontSize, Color color);

    Screen currentScreen;       
    GameMode mode;               
    ManualOption manualOption;   
    StartOption startOption;    
    GoalOption goalOption;     
    bool challengeLevel;         
    bool exitRequested;         
    Action pendingAction;       
    std::vector<MenuItem> items; 
};