#include "World.h"

#include "WinManager.h"
#include "WIN.h"

#include "Organism.h"
#include "Human.h"
#include "Wolf.h"
#include "Sheep.h"
#include "Turtle.h"
#include "Antelope.h"
#include "Fox.h"
#include "Guarana.h"
#include "Blueberry.h"
#include "Hogweed.h"
#include "Grass.h"
#include "MoveDirectionEnum.h"

#include <fstream> 


World::World(WinManager* winM)
{
    this->winM = winM;
    this->organisms = list<Organism*>();
    randomlyAddOrganism(10);
}

World::World(WinManager* winM,list<Organism*> organisms)
{
    this->winM = winM;
    this->organisms = organisms;
    randomlyAddOrganism(10);
}

World::World(string filename)
{
    std::ifstream file(filename);
    json j;
    file >> j;
    file.close();

    this->winM = new WinManager(j["winM"]);

    for(auto r: j["raports"])
    {
        raports.push_back(r.get<std::string>());
    }

    for (auto orgJson : j["organisms"])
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


void World::nextTurn()
{
    raports.clear();    

    performActions();

    checkCollisions();

    removeDeadOrganisms();    
}

void World::drawWorld()
{
    // draws info
    drawInfo();
    // draws each organisms from list
    drawOrganisms();

    //draws raports
    drawRaports();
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
    for(auto o : sortByInitiative())
    {
        if(o->GetAlive())
            o->action(this);
    }
}

list<Organism*> World::sortByInitiative()
{
    list<Organism*> sortedList = organisms;
    sortedList.sort([](Organism* a, Organism* b) {
        if(a->GetInitiative() > b->GetInitiative()) 
            return true;
        else if (a->GetAge() > b->GetAge())
            return true;
        else
            return false;
    });
    return sortedList;
}

void World::setHumanMoveDirection(MoveDirectionEnum direction)
{
    for (auto o : organisms)
    {
        if (o->GetCharacter() == 'C')
        {
            if(direction == MoveDirectionEnum::SPECIAL)
            {
                ((Human*)o)->setSpecial();
                break;
            }
            ((Human*)o)->moveDirection = direction;
            break;
        }
    }
}

void World::saveToFile(string filename)
{
    ofstream file(filename);
    file << this->toJson().dump(4); //dump sprawia, że json nie jest w jednej linii
    file.close();
}

void World::InputManagement(char input, bool& isRunning)
{
    switch(input)
    {
        case MoveDirectionEnum::UP:
            setHumanMoveDirection(MoveDirectionEnum::UP);
            break;
        case MoveDirectionEnum::DOWN:
            setHumanMoveDirection(MoveDirectionEnum::DOWN);
            break;
        case MoveDirectionEnum::LEFT:
            setHumanMoveDirection(MoveDirectionEnum::LEFT);
            break;
        case MoveDirectionEnum::RIGHT:
            setHumanMoveDirection(MoveDirectionEnum::RIGHT);
            break;
        case MoveDirectionEnum::SPECIAL:
            setHumanMoveDirection(MoveDirectionEnum::SPECIAL);
            break;
        case MoveDirectionEnum::EXIT:
            endwin();
            isRunning = false;
            break;
        case MoveDirectionEnum::NEXT:
            nextTurn();
            break;
        case MoveDirectionEnum::SAVE:
            saveToFile("config.json");
            break;
    }
}

void World::randomlyAddOrganism(int count)
{
    organisms.push_back((Organism*)new Human(winM->playWin->width / 2, winM->playWin->height / 2));
    for (size_t i = 0; i < count; i++)
    {
        int x = rand() % winM->playWin->width;
        int y = rand() % winM->playWin->height;

        if (isColliding(x, y) == nullptr)
        {
            int orgType = rand() % 9;
            switch (orgType)
            {
                case 0:
                    organisms.push_back((Organism*)new Wolf(x, y));
                    break;
                case 1:
                    organisms.push_back((Organism*)new Sheep(x, y));
                    break;
                case 2:
                    organisms.push_back((Organism*)new Turtle(x, y));
                    break;
                case 3:
                    organisms.push_back((Organism*)new Antelope(x, y));
                    break;
                case 4:
                    organisms.push_back((Organism*)new Fox(x, y));
                    break;
                case 5:
                    organisms.push_back((Organism*)new Guarana(x, y));
                    break;
                case 6:
                    organisms.push_back((Organism*)new Grass(x, y));
                    break;
                case 7:
                    organisms.push_back((Organism*)new Blueberry(x, y));
                    break;
                case 8:
                    organisms.push_back((Organism*)new Hogweed(x, y));
                    break;
            }
        }
    }
}

void World::drawRaports()
{
    int i = 0, j = 0;
    for (auto  r : raports)
    {
        if(j >= winM->raportWin->width){
            j=0;
            i++;
        }
        mvwprintw(winM->raportWin->window, i%winM->raportWin->height, j, "%s",r.c_str());
        j+=20;
    }
}

void World::drawOrganisms()
{
    for(auto o : organisms)
    {
        o->draw(this);
    }
}

void World::drawInfo()
{
    mvwprintw(winM->infoWin->window, 1, 1, "Hubert Witkowski 207985");
}

json World::toJson() const
{
    json organismsJson = json::array();
    for (auto org : organisms)    {
        organismsJson.push_back(org->toJson());
    }

    json raportsJson = json::array();
    for (auto r : raports)    {
        raportsJson.push_back(r);
    }
    
    return {
        {"winM", winM->toJson()},
        {"organisms", organismsJson},
        {"raports", raportsJson},
    };
}