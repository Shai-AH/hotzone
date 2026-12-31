#ifndef PLAYER_HPP_INCLUDED
#define PLAYER_HPP_INCLUDED
#include "Obstacle.hpp"

struct Circle {
    Vector2 center;
    float radius;
};

class Player{
protected:
    Color color;
    Vector2 position;
    double speed;
    double angle;
    double angularVelocity;
public:
    Player(Color color, Vector2 position) : speed(5), angle(0), angularVelocity(3.35){
        this -> color = color;
        this -> position = position;
    }
    virtual ~Player() {};
    virtual void Draw() = 0;
    virtual void Update() = 0;
    virtual void EventHandler(Obstacle obstacles[]) = 0;
    virtual bool getIsAlive() = 0;
    virtual Circle getCircle() = 0;
    virtual Circle getWeapon() = 0;
    virtual void kill() = 0;
    virtual void respawn(Vector2 newPos) = 0;
    virtual double getLastDeadTime() = 0;
};

#endif // PLAYER_HPP_INCLUDED
