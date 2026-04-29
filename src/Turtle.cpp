#include "Turtle.h"
#include "World.h"
#include "Organism.h"
#include <stdlib.h>

Turtle::Turtle(int x, int y) : Animal(2, 1, x, y, 'T')
{
}

Turtle::Turtle(const json& j) : Animal(j)
{
}

void Turtle::action(World* world)
{
    if (rand() % 4 == 0) // 25% move chance
    {
        Animal::action(world);
    }
}

// Turtle dodges attack if attacker's strength is less than 5
bool Turtle::dodgedAttack(Organism* attacker)
{
    if(attacker->GetStrength() < 5)
        return true; 

    return false;
}

Organism* Turtle::Clone()
{
    return new Turtle(this->x, this->y);
}