#include "ncurses.h"
#include <iostream>
#include <stdio.h>

#include "WinManager.h"
#include "WIN.h"
#include "World.h"
#include "Organism.h"
#include "Plant.h"
#include "Grass.h"
#include "Milkweed.h"
#include "Animal.h"
#include "Wolf.h"
#include "Sheep.h"
#include "Turtle.h"
#include "Antelope.h"
#include "Fox.h"

#define EXIT 'q'
#define NEXT 'n'

using namespace std;

int main()
{
    srand(time(NULL));
    WinManager* winM = new WinManager(40, 160);
    World* world = new World(winM);
    // world->organisms.push_back((Organism*)new Plant(0, 0, 10));
    // world->organisms.push_back((Organism*)new Grass(30, 0));
    // world->organisms.push_back((Organism*)new Milkweed(60, 10));
    world->organisms.push_back((Organism*)new Antelope(60, 10));
    world->organisms.push_back((Organism*)new Fox(60, 9));
    world->organisms.push_back((Organism*)new Antelope(60, 11));
    world->organisms.push_back((Organism*)new Wolf(60, 12));
    world->organisms.push_back((Organism*)new Wolf(60, 14));
    world->organisms.push_back((Organism*)new Wolf(60, 15));
    world->organisms.push_back((Organism*)new Wolf(60, 13));

    bool isRunning = true;
    while (isRunning)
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
        switch(getch())
        {
            case EXIT:
                endwin();
                isRunning = false;
                break;
            case NEXT:
                world->nextTurn();
                break;
        }
    }
    return 0;
}