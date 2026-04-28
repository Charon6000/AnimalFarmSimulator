#include "Animal.h"
#include "Organism.h"
#include "World.h"
#include "WIN.h"
#include "WinManager.h"
#include "ncurses.h"
#include <stdlib.h>

Animal::Animal(int strength, int initiative, int x, int y, char character)
    : Organism(strength, initiative, x, y, character)
{
}

// Action of the animal each turn
void Animal::action(World* world)
{
    move(world);
}

// Movement logic of animal
void Animal::move(World* world, int range)
{
    int x = rand() % (3*range) - (1*range); // losowy ruch w osi x
    int y = rand() % (3*range) - (1*range); // losowy ruch w osi y

    // Organism* collidingOrg = world->isColliding(this->x + x, this->y + y);
    // if(collidingOrg == nullptr)
    // {
        if(this->x + x>0 && this->x + x < world->winM->playWin->width)
            this->x += x;

        if(this->y + y >0 && this->y + y < world->winM->playWin->height)
            this->y += y;
    // }
    // else
    // {
    //     collision(collidingOrg, world);
    // }
}

void Animal::collision(Organism* other, World* world)
{
    if(!GetAlive() || !other || !other->GetAlive())
        return;

    if(other->GetCharacter() == this->GetCharacter())
    {
        reproduce(world, other);
        return;
    }

    if(other->GetStrength() >= this->GetStrength())
        this->SetAlive(false);
    else
        other->SetAlive(false);
}

void Animal::draw(World* world)
{
    mvwprintw(world->winM->playWin->window, this->y, this->x, "%c", this->character);
}

Organism* Animal::Clone()
{
    return new Animal(this->strength, this->initiative, this->x, this->y, this->character);
}

// Reproduce of the animal
void Animal::reproduce(World* world, Organism* other)
{
    const int directions[8][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}, {-1,-1}, {-1,1}, {1,-1}, {1,1}};
    for (int i = 0; i < 8; i++)
    {
        int x = this->x + directions[i][0];
        int y = this->y + directions[i][1];
        if((world->isColliding(x, y) == nullptr||world->isColliding(x, y)->GetStrength() < this->GetStrength()) && x > 0 && x < world->winM->playWin->width && y > 0 && y < world->winM->playWin->height)
        {
            Organism* clone = Clone();
            clone->SetX(x);
            clone->SetY(y);
            world->organisms.push_back(clone);
            return;
        }
    }
    
}

Animal::~Animal()
{
    // destruktor
}