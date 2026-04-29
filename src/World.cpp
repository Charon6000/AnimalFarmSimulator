#include "World.h"
#include "Organism.h"
#include "WinManager.h"
#include "WIN.h"
#include "MoveDirectionEnum.h"
#include "Human.h"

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
    performActions();

    checkCollisions();

    removeDeadOrganisms();    
}

// Gives a colliding Organism
Organism* World::isColliding(int x, int y)
{
    for (auto org : organisms)
    {
        if (org->GetX() == x && org->GetY() == y)
            return org;
    }
    return nullptr;
}

// check for collisions between organisms
void World::checkCollisions()
{
    for (auto orgI = organisms.begin(); orgI != organisms.end(); ++orgI)
    {
        if (!(*orgI)->GetAlive()) continue;
        auto orgJ = orgI;
        orgJ++;
        for (; orgJ != organisms.end(); ++orgJ)
        {
            if ((*orgI)->GetX() == (*orgJ)->GetX() && (*orgI)->GetY() == (*orgJ)->GetY())
            {
                (*orgI)->collision(*orgJ, this);
            }
        }
    }
}

// delete dead organisms and remove them from the list
void World::removeDeadOrganisms()
{
    for (auto org = organisms.begin(); org != organisms.end();)
    {
        if(!(*org)->GetAlive())
        {
            delete *org;
            org = organisms.erase(org);
        }
        else
        {
            ++org;
        }
    }
}

// perform action of each organism
void World::performActions()
{
    for(auto o : organisms)
    {
        if(o->GetAlive())
            o->action(this);
    }
}

void World::drawWorld()
{
    // draws each organism from list
    for(auto o : organisms)
    {
        o->draw(this);
    }
}

void World::setHumanMoveDirection(MoveDirectionEnum direction)
{
    for (auto o : organisms)
    {
        if (o->GetCharacter() == 'C')
        {
            ((Human*)o)->moveDirection = direction;
            break;
        }
    }
}

World::~World()
{
    // destructor
    for (auto o : organisms)
    {
        delete o;
    }

    delete winM;
}