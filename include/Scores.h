#pragma once 
#include <string>

// Registro individual de un jugador dentro del ranking/historial
struct ScoreEntry
{
    std::string alias; 
    int points;      
    std::string date;  
};

struct Node
{
    ScoreEntry data; 
    Node *next;     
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

    ~ScoreRegistry();

    
    ScoreRegistry(const ScoreRegistry &) = delete;

    ScoreRegistry &operator=(const ScoreRegistry &) = delete;

    bool Load(const std::string &path);

   
    bool Save(const std::string &path) const;

    void Register(const std::string &alias, int points, const std::string &date);

   
    void Sort();

   
    const Node *First() const;

    
    static std::string CurrentDate();

private:
    Node *head; 
};