#pragma once

#include "ncurses.h"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

class WIN;

class WinManager{
    public:
    WINDOW* mainWin;
    int height, width;  
    WIN *infoWin, *playWin, *raportWin;
    const int mainColor = 1, infoColor = 2, playColor = 3, animalColor = 4, plantColor = 5, humanColor = 6, raportColor=7;
    void setMainWindow();
    void setSideWindows();
    json toJson() const;
    
    WinManager(int height, int width);
    WinManager(const json& j);
    ~WinManager();
};