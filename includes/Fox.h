#pragma once

#include "Animal.h"
class World;
class Organism;

class Fox : public Animal
{
public:
    Fox(int x, int y);
    void action(World* world) override;
    
protected:
    Organism* Clone() override;
};