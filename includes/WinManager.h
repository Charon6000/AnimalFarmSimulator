#pragma once

#include "ncurses.h"

class WIN;

class WinManager{
    public:
    WINDOW* mainWin;
    int height, width;  
    WIN* infoWin;
    WIN* playWin;
    const int mainColor = 1, infoColor = 2, playColor = 3, animalColor = 4, plantColor = 5, humanColor = 6;
    void setMainWindow();
    
    WinManager(int height, int width);
    ~WinManager();
};