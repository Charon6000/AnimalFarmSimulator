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

void Animal::action(World* world)
{
    // Implementacja ruchu zwierzęcia
    move(world);
}

void Animal::move(World* world, int range)
{
    // Implementacja logiki ruchu zwierzęcia
    int x = rand() % (3*range) - (1*range); // losowy ruch w osi x
    int y = rand() % (3*range) - (1*range); // losowy ruch w osi y

    if(this->x + x>0 && this->x + x < world->winM->playWin->width)
        this->x += x;

    if(this->y + y >0 && this->y + y < world->winM->playWin->height)
        this->y += y;
}

void Animal::collision(Organism* other)
{
    if(!GetAlive())
        return;

    if (!other || !other->GetAlive())
        return;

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

Animal::~Animal()
{
    // destruktor
}