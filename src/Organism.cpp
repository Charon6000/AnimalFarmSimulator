#include "Organism.h"
#include "WinManager.h"
#include "World.h"
#include "WIN.h"
#include "ncurses.h"

Organism::Organism(int strength, int initiative, int x, int y, char character)
{
    this->strength = strength;
    this->initiative = initiative;
    this->age = 0;
    this->x = x;
    this->y = y;
    this->character = character;
}

Organism::~Organism()
{
    // destruktor
    delete this;
}