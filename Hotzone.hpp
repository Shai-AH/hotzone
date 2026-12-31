#ifndef HOTZONE_HPP_INCLUDED
#define HOTZONE_HPP_INCLUDED
#include "Player.hpp"

class Hotzone{
    Color purple = {191, 64, 191, 255};
    double fillSpeed; //In terms of angle
    double angle;
    int lastPlayer;
public:
    Circle bigCirc;
    Circle smallCirc;
    Circle mainC;
    Hotzone(){
        bigCirc = {GetScreenWidth()/2, GetScreenHeight()/2, 150.0};
        smallCirc = {GetScreenWidth()/2, GetScreenHeight()/2, 120.0};
        mainC = {GetScreenWidth()/2, GetScreenHeight()/2, 100.0};
        angle = 0;
        fillSpeed = 0.1;
        lastPlayer = -1;
    }
    void Draw(){
        DrawCircle(bigCirc.center.x, bigCirc.center.y, bigCirc.radius, purple);
        DrawCircle(smallCirc.center.x, smallCirc.center.y, smallCirc.radius, BLACK);
        DrawCircle(mainC.center.x, mainC.center.y, mainC.radius, BLACK);
        DrawRing(bigCirc.center, 130.0, 140.0, 0, angle, 64, WHITE);
    }
    void barFill(Player* players[]){
        if(checkForPlayers(players)) angle += fillSpeed;
    }
    bool checkForPlayers(Player* players[]){ //Player Array from main
        int counter = 0;
        lastPlayer = -1;
        for(int i = 0; i < 4; i++){
            if(!players[i]->getIsAlive()) continue; // skip dead players
            if(CheckCollisionCircles(players[i]->getCircle().center, players[i]->getCircle().radius, mainC.center, mainC.radius)){
                counter++;
                lastPlayer = i;
            }
        }
        if(counter == 1) return true;
        else return false;
    }
    bool isComplete(){ return angle >= 360; }
    int getLastPlayer(){ return lastPlayer; }
};

#endif // HOTZONE_HPP_INCLUDED
