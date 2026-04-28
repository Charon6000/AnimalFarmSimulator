#include "Grass.h"
#include "Plant.h"

Grass::Grass(int x, int y, char character)
: Plant(0, x, y, character)
{
}

Organism* Grass::Clone()
{
    return new Grass(this->x, this->y, this->character);
}