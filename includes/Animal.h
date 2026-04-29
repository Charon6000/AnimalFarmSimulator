#pragma once
#include "Organism.h"
class World;

class Animal: public Organism
{
public:
    Animal(int strength, int initiative, int x, int y, char character = 'Z');
    Animal(const json& j);
    void action(World* world) override;
    void collision(Organism* other, World* world) override;
    void draw(World* world) override;
    ~Animal() override;

    int exX, exY; // Previous position of the animal
protected:
    Organism* Clone() override;
    void move(World* world,int range = 1);
    void reproduce(World* world, Organism* other);
};