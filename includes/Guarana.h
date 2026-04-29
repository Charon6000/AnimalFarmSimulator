#pragma once

#include "Plant.h"
#include "Organism.h"

class World;

class Guarana : public Plant
{
public:
    Guarana(int x, int y);
    Guarana(const json& j);
    void collision(Organism* other, World* world) override;
protected:
    Organism* Clone() override;
};