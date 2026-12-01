#pragma once // Evita que este archivo de cabecera se incluya más de una vez en la misma unidad de traducción
#include <string>

/**
 * Pantalla/componente de entrada para capturar el alias del jugador antes de iniciar partida.
 * Gestiona el texto ingresado, el límite de longitud, la confirmación con ENTER y el reinicio.
 */
class CapturaAlias
{
public:
    // Límite máximo de caracteres permitidos en el alias para mantener el diseño de la UI
    static constexpr int kLongitudMaxima = 12;

    // Limpia el texto acumulado y restablece `confirmado` a false para una nueva captura
    void Reiniciar();

    // Procesa la entrada del teclado en el frame actual: caracteres imprimibles,
    // retroceso (backspace) para borrar y ENTER para validar y confirmar el alias
    void Update();

    // Renderiza el campo de texto, el cursor/borde y las indicaciones para el jugador
    // Es const porque dibujar no modifica el estado de CapturaAlias
    void Draw() const;

    // Indica si el usuario ya validó su entrada (texto no vacío + tecla ENTER)
    bool Confirmado() const;

    // Devuelve una referencia constante al alias actual sin copiar la cadena completa
    const std::string &Alias() const;

private:
    std::string texto = "";  // Contenido actual del alias escrito por el usuario
    bool confirmado = false; // Bandera que pasa a true al confirmar un alias válido con ENTER
};