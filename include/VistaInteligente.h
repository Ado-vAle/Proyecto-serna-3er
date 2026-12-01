//Alexa Dileny González Nieto 22/11/1016 - 29/11/2026
#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <string>
#include <vector>
#include "raylib.h"  // Tipos gráficos y funciones de entrada/dibujo (
#include "Tablero.h" // Estado del 8-puzzle y validación/resolución de configuraciones

// Define las etapas del flujo interactivo en el modo inteligente 
enum class FaseInteligente
{
    EditandoInicio, // El usuario configura o ajusta el tablero inicial
    EditandoMeta,   // El usuario configura o ajusta el tablero objetivo 
    Reproduciendo   // Se recorre y anima la secuencia de tableros hallada por A*
};

/**
 * Controla y dibuja el modo inteligente del 8-puzzle.
 * Permite preparar tableros de inicio y meta (aleatorios, estándar o editados a mano),
 * ejecutar la búsqueda A* y reproducir la solución paso a paso o en reproducción automática.
 */
class VistaInteligente
{
public:
    static constexpr int kTotalCasillas = Tablero::kFilas * Tablero::kColumnas; // Total de celdas del 3x3 (9)
    static constexpr int kTamanoCelda = 100;       // Lado en píxeles de cada casilla dibujada
    static constexpr int kYTablero = 130;          // Coordenada Y superior donde inicia la cuadrícula
    static constexpr int kYBotones = 460;          // Coordenada Y superior de la fila de botones de acción
    static constexpr int kMovimientosMezcla = 50;  // Cantidad de movimientos aleatorios al generar inicio
    static constexpr float kSegundosPorPaso = 0.6f;// Intervalo de tiempo entre pasos en reproducción automática

    // Configura una nueva sesión: `aleatorio` decide si el inicio se mezcla automáticamente,
    // y `estandar` decide si se usa la meta clásica o se pasa por `EditandoMeta`
    void Iniciar(bool aleatorio, bool estandar);

    // Lee entrada del usuario (teclado, clics en celdas/botones) y avanza temporizadores del frame
    void Update();

    // Renderiza la fase activa (tablero editable o reproducción del camino) junto con controles y avisos
    // Es const porque dibujar no modifica el estado interno de VistaInteligente
    void Draw() const;

    // Devuelve true si el usuario solicitó regresar al menú (p. ej. presionando ESC)
    bool VolverAlMenuSolicitado() const;

private:
    // Gestiona la selección de casillas, edición de valores y acciones en `EditandoInicio`/`EditandoMeta`
    void ActualizarEdicion();

    // Gestiona avances manuales (paso atrás/adelante), pausa/play y temporizador en Reproduciendo
    void ActualizarReproduccion();

    // Valida el arreglo valores actual, lo aplica a inicio o meta y avanza a la siguiente fase
    void ConfirmarEdicion();

    // Invoca el buscador A* entre inicio y meta, guarda la ruta en pasos y entra a Reproduciendo
    void IniciarSolucion();

    // Copia las 9 piezas de un Tablero hacia el arreglo editable valores
    void CargarValores(const Tablero &tablero);

    // Posiciona el visor en el índice paso dentro de pasos 
    void IrAPaso(int paso);

    // Dibuja las 9 celdas del puzzle, su selección y los valores numéricos
    void DibujarCuadricula() const;

    // Calcula el Rectangle en pantalla de la celda indice (0..8)
    static Rectangle RectanguloCelda(int indice);

    // Calcula el `Rectangle` del botón en `posicion` dentro de una fila de totalBotones
    static Rectangle RectanguloBoton(int posicion, int totalBotones);

    // Dibuja `texto` centrado horizontalmente en pantalla a la altura `y`
    static void DibujarTextoCentrado(const std::string &texto, int y, int tamano, Color color);

    FaseInteligente fase = FaseInteligente::EditandoInicio; // Etapa actual de la máquina de estados
    Tablero inicio;                                         // Estado inicial del puzzle
    Tablero meta;                                           // Estado objetivo del puzzle
    int valores[kTotalCasillas] = {1, 2, 3, 4, 5, 6, 7, 8, 0}; // Búfer temporal editado en pantalla
    int casillaSeleccionada = -1;  // Índice de celda activa para editar (-1 si ninguna está seleccionada)
    bool metaEstandar = true;      // Indica si se omite edición de meta usando la meta estándar
    std::vector<Tablero> pasos;    // Secuencia de estados desde inicio hasta meta calculada por A*
    int pasoActual = 0;            // Índice del paso actualmente visible en pasos
    bool autoReproduccion = false; // true para avanzar automáticamente cada `kSegundosPorPaso`
    float tiempoAcumulado = 0.0f;  // Acumulador de GetFrameTime() para temporizar el avance automático
    bool volverAlMenu = false;     // Bandera activada al pulsar ESC para que el controlador regrese al menú
    std::string mensaje = "";      // Mensaje de retroalimentación o error (p. ej. tablero inválido o sin solución)
};