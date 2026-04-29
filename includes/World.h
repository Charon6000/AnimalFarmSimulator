#pragma once
#include <list>
#include "MoveDirectionEnum.h"
using namespace std;

class Organism;
class WinManager;

class World{
public:
    WinManager* winM;

    World(WinManager* winM);
    World(WinManager* winM,list<Organism*> organisms);
    void nextTurn();
    void drawWorld();
    ~World();
    list<Organism*> organisms;
    Organism* isColliding(int x, int y);
    void setHumanMoveDirection(MoveDirectionEnum direction);
private:
    void checkCollisions();
    void removeDeadOrganisms();
    void performActions();
};