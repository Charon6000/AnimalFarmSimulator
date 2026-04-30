#include "Blueberry.h"
#include "Plant.h"
#include "World.h"
#include "Animal.h"
#include "Organism.h"
#include "Human.h"

Blueberry::Blueberry(int x, int y)
: Plant(99, x, y, 'B')
{
}

Blueberry::Blueberry(const json& j) : Plant(j)
{
}

Organism* Blueberry::Clone()
{
    return new Blueberry(this->x, this->y);
}

void Blueberry::collision(Organism* other, World* world)
{
    world->raports.push_back("Kol. " + std::string(1,this->GetCharacter())+" " + std::string(1, other->GetCharacter()));
    if(!GetAlive() || !other || !other->GetAlive())
        return;

    switch (other->GetCharacter())
    {
    case 'A': // Antelope
    case 'F': // Fox
    case 'T': // Turtle
    case 'W': // Wolf
    case 'S': // Sheep
        other->Kill(world); // Blueberry kills the animal after being eaten
        this->Kill(world); // Blueberry dies after being eaten
        break;
    case 'C': // Human
        if(((Human*)other)->isSpecialActive())
            break;
        else
        {
            other->Kill(world); // Blueberry kills the human after being eaten
            this->Kill(world); // Blueberry dies after being eaten
        }
        break;
    default:
        if (other->GetStrength() < this->GetStrength())
            other->Kill(world);
        else
            this->Kill(world);
        break;
    }
}