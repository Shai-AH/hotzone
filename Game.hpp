#ifndef GAME_HPP_INCLUDED
#define GAME_HPP_INCLUDED
#include "Grid.hpp"
#include "Player.hpp"
#include "PlayerQ.hpp"
#include "PlayerZ.hpp"
#include "Hotzone.hpp"
#include "PlayerP.hpp"
#include "PlayerM.hpp"
#include "Respawner.hpp"
#include "Obstacle.hpp"

class Game{
    bool gameOver;
    int winner;
    Grid grid;
    Hotzone hotzone;
    Obstacle obstacles[12];
    Player* players[4];
    Respawner respawners[4];
public:
    Game(){
        respawners[0].setPosition(0, 0, {122, 38, 38, 255});
        respawners[1].setPosition(GetScreenWidth() - 100, 0, {90, 86, 133, 255});
        respawners[2].setPosition(0, GetScreenHeight() - 100, {219, 182, 0, 255});
        respawners[3].setPosition(GetScreenWidth() - 100, GetScreenHeight() - 100, {103, 148, 104, 255});

        players[0] = new PlayerQ(RED, Vector2{50, 50});
        players[1] = new PlayerZ(BLUE, Vector2{GetScreenWidth() - 50, 50});
        players[2] = new PlayerP(YELLOW, Vector2{50, GetScreenHeight() - 50});
        players[3] = new PlayerM(GREEN, Vector2{GetScreenWidth() - 50, GetScreenHeight() - 50});

        obstacles[0].setObstacle(3*grid.cellSize, grid.cellSize);
        obstacles[1].setObstacle(4*grid.cellSize, grid.cellSize);
        obstacles[2].setObstacle(3*grid.cellSize, 2*grid.cellSize);
        obstacles[3].setObstacle(7*grid.cellSize, grid.cellSize);
        obstacles[4].setObstacle(8*grid.cellSize, grid.cellSize);
        obstacles[5].setObstacle(8*grid.cellSize, 2*grid.cellSize);
        obstacles[6].setObstacle(3*grid.cellSize, 4*grid.cellSize);
        obstacles[7].setObstacle(4*grid.cellSize, 5*grid.cellSize);
        obstacles[8].setObstacle(3*grid.cellSize, 5*grid.cellSize);
        obstacles[9].setObstacle(7*grid.cellSize, 5*grid.cellSize);
        obstacles[10].setObstacle(8*grid.cellSize, 5*grid.cellSize);
        obstacles[11].setObstacle(8*grid.cellSize, 4*grid.cellSize);

        gameOver = false;
        winner = -1;
    };
    ~Game(){
        for(int i = 0; i < 4; i++){
            delete players[i];
        }
    }
    void Draw(){
        grid.Draw();
        hotzone.Draw();
        for(auto n : obstacles){
            n.Draw();
        }
        for(auto n : respawners){
            n.Draw();
        }
        for(int i = 0; i < 4; i++){
            players[i]->Draw();
        }
        if(gameOver){
            if(winner == 0){
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0,0,0,180}); // dark overlay
                DrawText("PLAYER Q WINS!", GetScreenWidth()/2 - 205, GetScreenHeight()/2 - 20, 50, RED);
            }
            else if(winner == 1){
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0,0,0,180}); // dark overlay
                DrawText("PLAYER Z WINS!", GetScreenWidth()/2 - 205, GetScreenHeight()/2 - 20, 50, BLUE);
            }
            else if(winner == 2){
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0,0,0,180}); // dark overlay
                DrawText("PLAYER P WINS!", GetScreenWidth()/2 - 205, GetScreenHeight()/2 - 20, 50, YELLOW);
            }
            else if(winner == 3){
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0,0,0,180}); // dark overlay
                DrawText("PLAYER M WINS!", GetScreenWidth()/2 - 205, GetScreenHeight()/2 - 20, 50, GREEN);
            }
        }
    }

    void Update(){
        for(int i = 0; i < 4; i++){
            players[i]->EventHandler(obstacles);
            players[i]->Update();
        }
        hotzone.barFill(players);

        for(int i = 0; i < 4; i++){ //i is the killer check
            for(int j = 0; j < 4; j++){ //j is player being killed check
                if(i == j) continue; // don't hit yourself
                if(!players[i]->getIsAlive()) continue; // dead players can't kill
                if(!players[j]->getIsAlive()) continue; // don't kill already dead players
                if(CheckCollisionCircles(players[i]->getWeapon().center, players[i]->getWeapon().radius, players[j]->getCircle().center, players[j]->getCircle().radius)){
                    players[j]->kill();
                }//continue means go back to increment loop again without looking what is belowq
            }
        }

        for(int i = 0; i < 4; i++){ //Check for each player if any is Dead
            if(!players[i]->getIsAlive()){
                if(GetTime() - players[i]->getLastDeadTime() > 3.0){ //if their deadtime > 3.0
                    players[i]->respawn(respawners[i].getPosition()); //respawn at spawner 0 - 3
                }
            }
        }
        if(hotzone.isComplete()){
            gameOver = true;
            winner = hotzone.getLastPlayer();
        }
        if(gameOver) return; //to freeze the entire game IT'S JUST THAT SIMPLE
    }
    bool isGameOver() { return gameOver; } //FOR main() to check
};

#endif // GAME_HPP_INCLUDED
