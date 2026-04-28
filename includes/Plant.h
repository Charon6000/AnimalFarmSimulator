#pragma once

#include "Organism.h"
class World;

class Plant: public Organism
{
public:
    Plant(int strength, int initiative, int x, int y, char character = 'P');
    void action() override;
    void collision(Organism* other) override;
    void draw(World* world) override;
    ~Plant() override;
};