#include "raylib.h"
#include "MenuManager.h"
#include "Board.h"
#include "ViewBoard.h"
#include "ViewSmart.h"
#include "CaptureName.h"
#include "Scores.h"
#include "ViewScores.h"

namespace
{
    // Archivo de puntuaciones; se crea en la carpeta desde donde se ejecuta el programa
    const char *const kScoresFile = "puntuaciones.txt";

    // Pantalla que se está mostrando
    enum class State
    {
        Menu,
        AskAlias,
        Game,
        Smart,
        Scores
    };
}

int main()
{
    const int windowHeight = 600;
    InitWindow(MenuManager::kScreenWidth, windowHeight, "Puzzle 8-Piezas");

    // ESC regresa al menú en lugar de cerrar la ventana
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    MenuManager menu;
    Board board;
    BoardView manualView(board);
    SmartView smartView;
    AliasInput aliasInput;
    ScoreRegistry registry;
    ScoresView scoresView;
    State state = State::Menu;

    registry.Load(kScoresFile);

    while (!WindowShouldClose() && !menu.IsExitRequested())
    {
        if (state == State::Menu)
        {
            menu.Update();
            Action action = menu.GetAction();

            if (action == Action::NewGame)
            {
                aliasInput.Reset();
                state = State::AskAlias;
            }
            else if (action == Action::ViewScores)
            {
                registry.Sort(); // Ordena de mayor a menor para que el Top 10 sea correcto
                state = State::Scores;
            }
            else if (action == Action::StartSmart)
            {
                smartView.Start(menu.StartIsRandom(), menu.GoalIsStandard());
                state = State::Smart;
            }
        }
        else if (state == State::AskAlias)
        {
            aliasInput.Update();
            if (IsKeyPressed(KEY_ESCAPE))
            {
                menu.BackToMain();
                state = State::Menu;
            }
            else if (aliasInput.IsConfirmed())
            {
                // Nivel 1 o 2 según lo que eligió el jugador en el menú
                manualView.StartGame(menu.ChallengeLevel());
                state = State::Game;
            }
        }
        else if (state == State::Game)
        {
            manualView.Update();
            if (manualView.IsFinishConfirmed())
            {
                // Guarda el puntaje del alias y regresa al menú
                registry.Register(aliasInput.GetAlias(), manualView.GetPointsEarned(),
                                  ScoreRegistry::CurrentDate());
                registry.Save(kScoresFile);
                menu.BackToMain();
                state = State::Menu;
            }
            else if (manualView.IsReturnToMenuRequested())
            {
                menu.BackToMain();
                state = State::Menu;
            }
        }
        else if (state == State::Smart)
        {
            smartView.Update();
            if (smartView.IsReturnToMenuRequested())
            {
                menu.BackToMain();
                state = State::Menu;
            }
        }
        else // State::Scores
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                menu.BackToMain();
                state = State::Menu;
            }
        }

        BeginDrawing();
        if (state == State::Menu)
        {
            menu.Draw();
        }
        else if (state == State::AskAlias)
        {
            aliasInput.Draw();
        }
        else if (state == State::Game)
        {
            manualView.Draw();
        }
        else if (state == State::Smart)
        {
            smartView.Draw();
        }
        else
        {
            scoresView.Draw(registry);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}