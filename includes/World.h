#pragma once
#include <list>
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

private:
    void checkCollisions();
    void removeDeadOrganisms();
    void performActions();
};