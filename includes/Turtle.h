#pragma once

#include "Animal.h"
class World;
class Organism;

class Turtle : public Animal
{
public:
    Turtle(int x, int y);
    Turtle(const json& j);
    bool dodgedAttack(Organism* attacker);
    void action(World* world) override;
protected:
    Organism* Clone() override;
};