//Gestiona la entrada del alias del jugador: captura el texto que escribe 
// lo dibuja en pantalla, y permite confirmarlo para obtener el alias final
#pragma once
#include <string>

class AliasInput
{
public:
    
    static constexpr int kMaxLength = 12;

    void Reset();

    void Update();
    
    void Draw() const;

    bool IsConfirmed() const;
    
    const std::string &GetAlias() const;

private:
    std::string text;        
    bool confirmed = false;  
};