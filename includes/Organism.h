#pragma once

class World;
class WinManager;

class Organism
{
public:
    Organism(int strength, int initiative, int x, int y, char character  = '?');
    virtual void action(World* world) = 0;
    virtual void collision(Organism* other) = 0;
    virtual void draw(World* world) = 0;
    virtual Organism* Clone() = 0;
    virtual ~Organism();

protected   :
    int strength;
    int initiative;
    int age;
    int x, y;
    char character;
};