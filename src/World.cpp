#include "World.h"
#include "Organism.h"
#include "WinManager.h"
#include "WIN.h"
#include "MoveDirectionEnum.h"
#include "Human.h"
#include <fstream> 
#include "Wolf.h"
#include "Sheep.h"
#include "Turtle.h"
#include "Antelope.h"
#include "Fox.h"
#include "Guarana.h"
#include "Blueberry.h"
#include "Hogweed.h"
#include "Grass.h"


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

World::World(string filename)
{
    std::ifstream file(filename);
    json j;
    file >> j;
    file.close();

    this->winM = new WinManager(j["winM"]);

    for (const auto& orgJson : j["organisms"])
    {
        // Create organisms based on JSON data
        switch (orgJson["character"].get<char>())
        {
            case 'W':
                organisms.push_back((Organism*)new Wolf(orgJson));
                break;
            case 'S':
                organisms.push_back((Organism*)new Sheep(orgJson));
                break;
            case 'T':
                organisms.push_back((Organism*)new Turtle(orgJson));
                break;
            case 'A':
                organisms.push_back((Organism*)new Antelope(orgJson));
                break;
            case 'F':
                organisms.push_back((Organism*)new Fox(orgJson));
                break;
            case 'R':
                organisms.push_back((Organism*)new Guarana(orgJson));
                break;
            case 'G':
                organisms.push_back((Organism*)new Grass(orgJson));
                break;
            case 'B':
                organisms.push_back((Organism*)new Blueberry(orgJson));
                break;
            case 'H':
                organisms.push_back((Organism*)new Hogweed(orgJson));
                break;
            case 'C':
                organisms.push_back((Organism*)new Human(orgJson));
                break;
        default:
            break;
        }
    }
}

void World::saveToFile(string filename)
{
    ofstream file(filename);
    file << this->toJson();
    file.close();
}

json World::toJson() const
{
    json organismsJson = json::array();
    for (auto org : organisms)    {
        organismsJson.push_back(org->toJson());
    }
    
    return {
        {"winM", winM->toJson()},
        {"organisms", organismsJson}
    };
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