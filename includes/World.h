#pragma once
#include <list>
#include "MoveDirectionEnum.h"
#include <string>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
using namespace std;

class Organism;
class WinManager;

class World{
public:
    WinManager* winM;

    World(WinManager* winM);
    World(WinManager* winM,list<Organism*> organisms);
    World(string filename);
    void nextTurn();
    void drawWorld();
    ~World();
    list<Organism*> organisms;
    list<string> raports;
    Organism* isColliding(int x, int y);
    void setHumanMoveDirection(MoveDirectionEnum direction);
    void saveToFile(string filename);
    void InputManagement(char input, bool& isRunning);
private:
    list<Organism*> sortByInitiative();
    void randomlyAddOrganism(int count);
    void checkCollisions();
    void removeDeadOrganisms();
    void performActions();
    void drawRaports();
    void drawOrganisms();
    void drawInfo();
    json toJson() const;
};