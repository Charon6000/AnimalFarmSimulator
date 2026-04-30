#pragma once

#include "nlohmann/json.hpp"
using json = nlohmann::json;

class World;
class WinManager;

class Organism
{
public:
    Organism(int strength, int initiative, int x, int y, char character  = '?');
    Organism(const json& j);
    virtual void action(World* world) = 0;
    virtual void collision(Organism* other, World* world) = 0;
    virtual void draw(World* world) = 0;
    virtual Organism* Clone() = 0;
    virtual ~Organism();

    // Getters for organism 
    int GetStrength() const;
    int GetInitiative() const;
    int GetAge() const;
    int GetX() const;
    int GetY() const;
    char GetCharacter() const;
    bool GetAlive() const;

    // Setters for organism 
    int SetStrength(int strength);
    int SetInitiative(int initiative);
    int SetAge(int age);
    int SetX(int x);
    int SetY(int y);
    int SetAlive(bool alive);
    
    void Kill(World* world);
    json toJson() const;

protected:
    int strength;
    int initiative;
    int age;
    int x, y;
    char character;
    bool alive = true;
};