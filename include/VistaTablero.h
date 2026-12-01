#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include "Tablero.h" // Provee el estado del tablero y las operaciones válidas de movimiento

/**
 * Controlador de vista e interacción para el modo de juego manual del 8-puzzle.
 * Dibuja el tablero, traduce los clics del jugador en movimientos legales, lleva el
 * conteo de pasos y calcula la puntuación final al resolver el puzzle.
 */
class VistaTablero
{
public:
    // Enlaza la vista al Tablero de la partida mediante referencia
    // para que los movimientos se reflejen directamente sobre el estado compartido.
    // explicit evita conversiones implícitas accidentales desde un Tablero.
    explicit VistaTablero(Tablero &tableroJuego);

    // Prepara una nueva partida: mezcla el tablero, reinicia movimientos a 0
    // y limpia las banderas de salida/confirmación .
    void IniciarPartida();

    // Procesa la entrada del frame actual: clic izquierdo sobre el tablero,
    // tecla ESC para volver al menú y ENTER para confirmar la victoria cuando esté resuelto.
    void Update();

    // Renderiza el tablero completo, el contador de movimientos, el mensaje de victoria
    // y las instrucciones de control. Es const porque dibujar no altera el estado de la vista.
    void Draw() const;

    // Devuelve true si el usuario presionó ESC para abandonar la partida y volver al menú
    bool VolverAlMenuSolicitado() const;

    // Devuelve true únicamente cuando el tablero ya está resuelto y el jugador
    // presionó ENTER para confirmar el cierre y pasar al registro/resumen.
    bool FinConfirmado() const;

    // Calcula y devuelve los puntos ganados según los `movimientos` acumulados en la partida
    int PuntosObtenidos() const;

    // Regla estática de puntuación: base de 1000 puntos, resta 10 puntos por cada movimiento
    // realizado y aplica un piso mínimo de 100 puntos (evita puntuaciones negativas o nulas).
    static int CalcularPuntos(int movimientos);

private:
    // Traduce las coordenadas del clic del mouse a índices (fila, columna) de la cuadrícula;
    // si el movimiento es válido, actualiza tablero e incrementa movimientos.
    void ProcesarClic();

    // Dibuja una celda individual (fila, columna), mostrando su valor y destacando visualmente
    // las fichas adyacentes al espacio vacío que pueden moverse en el turno actual.
    void DibujarCelda(int fila, int columna) const;

    Tablero &tablero;   // Referencia al tablero activo de la partida (propiedad externa)
    int movimientos;    // Contador de movimientos válidos ejecutados desde IniciarPartida()
    bool volverAlMenu;  // Bandera activada al solicitar retorno al menú con ESC
    bool finConfirmado; // Bandera activada al confirmar con ENTER una vez resuelto el tablero
};