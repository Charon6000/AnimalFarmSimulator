#pragma once

class World;
class WinManager;

class Organism
{
public:
    Organism(int strength, int initiative, int x, int y, char character  = '?');
    virtual void action() = 0;
    virtual void collision(Organism* other) = 0;
    void draw(World* world);
    virtual ~Organism();

private:
    int strength;
    int initiative;
    int age;
    int x, y;
    char character;
};