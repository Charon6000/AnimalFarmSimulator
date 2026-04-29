#pragma once

#include "Plant.h"
#include "Organism.h"

class Hogweed : public Plant
{
public:
    Hogweed(int x, int y);
    Hogweed(const json& j);
    void action(World* world) override;
    void collision(Organism* other, World* world) override;
protected:
    Organism* Clone() override;
};