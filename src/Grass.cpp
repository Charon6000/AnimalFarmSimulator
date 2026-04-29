#include "Grass.h"
#include "Plant.h"

Grass::Grass(int x, int y, char character)
: Plant(0, x, y, character)
{
}

Grass::Grass(const json& j) : Plant(j)
{
}

Organism* Grass::Clone()
{
    return new Grass(this->x, this->y, this->character);
}