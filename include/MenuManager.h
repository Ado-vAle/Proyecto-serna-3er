#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <functional> // Provee std::function para asociar callbacks a cada botón
#include <string>
#include <vector>
#include <utility>
#include "Button.h"   // Componente visual e interactivo de botón en raylib

// Identifica en qué pantalla del flujo de menús se encuentra el usuario
enum class Screen
{
    Main,            // Menú principal
    Manual,          // Submenú para configurar partida manual
    IntelligentStart,// Submenú para elegir cómo se define el estado inicial 
    IntelligentGoal, // Submenú para elegir cómo se define el estado meta 
    Summary          // Pantalla de resumen antes de lanzar la partida/acción
};
// Modo general de juego seleccionado
enum class GameMode
{
    None,        // Sin modo seleccionado aún
    Manual,      // El jugador mueve las fichas manualmente
    Intelligent  // El algoritmo de búsqueda resuelve o asiste
};

// Opciones disponibles dentro de la pantalla Manual
enum class ManualOption
{
    None,          // Ninguna opción elegida
    NewRandom,     // Generar un tablero inicial aleatorio nuevo
};

// Configuración del estado inicial para el modo inteligente
enum class StartOption
{
    None,        // Sin elección
    UserChoice,  // El usuario ingresa o personaliza el tablero inicial
    Random       // Se genera un tablero inicial aleatorio
};

// Configuración del estado objetivo para el modo inteligente
enum class GoalOption
{
    None,        // Sin elección
    UserChoice,  // El usuario define una meta personalizada
    Standard     // Usa la configuración meta estándar del puzzle
};

// Señal de alto nivel que MenuManager emite hacia el bucle principal
// para que este ejecute la operación correspondiente y resetee el estado pendiente
enum class Action
{
    None,        // No hay ninguna acción externa solicitada
    NewGame,     // Iniciar o preparar una nueva partida según la configuración elegida
    ViewScores,  // Abrir la vista o consulta de puntuaciones/estadísticas
    StartSmart  // Iniciar el modo inteligente con la configuración elegida
};

/**
- Controlador de navegación y estado de los menús del juego.
- Mantiene las elecciones del usuario a través de las pantallas, construye
- dinámicamente los botones de cada vista y expone acciones hacia main.
 */
class MenuManager
{
public:
    // Ancho de referencia de la ventana para calcular posiciones centradas en X
    static constexpr int kScreenWidth = 800;

    // Inicializa la máquina de estados del menú en la pantalla principal con valores por defecto
    MenuManager();

    // Evalúa clics en los botones activos de la pantalla actual y dispara su onClick
    void Update();

    // Renderiza el título, textos informativos/resumen y los botones de currentScreen
    // Es const porque dibujar la interfaz no debe mutar el estado del gestor
    void Draw() const;

    // Devuelve true si el usuario activó la opción de salir de la aplicación
    bool IsExitRequested() const;

    // Restablece las selecciones de modo/opciones y devuelve la vista a Screen::Main
    void BackToMain();

    // Lee y consume pendingAction dejándola en `Action::None` tras consultarla
    Action GetAction();

    // Indica si el inicio del modo inteligente debe ser aleatorio
    bool StartIsRandom() const;

    // Indica si la meta del modo inteligente es la estándar (false = el usuario la elige)
    bool GoalIsStandard() const;

    // Indica si la partida manual elegida es el nivel 2 (reto con límite de movimientos y tiempo)
    bool ChallengeLevel() const;

private:
    // Empareja un Button de UI con la función/lambda que se ejecutará al hacer clic
    struct MenuItem
    {
        Button button;
        std::function<void()> onClick;
    };

    // Transiciona a next, actualiza currentScreen y regenera el vector items
    void GoTo(Screen next);

    // Instancia los `MenuItem` correspondientes a currentScreen y sus transiciones
    void BuildButtons();

    // Calcula la posición vertical del siguiente botón, lo añade a items y enlaza su callback
    void AddButton(const std::string &label, std::function<void()> onClick);

    // Genera las cadenas descriptivas con el modo y opciones elegidos para la pantalla Summary
    std::vector<std::string> SummaryLines() const;

    // Dibuja el encabezado principal correspondiente a currentScreen
    void DrawTitle() const;

    // Utilidad estática para centrar horizontalmente un texto en kScreenWidth a altura y
    static void DrawCenteredText(const std::string &text, int y, int fontSize, Color color);

    Screen currentScreen;        // Pantalla activa en este momento
    GameMode mode;               // Modo de juego elegido hasta ahora
    ManualOption manualOption;   // Subopción elegida en modo manual
    StartOption startOption;     // Subopción de inicio elegida en modo inteligente
    GoalOption goalOption;       // Subopción de meta elegida en modo inteligente
    bool challengeLevel;         // true si el jugador eligió el nivel 2 en modo manual
    bool exitRequested;          // Bandera de salida solicitada desde el menú
    Action pendingAction;        // Solicitud pendiente para que main la procese con GetAction()
    std::vector<MenuItem> items; // Colección de botones y callbacks de la pantalla actual
};