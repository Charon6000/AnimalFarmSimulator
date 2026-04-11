#pragma once
#include <string.h>
#include <iostream>

using namespace std;

class Object{
    private:
    int x, y;
    string name;

    public:
    Object(string name);

    int GetX();
    int GetY();
};