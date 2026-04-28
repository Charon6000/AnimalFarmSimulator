#include "ncurses.h"
#include <iostream>
#include <stdio.h>

#include "WinManager.h"
#include "WIN.h"
#include "World.h"
#include "Organism.h"
#include "Plant.h"

using namespace std;

int main()
{
    WinManager* winM = new WinManager(40, 160);
    World* world = new World(winM);
    world->organisms.push_back((Organism*)new Plant(0, 0, 10, 10));
    world->organisms.push_back((Organism*)new Plant(0, 0, 30, 10));

    while (1)
    {
        //Clear windows
        werase(winM->infoWin->window);
        werase(winM->playWin->window);

        //--------Draw segment--------
        mvwprintw(winM->infoWin->window, 1, 1, "Hubert Witkowski!");

        world->drawWorld();

        //Refresh windows
        wrefresh(winM->infoWin->window);
        wrefresh(winM->playWin->window);
        
        // --------Input segment--------
        if(getch() == 'q')
        {
            endwin();
            break;
        }
    }
    return 0;
}