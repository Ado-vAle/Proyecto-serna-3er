#pragma once // Evita inclusiones múltiples de este encabezado en la misma unidad de traducción
#include "raylib.h" // Provee el tipo Color

namespace Palette
{
    
    //constexpr Color kDark       = {0x31, 0x29, 0x4C, 0xFF}; // #31294C: títulos, texto principal, bordes
    constexpr Color kViolet     = {0x57, 0x56, 0xBB, 0xFF}; // #5756BB: texto secundario
    constexpr Color kPeriwinkle = {0x81, 0x82, 0xDA, 0xFF}; // #8182DA: fichas movibles y botón en hover
    constexpr Color kLavender   = {0xA1, 0x8D, 0xDD, 0xFF}; // #A18DDD: botones y casillas vacías
    constexpr Color kOrchid     = {0xD3, 0xA3, 0xDA, 0xFF}; // #D3A3DA: fichas no movibles
    //constexpr Color kLilac    = {0xE1, 0xB1, 0xE8, 0xFF}; // #E1B1E8: fondo de las pantallas
    constexpr Color kWhite    = {0xFF, 0xFF, 0xFF, 0xFF}; // Blanco puro, por si hace falta
    //kBlack
    constexpr Color kDark     = {0x00, 0x00, 0x00, 0xFF}; // #000000: negro puro

    constexpr Color kIndigo{44, 32, 129, 255};    // #2C2081
    constexpr Color kNightBlue{18, 28, 105, 255}; // #121C69

    //kPurple
    constexpr Color kLilac{87, 50, 153, 255};    // #573299

    constexpr Color kMuted      = {0x7A, 0x74, 0xA8, 0xFF}; // #7A74A8: instrucciones en pie de pantalla (antes GRAY)
    constexpr Color kWarning    = {0xB0, 0x30, 0x6A, 0xFF}; // #B0306A: errores y derrotas (antes RED)
    constexpr Color kSuccess    = {0x2E, 0x7D, 0x6B, 0xFF}; // #2E7D6B: partida resuelta y meta alcanzada (antes DARKGREEN)
    constexpr Color kSelected   = {0xFF, 0xE8, 0xA3, 0xFF}; // #FFE8A3: casilla elegida en modo inteligente (antes YELLOW)
}