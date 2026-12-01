#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include <string>

// Registro individual de un jugador dentro del ranking/historial
struct ScoreEntry
{
    std::string alias; // Nombre o alias del jugador
    int points;        // Puntos acumulados del jugador
    std::string date;  // Fecha de la última partida registrada 
};
// Nodo de una lista enlazada simple implementada manualmente (sin std::list/std::vector)
struct Node
{
    ScoreEntry data; // Información de puntuación almacenada en este nodo
    Node *next;      // Puntero al siguiente nodo en la secuencia (nullptr si es el último)
};

/**
- Administra un historial/ranking de puntuaciones mediante una lista enlazada simple
- y permite cargarlo o guardarlo en disco como archivo de texto plano.
- Aplica RAII: reserva/libera nodos dinámicos en constructor y destructor, y deshabilita
- la copia para evitar dobles liberaciones o punteros colgantes.
 */
class ScoreRegistry
{
public:
    // Inicializa la lista vacía 
    ScoreRegistry();

    // Libera todos los nodos de la lista enlazada para evitar fugas de memoria
    ~ScoreRegistry();

    // Constructor de copia eliminado: impide copiar la lista y compartir punteros crudos
    ScoreRegistry(const ScoreRegistry &) = delete;

    // Operador de asignación por copia eliminado por la misma regla de propiedad única
    ScoreRegistry &operator=(const ScoreRegistry &) = delete;

    // Lee registros desde `ruta`; si el archivo no existe o no puede abrirse,
    // deja la lista vacía y devuelve false (o true si carga correctamente según implementación)
    bool Load(const std::string &path);

    // Serializa todos los nodos de la lista en ruta, un registro por línea
    // Es const porque guardar no modifica la lista en memoria
    bool Save(const std::string &path) const;

    // Si alias ya existe en la lista, acumula `puntos` y actualiza `fecha`;
    // si no existe, crea un nuevo Nodo al final con esos datos
    void Register(const std::string &alias, int points, const std::string &date);

    // Reordena los nodos o sus datos en orden descendente por `puntos` (mayor a menor)
    void Sort();

    // Expone puntero constante al primer nodo para recorrer la lista desde fuera
    // sin permitir modificar los enlaces ni los nodos directamente
    const Node *First() const;

    
    static std::string CurrentDate();

private:
    Node *head; // Cabeza de la lista enlazada simple (`nullptr` cuando está vacía)
};