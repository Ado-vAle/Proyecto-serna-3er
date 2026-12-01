#include "raylib.h"
#include "MenuManager.h"
#include "Tablero.h"
#include "VistaTablero.h"
#include "VistaInteligente.h"
#include "CapturaNom.h"
#include "Puntuaciones.h"
#include "VerPuntos.h"

namespace
{
    // Archivo de puntuaciones; se crea en la carpeta desde donde se ejecuta el programa
    const char *const kArchivoPuntuaciones = "puntuaciones.txt";

    // Pantalla que se está mostrando
    enum class Estado
    {
        Menu,
        PedirAlias,
        Juego,
        Inteligente,
        Puntuaciones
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
    Tablero tablero;
    VistaTablero vistaManual(tablero);
    VistaInteligente vistaInteligente;
    CapturaAlias capturaAlias;
    RegistroPuntuaciones registro;
    VistaPuntuaciones vistaPuntuaciones;
    Estado estado = Estado::Menu;

    registro.Cargar(kArchivoPuntuaciones);

    while (!WindowShouldClose() && !menu.IsExitRequested())
    {
        if (estado == Estado::Menu)
        {
            menu.Update();
            Accion accion = menu.TomarAccion();
            if (accion == Accion::NuevaPartida)
            {
                capturaAlias.Reiniciar();
                estado = Estado::PedirAlias;
            }
            else if (accion == Accion::VerPuntuaciones)
            {
                registro.Ordenar();
                estado = Estado::Puntuaciones;
            }
            else if (accion == Accion::IniciarInteligente)
            {
                vistaInteligente.Iniciar(menu.InicioAleatorio(), menu.MetaEstandar());
                estado = Estado::Inteligente;
            }
        }
        else if (estado == Estado::PedirAlias)
        {
            capturaAlias.Update();
            if (IsKeyPressed(KEY_ESCAPE))
            {
                menu.BackToMain();
                estado = Estado::Menu;
            }
            else if (capturaAlias.Confirmado())
            {
                vistaManual.IniciarPartida();
                estado = Estado::Juego;
            }
        }
        else if (estado == Estado::Juego)
        {
            vistaManual.Update();
            if (vistaManual.FinConfirmado())
            {
                // Guarda el puntaje del alias y regresa al menú
                registro.Registrar(capturaAlias.Alias(), vistaManual.PuntosObtenidos(),
                                   RegistroPuntuaciones::FechaActual());
                registro.Guardar(kArchivoPuntuaciones);
                menu.BackToMain();
                estado = Estado::Menu;
            }
            else if (vistaManual.VolverAlMenuSolicitado())
            {
                menu.BackToMain();
                estado = Estado::Menu;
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
                estado = Estado::Menu;
            }
        }

        BeginDrawing();
        if (estado == Estado::Menu)
        {
            menu.Draw();
        }
        else if (estado == Estado::PedirAlias)
        {
            capturaAlias.Draw();
        }
        else if (estado == Estado::Juego)
        {
            vistaManual.Draw();
        }
        else if (estado == Estado::Inteligente)
        {
            vistaInteligente.Draw();
        }
        else
        {
            vistaPuntuaciones.Draw(registro);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}