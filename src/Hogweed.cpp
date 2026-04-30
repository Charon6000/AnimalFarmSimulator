#include "Hogweed.h"
#include "World.h"
#include "Organism.h"
#include "Plant.h"
#include "Human.h"

Hogweed::Hogweed(int x, int y)
: Plant(10, x, y, 'H')
{
}

Hogweed::Hogweed(const json& j) : Plant(j)
{
}

void Hogweed::action(World* world)
{
    Plant::action(world);
    const int directions[8][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}, {-1,-1}, {-1,1}, {1,-1}, {1,1}};
    for (int i = 0; i < 8; i++)
    {
        int x = this->x + directions[i][0];
        int y = this->y + directions[i][1];
        Organism* collidingOrg = world->isColliding(x, y);
        if(collidingOrg != nullptr )
        {
            switch (collidingOrg->GetCharacter())
            {
            case 'A': // Antelope
            case 'F': // Fox
            case 'T': // Turtle
            case 'W': // Wolf
            case 'S': // Sheep
                collidingOrg->Kill(world); // Hogweed kills the animal
                break;
            case 'C': // Human
                if(((Human*)collidingOrg)->isSpecialActive())
                    break;
                else
                {
                    collidingOrg->Kill(world); // Guarana kills the human after being eaten
                    this->Kill(world); // Guarana dies after being eaten
                }
                break;
            default:
                break;
            }
        }
    }
}

Organism* Hogweed::Clone()
{
    return new Hogweed(this->x, this->y);
}

void Hogweed::collision(Organism* other, World* world)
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
        other->Kill(world); // Hogweed kills the animal after being eaten
        this->Kill(world); // Hogweed dies after being eaten
        break;
    case 'C': // Human
        break;
    default:
        if (other->GetStrength() < this->GetStrength())
            other->Kill(world);
        else
            this->Kill(world);
        break;
    }
}