//Alexa Dileny González Nieto 25/11/2026 - 29/11/2026
#include "VistaInteligente.h"
#include "BuscadorAStar.h"
#include "Button.h"
#include <utility>

// Prepara la sesión; si el inicio es aleatorio se confirma de una vez
void VistaInteligente::Iniciar(bool aleatorio, bool estandar)
{
    metaEstandar = estandar;
    fase = FaseInteligente::EditandoInicio;
    pasos.clear();
    pasoActual = 0;
    autoReproduccion = false;
    mensaje = "";
    volverAlMenu = false;

    Tablero tableroInicial;
    if (aleatorio)
    {
        tableroInicial.MezclarAleatorio(kMovimientosMezcla);
    }
    CargarValores(tableroInicial);
    if (aleatorio)
    {
        ConfirmarEdicion();
    }
}

bool VistaInteligente::VolverAlMenuSolicitado() const
{
    return volverAlMenu;
}

// Copia un tablero al arreglo que se muestra en pantalla
void VistaInteligente::CargarValores(const Tablero &tablero)
{
    for (int i = 0; i < kTotalCasillas; i++)
    {
        valores[i] = tablero.ObtenerPieza(i / Tablero::kColumnas, i % Tablero::kColumnas);
    }
    casillaSeleccionada = -1;
}

// Valida el tablero armado y pasa a la siguiente fase
void VistaInteligente::ConfirmarEdicion()
{
    Tablero elegido;
    if (!elegido.EstablecerPiezas(valores))
    {
        mensaje = "El tablero no es valido.";
        return;
    }
    mensaje = "";

    if (fase == FaseInteligente::EditandoInicio)
    {
        inicio = elegido;
        if (!metaEstandar)
        {
            fase = FaseInteligente::EditandoMeta;
            CargarValores(Tablero());
            return;
        }
        meta = Tablero();
    }
    else
    {
        meta = elegido;
    }

    // Si la paridad es distinta, no se puede llegar de un tablero al otro
    if (inicio.EsResoluble() != meta.EsResoluble())
    {
        mensaje = "No se puede llegar de ese inicio a esa meta. Intercambia dos fichas.";
        return;
    }
    IniciarSolucion();
}

// Calcula la solución con A* y muestra el primer paso
void VistaInteligente::IniciarSolucion()
{
    pasos = BuscadorAStar::Resolver(inicio, meta);
    if (pasos.empty())
    {
        mensaje = "No se encontro solucion.";
        return;
    }
    fase = FaseInteligente::Reproduciendo;
    autoReproduccion = false;
    IrAPaso(0);
}

// Muestra el paso indicado sin salirse del rango de la solución
void VistaInteligente::IrAPaso(int paso)
{
    int ultimo = static_cast<int>(pasos.size()) - 1;
    if (paso < 0)
    {
        paso = 0;
    }
    if (paso > ultimo)
    {
        paso = ultimo;
    }
    pasoActual = paso;
    CargarValores(pasos[pasoActual]);
}

void VistaInteligente::Update()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        volverAlMenu = true;
        return;
    }
    if (fase == FaseInteligente::Reproduciendo)
    {
        ActualizarReproduccion();
    }
    else
    {
        ActualizarEdicion();
    }
}

// Clic en una casilla la elige; clic en otra las intercambia
void VistaInteligente::ActualizarEdicion()
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < kTotalCasillas; i++)
        {
            if (CheckCollisionPointRec(GetMousePosition(), RectanguloCelda(i)))
            {
                mensaje = "";
                if (casillaSeleccionada == -1)
                {
                    casillaSeleccionada = i;
                }
                else
                {
                    std::swap(valores[casillaSeleccionada], valores[i]);
                    casillaSeleccionada = -1;
                }
            }
        }
    }

    if (Button(RectanguloBoton(0, 1), "Confirmar").IsClicked() || IsKeyPressed(KEY_ENTER))
    {
        ConfirmarEdicion();
    }
}

// Botones Anterior, Auto y Siguiente, y avance automático
void VistaInteligente::ActualizarReproduccion()
{
    int ultimo = static_cast<int>(pasos.size()) - 1;

    if (Button(RectanguloBoton(0, 3), "Anterior").IsClicked() || IsKeyPressed(KEY_LEFT))
    {
        autoReproduccion = false;
        IrAPaso(pasoActual - 1);
    }
    if (Button(RectanguloBoton(2, 3), "Siguiente").IsClicked() || IsKeyPressed(KEY_RIGHT) ||
        IsKeyPressed(KEY_ENTER))
    {
        autoReproduccion = false;
        IrAPaso(pasoActual + 1);
    }
    if (Button(RectanguloBoton(1, 3), autoReproduccion ? "Pausa" : "Auto").IsClicked() ||
        IsKeyPressed(KEY_SPACE))
    {
        if (pasoActual == ultimo)
        {
            IrAPaso(0);
        }
        autoReproduccion = !autoReproduccion;
        tiempoAcumulado = 0.0f;
    }

    if (autoReproduccion)
    {
        tiempoAcumulado += GetFrameTime();
        if (tiempoAcumulado >= kSegundosPorPaso)
        {
            tiempoAcumulado = 0.0f;
            IrAPaso(pasoActual + 1);
            autoReproduccion = pasoActual < ultimo;
        }
    }
}

void VistaInteligente::Draw() const
{
    DibujarTextoCentrado("MODO INTELIGENTE", 30, 32, DARKBLUE);
    DibujarCuadricula();

    if (fase == FaseInteligente::Reproduciendo)
    {
        int ultimo = static_cast<int>(pasos.size()) - 1;
        DibujarTextoCentrado("Paso " + std::to_string(pasoActual) + " de " + std::to_string(ultimo),
                             90, 22, DARKGRAY);
        if (pasoActual == ultimo)
        {
            DibujarTextoCentrado("Meta alcanzada en " + std::to_string(ultimo) + " movimientos",
                                 435, 20, DARKGREEN);
        }
        Button(RectanguloBoton(0, 3), "Anterior").Draw();
        Button(RectanguloBoton(1, 3), autoReproduccion ? "Pausa" : "Auto").Draw();
        Button(RectanguloBoton(2, 3), "Siguiente").Draw();
        DibujarTextoCentrado("Flechas: paso | ESPACIO: auto | ESC: menu", 520, 18, GRAY);
    }
    else
    {
        std::string titulo = "Arma la META a resolver";
        if (fase == FaseInteligente::EditandoInicio)
        {
            titulo = "Arma el punto de INICIO";
        }
        DibujarTextoCentrado(titulo, 80, 22, DARKGRAY);
        DibujarTextoCentrado("Haz clic en dos casillas para intercambiarlas", 105, 18, GRAY);
        DibujarTextoCentrado(mensaje, 435, 18, RED);
        Button(RectanguloBoton(0, 1), "Confirmar").Draw();
        DibujarTextoCentrado("ENTER: confirmar | ESC: menu", 520, 18, GRAY);
    }
}

// Dibuja las 9 casillas; la elegida va en amarillo y el vacío sin número
void VistaInteligente::DibujarCuadricula() const
{
    for (int i = 0; i < kTotalCasillas; i++)
    {
        Rectangle celda = RectanguloCelda(i);
        Rectangle interior = {celda.x + 3, celda.y + 3, celda.width - 6, celda.height - 6};

        Color fondo = SKYBLUE;
        if (valores[i] == Tablero::kVacio)
        {
            fondo = Fade(LIGHTGRAY, 0.4f);
        }
        if (i == casillaSeleccionada)
        {
            fondo = YELLOW;
        }
        DrawRectangleRec(interior, fondo);
        DrawRectangleLinesEx(interior, 2, DARKGRAY);

        if (valores[i] != Tablero::kVacio)
        {
            std::string numero = std::to_string(valores[i]);
            int x = static_cast<int>(celda.x) + (kTamanoCelda - MeasureText(numero.c_str(), 48)) / 2;
            int y = static_cast<int>(celda.y) + (kTamanoCelda - 48) / 2;
            DrawText(numero.c_str(), x, y, 48, DARKBLUE);
        }
    }
}

// Área de una casilla (índice de 0 a 8)
Rectangle VistaInteligente::RectanguloCelda(int indice)
{
    float tamano = kTamanoCelda;
    float x = (GetScreenWidth() - Tablero::kColumnas * tamano) / 2 +
              (indice % Tablero::kColumnas) * tamano;
    float y = kYTablero + (indice / Tablero::kColumnas) * tamano;
    return {x, y, tamano, tamano};
}

// Área de un botón de la fila inferior, centrada según cuántos hay
Rectangle VistaInteligente::RectanguloBoton(int posicion, int totalBotones)
{
    const float ancho = 150, alto = 45, separacion = 20;
    float anchoTotal = totalBotones * ancho + (totalBotones - 1) * separacion;
    float x = (GetScreenWidth() - anchoTotal) / 2 + posicion * (ancho + separacion);
    return {x, static_cast<float>(kYBotones), ancho, alto};
}

void VistaInteligente::DibujarTextoCentrado(const std::string &texto, int y, int tamano, Color color)
{
    int ancho = MeasureText(texto.c_str(), tamano);
    DrawText(texto.c_str(), (GetScreenWidth() - ancho) / 2, y, tamano, color);
}