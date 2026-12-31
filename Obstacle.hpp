#ifndef OBSTACLE_HPP_INCLUDED
#define OBSTACLE_HPP_INCLUDED
#include "Grid.hpp"

class Obstacle{
    Vector2 position;
    Grid grid;
    Color purple = {191, 64, 191, 255};
public:
    Obstacle(){}
    ~Obstacle(){}

    void setObstacle(double x, double y){
        position.x = x;
        position.y = y;
    }

    void Draw(){
        DrawRectangle(position.x, position.y, grid.cellSize, grid.cellSize, purple);
    }

    Rectangle getRect(){
        return Rectangle{(float)position.x, (float)position.y, (float)grid.cellSize, (float)grid.cellSize};
    }
};

#endif // OBSTACLE_HPP_INCLUDED
