#include "Human.h"
#include "World.h"
#include "MoveDirectionEnum.h"
#include "Organism.h"
#include "WinManager.h"
#include "WIN.h"
#include <stdlib.h>


Human::Human(int x, int y)
    : Animal(5, 4, x, y, 'C')
{
    this->moveDirection = NONE;
}

Human::Human(const json& j) : Animal(j)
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
    
    specialTurns--;

    if(isSpecialActive())
        world->raports.push_back("Um. Cz. ON");
    else
        world->raports.push_back("Um. Cz. OFF");
}

void Human::collision(Organism* other, World* world)
{
    world->raports.push_back("Kol. " + std::string(1,this->GetCharacter())+" " + std::string(1, other->GetCharacter()));
    if (!GetAlive() || !other || !other->GetAlive())
        return;

    if(other->GetStrength() < this->GetStrength())
    {
        other->Kill(world);
    }
    else if (isSpecialActive())
    {
        int x = (rand() % 3) - 1; // losowy ruch w osi x (-1, 0, 1)
        int y = (rand() % 3) - 1; // losowy ruch w osi y (-1, 0, 1)
        if(this->x + x>0 && this->x + x < world->winM->playWin->width)
            this->x += x;

        if(this->y + y >0 && this->y + y < world->winM->playWin->height)
            this->y += y;
    }
    else
    {
        this->Kill(world);
    }
}

Organism* Human::Clone()
{
    return new Human(this->x, this->y);
}

int Human::getSpecial()
{
    return specialTurns;
}

// Drawing the plant on the world
void Human::draw(World* world)
{
    wattron(world->winM->playWin->window, COLOR_PAIR(world->winM->humanColor));
    mvwprintw(world->winM->playWin->window, this->y, this->x, "%c", this->character);
}

void Human::setSpecial()
{
    if(specialTurns <= -5)
        specialTurns = 5;
}

bool Human::isSpecialActive()
{
    return specialTurns > 0;
}

Human::~Human()
{
}