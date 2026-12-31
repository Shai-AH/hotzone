#ifndef GRID_HPP_INCLUDED
#define GRID_HPP_INCLUDED
#include "raylib.h"

class Grid{
    Color purple = {191, 64, 191, 255};
public:
    double cellSize = 100;
    int cellCountX = 12;
    int cellCountY = 7;

    void Draw(){
        for(int i = 0; i < cellCountX; i++){
            DrawRectangle(i * cellSize, 0, 3, GetScreenHeight(), purple);
        }
        for(int i = 0; i < cellCountY; i++){
            DrawRectangle(0, i * cellSize, GetScreenWidth(), 3, purple);
        }
    }
};

#endif // GRID_HPP_INCLUDED
