#include "raylib.h"
#include "MenuManager.h"
<<<<<<< HEAD
#include "Tablero.h"
#include "VistaTablero.h"
#include "VistaInteligente.h"
#include "CapturaNom.h"
#include "Puntuaciones.h"
#include "VerPuntos.h"
=======
#include "Board.h"
#include "ViewBoard.h"
#include "CaptureName.h"
#include "Scores.h"
#include "ViewScores.h"
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a

namespace
{
    // Archivo de puntuaciones; se crea en la carpeta desde donde se ejecuta el programa
    const char *const kScoresFile = "puntuaciones.txt";

    // Pantalla que se está mostrando
    enum class State
    {
        Menu,
<<<<<<< HEAD
        PedirAlias,
        Juego,
        Inteligente,
        Puntuaciones
=======
        AskAlias,
        Game,
        Scores
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a
    };
}

int main()
{
    const int alturaVentana = 600;
    InitWindow(MenuManager::kScreenWidth, alturaVentana, "Puzzle 8-Piezas");

    // ESC regresa al menú en lugar de cerrar la ventana
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    MenuManager menu;
<<<<<<< HEAD
    Tablero tablero;
    VistaTablero vistaManual(tablero);
    VistaInteligente vistaInteligente;
    CapturaAlias capturaAlias;
    RegistroPuntuaciones registro;
    VistaPuntuaciones vistaPuntuaciones;
    Estado estado = Estado::Menu;
=======
    Board board;
    BoardView manualView(board);
    AliasInput aliasInput;
    ScoreRegistry registry;
    ScoresView scoresView;
    State state = State::Menu;
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a

    registry.Load(kScoresFile);

    while (!WindowShouldClose() && !menu.IsExitRequested())
    {
        if (state == State::Menu)
        {
            menu.Update();
            Action action = menu.GetAction();
            if (action == Action::NewGame)
            {
<<<<<<< HEAD
                capturaAlias.Reiniciar();
                estado = Estado::PedirAlias;
=======
                aliasInput.Reset();
                state = State::AskAlias;
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a
            }
            else if (action == Action::ViewScores)
            {
                registry.Sort();
                state = State::Scores;
            }
            else if (accion == Accion::IniciarInteligente)
            {
                vistaInteligente.Iniciar(menu.InicioAleatorio(), menu.MetaEstandar());
                estado = Estado::Inteligente;
            }
        }
        else if (state == State::AskAlias)
        {
<<<<<<< HEAD
            capturaAlias.Update();
=======
            aliasInput.Update();
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a
            if (IsKeyPressed(KEY_ESCAPE))
            {
                menu.BackToMain();
                state = State::Menu;
            }
<<<<<<< HEAD
            else if (capturaAlias.Confirmado())
            {
                vistaManual.IniciarPartida();
                estado = Estado::Juego;
            }
        }
        else if (estado == Estado::Juego)
=======
            else if (aliasInput.IsConfirmed())
            {
                manualView.StartGame();
                state = State::Game;
            }
        }
        else if (state == State::Game)
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a
        {
            manualView.Update();
            if (manualView.IsFinishConfirmed())
            {
                // Guarda el puntaje del alias y regresa al menú
<<<<<<< HEAD
                registro.Registrar(capturaAlias.Alias(), vistaManual.PuntosObtenidos(),
                                   RegistroPuntuaciones::FechaActual());
                registro.Guardar(kArchivoPuntuaciones);
=======
                registry.Register(aliasInput.GetAlias(), manualView.GetPointsEarned(),
                                  ScoreRegistry::CurrentDate());
                registry.Save(kScoresFile);
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a
                menu.BackToMain();
                state = State::Menu;
            }
            else if (manualView.IsReturnToMenuRequested())
            {
                menu.BackToMain();
                state = State::Menu;
            }
        }
        else if (estado == Estado::Inteligente)
        {
            vistaInteligente.Update();
            if (vistaInteligente.VolverAlMenuSolicitado())
            {
                menu.BackToMain();
                estado = Estado::Menu;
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
<<<<<<< HEAD
            capturaAlias.Draw();
        }
        else if (estado == Estado::Juego)
=======
            aliasInput.Draw();
        }
        else if (state == State::Game)
>>>>>>> c4c440d0989e992686f30e38d439e7a5df07177a
        {
            manualView.Draw();
        }
        else if (estado == Estado::Inteligente)
        {
            vistaInteligente.Draw();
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