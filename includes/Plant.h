#pragma once

#include "Organism.h"
class World;

class Plant: public Organism
{
public:
    Plant(int strength, int x, int y, char character = 'P');
    Plant(const json& j);
    void action(World* world) override;
    void collision(Organism* other, World* world) override;
    void draw(World* world) override;
    ~Plant() override;
protected:
    Organism* Clone() override;
    int spreadChance = 30; // Procent chance to spread each turn
    void spread(World* world);
};