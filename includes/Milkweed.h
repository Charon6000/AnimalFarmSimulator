#pragma once

#include "Plant.h"
#include "Organism.h"

class Milkweed : public Plant
{
public:
    Milkweed(int x, int y, char character = 'M');
    void action(World* world) override;
protected:
    Organism* Clone() override;
};