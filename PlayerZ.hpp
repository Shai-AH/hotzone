#ifndef PLAYERZ_HPP_INCLUDED
#define PLAYERZ_HPP_INCLUDED
#include "raylib.h"
#include "Player.hpp"
#include "Stack.hpp"
#include <cmath>
#include "Obstacle.hpp"


class PlayerZ : public Player{
    Rectangle rect;
    Circle circ;
    Circle weapon;
    bool rotateA;
    bool rotateC;
    Stack<bool> lastRotate;
    bool isAlive;
    double lastDeadtime;
public:
    PlayerZ(Color color, Vector2 position) : Player(color, position), lastRotate(1){
        lastDeadtime = 0;
        isAlive = true;
        rotateA = true;
        rotateC = false;
        rect = {position.x, position.y, 50.0, 5.0};
        circ = {{position.x, position.y}, 25.0};
        weapon = {{position.x + cos(angle) * rect.width, position.y + sin(angle) * rect.height}, 1.0};
    };

    void Draw() override{
        if(isAlive){
            DrawRectanglePro(rect , {0, 2.5}, angle, color);
            DrawCircle(circ.center.x, circ.center.y, circ.radius, color);
            DrawCircle(weapon.center.x, weapon.center.y, weapon.radius, WHITE);
        }
    }
    void Update() override{
        if(isAlive){
            rect.x = position.x;
            rect.y = position.y;
            circ.center.x = position.x;
            circ.center.y = position.y;
            weapon.center.x = position.x + cos(angle * (M_PI /180.0)) * rect.width;
            weapon.center.y = position.y + sin(angle * (M_PI /180.0)) * rect.width;
            if(rotateA) angle += angularVelocity;
            else if(rotateC) angle -= angularVelocity;
        }
    }
    void EventHandler(Obstacle obstacles[]) override{
        if(IsKeyDown(KEY_Z)){
            float prevX = position.x;
            float prevY = position.y;
            //alternate rotate
            if(rotateC) lastRotate.push(true); //If last was Clock then save it in Stack as true
            if(rotateA) lastRotate.push(false);//If last was Anti Clock then save as false
            rotateC = false; //Both rotate off when moving
            rotateA = false;
            //anti clip through border
            position.x = position.x + cos(angle * (M_PI /180.0)) * speed;
            position.y = position.y + sin(angle * (M_PI /180.0)) * speed;
            if(position.x + 25.0 > GetScreenWidth()) position.x = GetScreenWidth() - 25.0;
            if(position.x - 25.0 < 0) position.x = 25.0;
            if(position.y + 25.0 > GetScreenHeight()) position.y = GetScreenHeight() - 25.0;
            if(position.y - 25.0 < 0) position.y = 25.0;
            //anti clip obstacle
            //x and y are restricted seperately by Obstacle because when one is restricted other should change (Player slides)
            for(int i = 0; i < 12; i++){
                if(CheckCollisionCircleRec({position.x, prevY}, 25.0, obstacles[i].getRect())){
                    position.x = prevX;
                }
            }
            for(int i = 0; i < 12; i++){
                if(CheckCollisionCircleRec({position.x, position.y}, 25.0, obstacles[i].getRect())){
                    position.y = prevY;
                }
            }
        }
        else{
            if(!lastRotate.isEmpty()){ //If Stack is NOT EMPTY Then check or else this else statment would run non stop as long as we not press KEY
                bool lastRotateAngle = lastRotate.pop();
                if(lastRotateAngle == true){ //check if Last Rotate was Clock/true then this time turn Anti Clock
                    rotateA = true;
                }
                else if(lastRotateAngle == false){ //check if Last Rotate was Anti/false then this time turn Clock
                    rotateC = true;
                }
            }
        }
    }
    bool getIsAlive() override{ return isAlive; }
    Circle getCircle() override{ return circ; }
    Circle getWeapon() override{ return weapon; }
    void kill() override{
        isAlive = false;
        lastDeadtime = GetTime();
    }
    void respawn(Vector2 newPos){
        position = newPos;
        isAlive = true;
    }
    double getLastDeadTime() override{ return lastDeadtime; }
};

#endif // PLAYERZ_HPP_INCLUDED
