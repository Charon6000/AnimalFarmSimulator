#pragma once

#include "Animal.h"
#include "Organism.h"

class World;

class Antelope : public Animal
{
public:
    Antelope(int x, int y);
    void dodgeAttack(World* world);
    void action(World* world) override;
protected:
    Organism* Clone() override;
};