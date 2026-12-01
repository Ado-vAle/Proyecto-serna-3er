#include "raylib.h"
#include "MenuManager.h"
#include "Board.h"
#include "ViewBoard.h"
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
        Scores
    };
}

int main()
{
    const int screenHeight = 600;
    InitWindow(MenuManager::kScreenWidth, screenHeight, "Puzzle 8-Piezas");

    // ESC regresa al menú en lugar de cerrar la ventana
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    MenuManager menu;
    Board board;
    BoardView manualView(board);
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
                registry.Sort();
                state = State::Scores;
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
                manualView.StartGame();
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
        else
        {
            // Pantalla de puntuaciones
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
        else
        {
            scoresView.Draw(registry);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}