//guarda su posición/tamaño y su texto, sabe dibujarse y detecta si el usuario hizo clic sobre él.
#pragma once
#include <string>
#include "raylib.h" 

class Button
{
public:
    
    Button(Rectangle bounds, std::string label);
    
    void Draw() const;

    bool IsClicked() const;

private:
    Rectangle bounds;  
    std::string label; 
};