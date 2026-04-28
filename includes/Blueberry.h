#pragma once

#include "Plant.h"
#include "Organism.h"

class Wordl;

class Blueberry : public Plant
{
public:
    Blueberry(int x, int y);
    void collision(Organism* other, World* world) override;
protected:
    Organism* Clone() override;
};