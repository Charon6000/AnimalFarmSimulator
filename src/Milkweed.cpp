#include "Milkweed.h"

Milkweed::Milkweed(int x, int y, char character)
: Plant(0, x, y, character)
{
}

void Milkweed::action(World* world)
{
    Plant::action(world);
    spread(world);
    spread(world);
}

Organism* Milkweed::Clone()
{
    return new Milkweed(this->x, this->y, this->character);
}