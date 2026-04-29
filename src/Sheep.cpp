#include "Sheep.h"

Sheep::Sheep(int x, int y) : Animal(4, 4, x, y, 'S')
{
}

Sheep::Sheep(const json& j) : Animal(j)
{
}

Organism* Sheep::Clone()
{
    return new Sheep(this->x, this->y);
}