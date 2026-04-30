#include "Antelope.h"
#include <stdlib.h>
#include "World.h"
#include "Organism.h"
#include "WIN.h"
#include "WinManager.h"

Antelope::Antelope(int x, int y) : Animal(4, 4, x, y, 'A')
{
}
Antelope::Antelope(const json& j) : Animal(j)
{
}

void Antelope::action(World* world)
{
    move(world, 2);
}

void Antelope::dodgeAttack(World* world)
{
    if(rand() % 2 == 0) // 50% chance to dodge
    {
        world->raports.push_back("Uciec. A");
        const int directions[8][2] = {{0,2}, {0,-2}, {2,0}, {-2,0}, {-2,-2}, {-2,2}, {2,-2}, {2,2}};
        for (int i = 0; i < 8; i++)
        {
            int x = this->x + directions[i][0];
            int y = this->y + directions[i][1];
            if((world->isColliding(x, y) == nullptr||world->isColliding(x, y)->GetStrength() < this->GetStrength()) && x > 0 && x < world->winM->playWin->width && y > 0 && y < world->winM->playWin->height)
            {
                this->SetX(x);
                this->SetY(y);
                return;
            }
        }
    }
    this->Kill(world); // If antelope fails to dodge, it dies
}

Organism* Antelope::Clone()
{
    return new Antelope(this->x, this->y);
}