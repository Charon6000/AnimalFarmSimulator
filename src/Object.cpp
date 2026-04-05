#include "Object.hpp"

Object::Object(string name)
{
    this->name = name;
    this->x = 0;
    this->y = 0;
}

int Object::GetX() { return this->x; }
int Object::GetY() { return this->y; }