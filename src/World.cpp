#include "World.h"
#include "Organism.h"

World::World(WinManager* winM)
{
    this->winM = winM;
    this->organisms = list<Organism*>();
}

World::World(WinManager* winM,list<Organism*> organisms)
{
    this->winM = winM;
    this->organisms = organisms;
}

void World::nextTurn()
{
    // wykonuje akcje każdego organizmu z listy
    for(auto o : organisms)
    {
        o->action(this);
    }
}

void World::drawWorld()
{
    // rysuje każdy organizm z listy 
    for(auto o : organisms)
    {
        o->draw(this);
    }
}

World::~World()
{
    // destruktor
}