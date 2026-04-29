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

int main()
{
    srand(time(NULL));
    // WinManager* winM = new WinManager(40, 160);
    World* world = new World("config.json");
    WinManager* winM = world->winM;
    // world->organisms.push_back((Organism*)new Wolf(60, 10));
    // world->organisms.push_back((Organism*)new Wolf(60, 11));
    // world->organisms.push_back((Organism*)new Wolf(61, 10));
    // world->organisms.push_back((Organism*)new Blueberry(62, 10));
    // world->organisms.push_back((Organism*)new Milkweed(62, 12));
    // world->organisms.push_back((Organism*)new Human(63, 10));

    bool isRunning = true;
    while (isRunning)
    {
        //Clear windows
        werase(winM->infoWin->window);
        werase(winM->playWin->window);

        //--------Draw segment--------
        mvwprintw(winM->infoWin->window, 1, 1, "Hubert Witkowski 207985");

        world->drawWorld();

        //Refresh windows
        wrefresh(winM->infoWin->window);
        wrefresh(winM->playWin->window);
        
        // --------Input segment--------
        switch(getch())
        {
            case MoveDirectionEnum::UP:
                world->setHumanMoveDirection(MoveDirectionEnum::UP);
                break;
            case MoveDirectionEnum::DOWN:
                world->setHumanMoveDirection(MoveDirectionEnum::DOWN);
                break;
            case MoveDirectionEnum::LEFT:
                world->setHumanMoveDirection(MoveDirectionEnum::LEFT);
                break;
            case MoveDirectionEnum::RIGHT:
                world->setHumanMoveDirection(MoveDirectionEnum::RIGHT);
                break;
            case MoveDirectionEnum::SPECIAL:
                world->setHumanMoveDirection(MoveDirectionEnum::SPECIAL);
                break;
            case MoveDirectionEnum::EXIT:
                endwin();
                isRunning = false;
                break;
            case MoveDirectionEnum::NEXT:
                world->nextTurn();
                break;
            case MoveDirectionEnum::SAVE:
                world->saveToFile("config.json");
                break;
        }
    }
    delete world;
    return 0;
}