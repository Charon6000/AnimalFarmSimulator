#include "Plant.h"
#include "World.h"
#include "Organism.h"
#include "WIN.h"
#include "WinManager.h"

#include "ncurses.h"
#include <stdlib.h>

// Zwykly konstruktor Roslin
Plant::Plant(int strength, int x, int y, char character) 
: Organism(strength, 0, x, y, character)    {}

// Konstruktor rosliny z jsona
Plant::Plant(const json& j) : Organism(j)   {}

// Akcja rosliny co ture
void Plant::action(World* world)
{
    this->age++;
    spread(world);
}

// Kolizja rosliny z innym organizmem
void Plant::collision(Organism* other, World* world)
{
    world->raports.push_back("Kol. " + std::string(1,this->GetCharacter())+" " + std::string(1, other->GetCharacter()));
    if(!GetAlive() || !other || !other->GetAlive())
        return;

    if(other->GetStrength() >= this->GetStrength())
        this->Kill(world);
    else if(other->GetCharacter() != 'C') // Human can eat the plant without dying
        other->Kill(world);
}

// Drawing the plant on the world
void Plant::draw(World* world)
{
    wattron(world->winM->playWin->window, COLOR_PAIR(world->winM->plantColor));
    mvwprintw(world->winM->playWin->window, this->y, this->x, "%c", this->character);
}

Plant::~Plant()
{
    // destruktor
}

// Cloning the plant for spreading
Organism* Plant::Clone()
{
    return new Plant(this->strength, this->x, this->y, this->character);
}

// Spreading logic for the plant
void Plant::spread(World* world)
{
    if(rand() % 100 < spreadChance)
    {
        int x = (rand() % 3) - 1; // losowy ruch w osi x (-1, 0, 1)
        int y = (rand() % 3) - 1; // losowy ruch w osi y (-1, 0, 1)
        Organism* collidingOrg = world->isColliding(this->x + x, this->y + y);
        if(collidingOrg == nullptr)
        {
            world->organisms.push_back(Clone());
            world->raports.push_back("Rozprzes. " + std::string(1,this->GetCharacter()));


            if(this->x + x>0 && this->x + x < world->winM->playWin->width)
                this->x += x;

            if(this->y + y >0 && this->y + y < world->winM->playWin->height)
                this->y += y;
        }
    }       
}