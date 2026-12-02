#pragma once // Evita que este archivo de cabecera se incluya más de una vez
#include <string>

/**
 * Componente de entrada para capturar el alias del jugador antes de iniciar la partida.
 * Maneja el texto escrito, el límite de caracteres, la confirmación con ENTER y el reinicio.
 */
class AliasInput
{
public:
    // Límite máximo de caracteres del alias (mantiene el diseño de la UI)
    static constexpr int kMaxLength = 12;

    // Limpia el texto y quita la confirmación para una nueva captura
    void Reset();

    // Procesa en el frame actual los caracteres escritos, BACKSPACE y ENTER
    void Update();

    // Dibuja el campo de texto y las instrucciones. Es const porque no modifica el estado
    void Draw() const;

    // true cuando el usuario confirmó un alias no vacío con ENTER
    bool IsConfirmed() const;

    // Devuelve el alias escrito sin copiarlo
    const std::string &GetAlias() const;

private:
    std::string text;        // Alias que escribe el usuario
    bool confirmed = false;  // Pasa a true al confirmar con ENTER
};