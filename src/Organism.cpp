#include "Organism.h"
#include "ncurses.h"
#include "nlohmann/json.hpp"
#include "World.h"
using json = nlohmann::json;

// Zwykły konstrutor organizmu
Organism::Organism(int strength, int initiative, int x, int y, char character)
{
    this->strength = strength;
    this->initiative = initiative;
    this->age = 0;
    this->x = x;
    this->y = y;
    this->character = character;
}

// Konstruktor Organizmu z jsona
Organism::Organism(const json& j)
{
    this->strength = j.at("strength").get<int>();
    this->initiative = j.at("initiative").get<int>();
    this->age = j.at("age").get<int>();
    this->x = j.at("x").get<int>();
    this->y = j.at("y").get<int>();
    this->character = j.at("character").get<char>();
    this->alive = j.at("alive").get<bool>();
}

Organism::~Organism()
{
    //destruktor
}

// Gettery dla organizmu
int Organism::GetStrength() const
{
    return strength;
}

int Organism::GetInitiative() const
{
    return initiative;
}

int Organism::GetAge() const
{
    return age;
}

int Organism::GetX() const
{
    return x;
}

int Organism::GetY() const
{
    return y;
}

char Organism::GetCharacter() const
{
    return character;
}

bool Organism::GetAlive() const
{
    return alive;
}

// Settery dla organizmu

int Organism::SetStrength(int strength)
{
    this->strength = strength;
    return this->strength;
}

int Organism::SetInitiative(int initiative)
{
    this->initiative = initiative;
    return this->initiative;
}

int Organism::SetAge(int age)
{
    this->age = age;
    return this->age;
}

int Organism::SetX(int x)
{
    this->x = x;
    return this->x;
}

int Organism::SetY(int y)
{
    this->y = y;
    return this->y;
}

int Organism::SetAlive(bool alive)
{
    this->alive = alive;
    return this->alive;
}

void Organism::Kill(World* world)
{
    world->raports.push_back("Zab. " + std::string(1,this->GetCharacter()));
    this->SetAlive(false);
}

json Organism::toJson() const
{
    return {
        {"strength", strength},
        {"initiative", initiative},
        {"age", age},
        {"x", x},
        {"y", y},
        {"character", character},
        {"alive", alive}
    };
}