#include "Guarana.h"
#include "World.h"
#include "Organism.h"
#include "Human.h"

Guarana::Guarana(int x, int y)
: Plant(0, x, y, 'R')
{
}

Guarana::Guarana(const json& j) : Plant(j)
{
}

Organism* Guarana::Clone()
{
    return new Guarana(this->x, this->y);
}

void Guarana::collision(Organism* other, World* world)
{
    if(!GetAlive() || !other || !other->GetAlive())
        return;

    switch (other->GetCharacter())
    {
    case 'A': // Antelope
    case 'F': // Fox
    case 'T': // Turtle
    case 'W': // Wolf
    case 'S': // Sheep
        other->SetStrength(other->GetStrength() + 3); // Increase strength by 3 for the animal
        this->SetAlive(false); // Guarana dies after being eaten
        break;
    case 'C': // Human
        if(((Human*)other)->isSpecialActive())
            break;
        else
        {
            other->SetAlive(false); // Guarana kills the human after being eaten
            this->SetAlive(false); // Guarana dies after being eaten
        }
        break;
    default:
        if (other->GetStrength() < this->GetStrength())
            other->SetAlive(false);
        else
            this->SetAlive(false);
        break;
    }
}