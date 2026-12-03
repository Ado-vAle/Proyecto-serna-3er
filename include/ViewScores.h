//muestra la tabla de las 10 mejores puntuaciones 
#pragma once 
#include "Scores.h" 


 */
class ScoresView
{
public:
    
    static constexpr int kTopCount = 10;

    void Draw(const ScoreRegistry &registry) const;
};