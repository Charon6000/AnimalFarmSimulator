#include "Plant.h"
#include "World.h"
#include "Organism.h"
#include "WIN.h"
#include "WinManager.h"
#include "ncurses.h"
#include <stdlib.h>

// constructor of the Plant class
Plant::Plant(int strength, int x, int y, char character) 
: Organism(strength, 0, x, y, character)
{
}

// Plant action every turn
void Plant::action(World* world)
{
    spread(world);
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

            if(this->x + x>0 && this->x + x < world->winM->playWin->width)
                this->x += x;

            if(this->y + y >0 && this->y + y < world->winM->playWin->height)
                this->y += y;
        }
    }       
}

// Plant collision with another organism
void Plant::collision(Organism* other, World* world)
{
    if(!GetAlive() || !other || !other->GetAlive())
        return;

    switch (other->GetCharacter())
    {

    case 'A': // If the other organism is an animal, the plant dies
        this->SetAlive(false);
        break;

    default:
        if(other->GetStrength() >= this->GetStrength())
            this->SetAlive(false);
        else
            other->SetAlive(false);
        break;
    }
    
}

// Drawing the plant on the world
void Plant::draw(World* world)
{
    mvwprintw(world->winM->playWin->window, this->y, this->x, "%c", this->character);
}

// Cloning the plant for spreading
Organism* Plant::Clone()
{
    return new Plant(this->strength, this->x, this->y, this->character);
}

Plant::~Plant()
{
    // destruktor
}