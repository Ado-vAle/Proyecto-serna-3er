//Define la interfaz de heurísticas para A* 
//calculan la distancia estimada entre un tablero y la meta
//Manhattan (distancia Manhattan) y Hamming (número de fichas mal colocadas).
#pragma once
#include "Board.h" 

class Heuristic
{
public:
    virtual ~Heuristic() = default;
    
    virtual int Calculate(const Board &current, const Board &goal) const = 0;
};


class ManhattanHeuristic : public Heuristic
{
public:
    
    int Calculate(const Board &current, const Board &goal) const override;
};

class HammingHeuristic : public Heuristic
{
public:
    
    int Calculate(const Board &current, const Board &goal) const override;
};