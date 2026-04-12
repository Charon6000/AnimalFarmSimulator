#pragma once

#include "ncurses.h"

class WinManager;

class WIN {
public:
    WINDOW* window;
    int x, y, width, height, color;

    WIN(WinManager* parent, int x, int y, int height, int width);
    ~WIN();
};