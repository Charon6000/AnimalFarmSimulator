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
#include "Guarana.h"
#include "Blueberry.h"
#include "Hogweed.h"
#include "Human.h"
#include "MoveDirectionEnum.h"

using namespace std;

int main(int argc, char* argv[])
{
    srand(time(NULL));
    World* world;
    WinManager* winM;
    // Jeżeli podano plik json to wczytujemy z jsona
    if(argc > 1)
    {
        world = new World(argv[1]);
        winM = world->winM;
    }
    else // jesli nie to tworzymy nowy swiat i dodajemy 10 losowych organizmow
    {
        winM = new WinManager(40, 160);
        world = new World(winM);
    }

    bool isRunning = true;
    while (isRunning)
    {
        //Clear windows
        werase(winM->infoWin->window);
        werase(winM->playWin->window);

        //--------Draw segment--------
        world->drawWorld();

        //Refresh windows
        wrefresh(winM->infoWin->window);
        wrefresh(winM->playWin->window);
        
        // --------Input segment--------
        char input = getch();
        world->InputManagement(input, isRunning);
    }
    delete world;
    return 0;
}