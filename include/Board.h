//Representa el tablero 3×3 del 8-puzzle: guarda las fichas, permite consultarlas y moverlas, valida movimientos, comprueba si está resuelto o si tiene solución, y puede reiniciarse o barajarse aleatoriamente.
#pragma once 
class Board
{
public:
    static constexpr int kRows = 3;    
    static constexpr int kCols = 3; 
    static constexpr int kEmpty = 0;    
    Board();
    int GetTile(int row, int col) const;
    bool IsValidMove(int row, int col) const;
    bool MoveTile(int row, int col);
    bool IsSolved() const;
    bool IsSolvable() const;
    void Reset();
    void ShuffleRandom(int moveCount);
    bool IsEqualTo(const Board &other) const;
    bool SetTiles(const int values[kRows * kCols]);
private:
    void FindEmpty(int &row, int &col) const;

    int tiles[kRows][kCols]; 
};