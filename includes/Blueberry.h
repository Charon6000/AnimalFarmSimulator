#pragma once

#include "Plant.h"
#include "Organism.h"

class Wordl;

class Blueberry : public Plant
{
public:
    Blueberry(int x, int y);
    Blueberry(const json& j);
    void collision(Organism* other, World* world) override;
protected:
    Organism* Clone() override;
};