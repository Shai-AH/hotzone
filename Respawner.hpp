#ifndef RESPAWNER_HPP_INCLUDED
#define RESPAWNER_HPP_INCLUDED

class Respawner{
    Color purple = {191, 64, 191, 255};
    Vector2 position;
    Rectangle rectOuter;
    Color color;
public:
    Respawner(){}
    ~Respawner(){}
    void setPosition(double x, double y, Color col){
        position.x = x;
        position.y = y;
        rectOuter = {position.x, position.y, 100.0, 100.0};
        color = col;
    }
    void Draw(){
        DrawRectangle(rectOuter.x, rectOuter.y, rectOuter.width, rectOuter.height, color);
    }
    Vector2 getPosition(){
        return {position.x + 50, position.y + 50};
    }
};

#endif // RESPAWNER_HPP_INCLUDED
