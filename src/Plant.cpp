#include "Plant.h"
#include "World.h"
#include "Organism.h"
#include "WIN.h"
#include "WinManager.h"
#include "ncurses.h"

// constructor of the Plant class
Plant::Plant(int strength, int initiative, int x, int y, char character) 
: Organism(strength, initiative, x, y, character)
{
}

// Plant action every turn
void Plant::action()
{
}

// Plant collision with another organism
void Plant::collision(Organism* other)
{
}

// Drawing the plant on the world
void Plant::draw(World* world)
{
    mvwprintw(world->winM->playWin->window, this->y, this->x, "%c", this->character);
}

Plant::~Plant()
{
    // destruktor
    delete this;
}