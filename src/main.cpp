#include "ncurses.h"
#include <iostream>
#include <stdio.h>

#include "WinManager.h"
#include "WIN.h"

using namespace std;

int main()
{
    WinManager* winM = new WinManager(40, 160);
    while (1)
    {
        werase(winM->infoWin->window);
        werase(winM->playWin->window);
        mvwprintw(winM->infoWin->window, 1, 1, "Hubert Witkowski!");
        mvwprintw(winM->playWin->window, 1, 1, "Hubert Witkowski!");
        wrefresh(winM->infoWin->window);
        wrefresh(winM->playWin->window);
    }
    return 0;
}