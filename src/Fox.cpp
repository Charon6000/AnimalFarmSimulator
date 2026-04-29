#include "Fox.h"
#include "Animal.h"
#include "Organism.h"
#include "World.h"
#include "WIN.h"
#include "WinManager.h"
#include <stdlib.h>
#include <vector>
#include <algorithm>

Fox::Fox(int x, int y) : Animal(3, 7, x, y, 'F')
{
}

Fox::Fox(const json& j) : Animal(j)
{
}

void Fox::action(World* world)
{
    const int directions[8][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}, {-1,-1}, {-1,1}, {1,-1}, {1,1}};
    std::vector<int> possibleMoves = {0,1,2,3,4,5,6,7};
    std::random_shuffle(possibleMoves.begin(), possibleMoves.end()); // Shuffle directions to ensure random movement

    for (int i : possibleMoves)
    {
        int x = this->x + directions[i][0];
        int y = this->y + directions[i][1];
        if((world->isColliding(x, y) == nullptr||world->isColliding(x, y)->GetStrength() <= this->GetStrength()) && x > 0 && x < world->winM->playWin->width && y > 0 && y < world->winM->playWin->height)
        {
            this->SetX(x);
            this->SetY(y);
            return;
        }
    }

    Animal::action(world); // If no valid move, perform normal action
}

Organism* Fox::Clone()
{
    return new Fox(this->x, this->y);
}