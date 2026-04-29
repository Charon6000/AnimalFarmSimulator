#include "Wolf.h"

Wolf::Wolf(int x, int y) : Animal(9, 5, x, y, 'W')
{
}

Wolf::Wolf(const json& j) : Animal(j)
{
}