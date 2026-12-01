#include "Scores.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <utility>

ScoreRegistry::ScoreRegistry() : head(nullptr) {}

ScoreRegistry::~ScoreRegistry()
{
    // Libera cada nodo de la lista para no dejar memoria sin liberar
    Node *actual = head;
    while (actual != nullptr)
    {
        Node *siguiente = actual->next;
        delete actual;
        actual = siguiente;
    }
}

bool ScoreRegistry::Load(const std::string &path)
{
    std::ifstream archivo(path);
    if (!archivo)
    {
        // Si el archivo todavía no existe, no es un error: se crea al guardar
        return false;
    }

    std::string linea;
    while (std::getline(archivo, linea))
    {
        // Cada línea tiene el formato alias;puntos;fecha
        std::size_t separador1 = linea.find(';');
        if (separador1 == std::string::npos)
        {
            continue; // Línea mal formada: se ignora
        }
        std::size_t separador2 = linea.find(';', separador1 + 1);
        if (separador2 == std::string::npos)
        {
            continue;
        }

        std::string alias = linea.substr(0, separador1);
        int points = std::atoi(linea.substr(separador1 + 1, separador2 - separador1 - 1).c_str());
        std::string date = linea.substr(separador2 + 1);
        Register(alias, points, date);
    }
    return true;
}

bool ScoreRegistry::Save(const std::string &path) const
{
    std::ofstream archivo(path); // Sobrescribe el archivo completo
    if (!archivo)
    {
        return false;
    }

    for (const Node *actual = head; actual != nullptr; actual = actual->next)
    {
        archivo << actual->data.alias << ';'
                << actual->data.points << ';'
                << actual->data.date << '\n';
    }
    return true;
}

void ScoreRegistry::Register(const std::string &alias, int points, const std::string &date)
{
    // Busca el alias; si ya existe, acumula los puntos y actualiza la fecha
    Node *actual = head;
    Node *ultimo = nullptr;
    while (actual != nullptr)
    {
        if (actual->data.alias == alias)
        {
            actual->data.points += points;
            actual->data.date = date;
            return;
        }
        ultimo = actual;
        actual = actual->next;
    }

    // No existe: se agrega un nodo nuevo al final de la lista
    Node *nuevo = new Node{ScoreEntry{alias, points, date}, nullptr};
    if (ultimo != nullptr)
    {
        ultimo->next = nuevo;
    }
    else
    {
        head = nuevo;
    }
}

void ScoreRegistry::Sort()
{
    // Ordenamiento de burbuja sobre los datos de los nodos:
    // repite recorridos hasta que no haya intercambios
    bool huboCambios = true;
    while (huboCambios)
    {
        huboCambios = false;
        for (Node *actual = head;
             actual != nullptr && actual->next != nullptr;
             actual = actual->next)
        {
            if (actual->data.points < actual->next->data.points)
            {
                std::swap(actual->data, actual->next->data);
                huboCambios = true;
            }
        }
    }
}

const Node *ScoreRegistry::First() const
{
    return head;
}

std::string ScoreRegistry::CurrentDate()
{
    std::time_t ahora = std::time(nullptr);
    std::tm *local = std::localtime(&ahora);
    char buffer[11]; // "AAAA-MM-DD" más el carácter nulo
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
    return std::string(buffer);
}