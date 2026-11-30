//Alexa Dileny González Nieto 22/11/1016 - 29/11/2026
#pragma once
#include <string>
#include <vector>
#include "raylib.h"
#include "Tablero.h"

// Etapas del modo inteligente
enum class FaseInteligente
{
    EditandoInicio,
    EditandoMeta,
    Reproduciendo
};

// Modo inteligente: el usuario define inicio y meta y se muestra la soluciÃ³n de A* paso a paso
class VistaInteligente
{
public:
    static constexpr int kTotalCasillas = Tablero::kFilas * Tablero::kColumnas;
    static constexpr int kTamanoCelda = 100;
    static constexpr int kYTablero = 130;
    static constexpr int kYBotones = 460;
    static constexpr int kMovimientosMezcla = 50;
    static constexpr float kSegundosPorPaso = 0.6f;

    // Prepara una sesiÃ³n nueva (inicio aleatorio o manual, meta estÃ¡ndar o manual)
    void Iniciar(bool aleatorio, bool estandar);

    // Procesa clics y teclas del frame
    void Update();

    // Dibuja la pantalla de la fase actual
    void Draw() const;

    // true cuando el usuario presionÃ³ ESC
    bool VolverAlMenuSolicitado() const;

private:
    void ActualizarEdicion();
    void ActualizarReproduccion();
    void ConfirmarEdicion();
    void IniciarSolucion();
    void CargarValores(const Tablero &tablero);
    void IrAPaso(int paso);
    void DibujarCuadricula() const;
    static Rectangle RectanguloCelda(int indice);
    static Rectangle RectanguloBoton(int posicion, int totalBotones);
    static void DibujarTextoCentrado(const std::string &texto, int y, int tamano, Color color);

    FaseInteligente fase = FaseInteligente::EditandoInicio;
    Tablero inicio;
    Tablero meta;
    int valores[kTotalCasillas] = {1, 2, 3, 4, 5, 6, 7, 8, 0}; // Tablero que se ve en pantalla
    int casillaSeleccionada = -1;  // -1 = ninguna
    bool metaEstandar = true;
    std::vector<Tablero> pasos;    // SoluciÃ³n calculada por A*
    int pasoActual = 0;
    bool autoReproduccion = false;
    float tiempoAcumulado = 0.0f;
    bool volverAlMenu = false;
    std::string mensaje = "";      // Aviso de error
};