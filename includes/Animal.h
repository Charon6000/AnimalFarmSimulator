#pragma once
#include "Organism.h"
class World;

class Animal: public Organism
{
public:
    Animal(int strength, int initiative, int x, int y, char character = 'A');
    void action(World* world) override;
    void collision(Organism* other) override;
    void draw(World* world) override;
    ~Animal() override;
protected:
    Organism* Clone() override;
    void move(World* world,int range = 1);
};