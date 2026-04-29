#pragma once

#include "Plant.h"
#include "Organism.h"

class Grass : public Plant
{
public:
    Grass(int x, int y, char character = 'G');
    Grass(const json& j);
protected:
    Organism* Clone() override;
};