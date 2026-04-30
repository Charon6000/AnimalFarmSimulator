#include "ncurses.h"
#include <iostream>
#include <stdio.h>

#include "WinManager.h"
#include "World.h"
#include "WIN.h"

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
    
    //petla gry
    while (isRunning)
    {
        //Czyszczenie okien przed rysowaniem
        werase(winM->infoWin->window);
        werase(winM->playWin->window);
        werase(winM->raportWin->window);

        // Rysowanie świata
        world->drawWorld();

        //Odświeżanie okien
        wrefresh(winM->infoWin->window);
        wrefresh(winM->playWin->window);
        wrefresh(winM->raportWin->window);
        
        // Sczytywanie inputów
        char input = getch();
        world->InputManagement(input, isRunning);
    }

    // Zwalnianie pamięci
    delete world;

    return 0;
}