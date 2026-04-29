#include "Human.h"
#include "World.h"
#include "MoveDirectionEnum.h"
#include "Organism.h"
#include "WinManager.h"
#include "WIN.h"
#include <stdlib.h>


Human::Human(int strength, int initiative, int x, int y)
    : Animal(strength, initiative, x, y, 'C')
{
    this->moveDirection = NONE;
}

void Human::action(World* world)
{
    exX = this->x;
    exY = this->y;

    switch (moveDirection)
    {
    case UP:
        if (this->y > 0)
            this->y -= 1;
        break;
    case DOWN:
        if (this->y < world->winM->playWin->height - 1)
            this->y += 1;
        break;
    case LEFT:
        if (this->x > 0)
            this->x -= 1;
        break;
    case RIGHT:
        if (this->x < world->winM->playWin->width - 1)
            this->x += 1;
        break;
    default:
        break;
    }
}

void Human::collision(Organism* other, World* world)
{
    if (!GetAlive() || !other || !other->GetAlive())
        return;

    if(other->GetStrength() < this->GetStrength())
    {
        other->SetAlive(false);
    }
    else
    {

        int x = (rand() % 3) - 1; // losowy ruch w osi x (-1, 0, 1)
        int y = (rand() % 3) - 1; // losowy ruch w osi y (-1, 0, 1)
        if(this->x + x>0 && this->x + x < world->winM->playWin->width)
            this->x += x;

        if(this->y + y >0 && this->y + y < world->winM->playWin->height)
            this->y += y;
    }
}

Organism* Human::Clone()
{
    return new Human(this->strength, this->initiative, this->x, this->y);
}

Human::~Human()
{
}