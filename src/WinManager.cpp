#include "WinManager.h"
#include "WIN.h"
#include <cstdlib>

WinManager::WinManager(int height, int width): height(height), width(width)
{
    setMainWindow();

    infoWin = new WIN(this, 0, 0 , height/8, width);
    wbkgd(infoWin->window, COLOR_PAIR(infoColor));

    playWin = new WIN(this, 0, height/8 , 7*height/8, width);
    wbkgd(playWin->window, COLOR_PAIR(playColor));

}

WinManager::WinManager(const json& j)
{
    this->height = j.at("height").get<int>();
    this->width = j.at("width").get<int>();

    setMainWindow();

    infoWin = new WIN(this, 0, 0 , height/8, width);
    wbkgd(infoWin->window, COLOR_PAIR(infoColor));

    playWin = new WIN(this, 0, height/8 , 7*height/8, width);
    wbkgd(playWin->window, COLOR_PAIR(playColor));
}

void WinManager::setMainWindow()
{
    //checking inicialization of the window (ncurses)
    if (!(this->mainWin = initscr()))
    {
        //showing error
        fprintf(stderr, "Error while initializing ncurses!");
        exit(1);
    }

    start_color();// turns on the colors in terminal

    //define ncurses colors
    init_pair(this->mainColor, COLOR_WHITE, COLOR_BLACK);
    init_pair(this->infoColor, COLOR_BLUE, COLOR_WHITE);
    init_pair(this->playColor, COLOR_GREEN, COLOR_WHITE);
    init_pair(this->animalColor, COLOR_GREEN, COLOR_WHITE);
    init_pair(this->plantColor, COLOR_RED, COLOR_WHITE);
    init_pair(this->humanColor, COLOR_YELLOW, COLOR_WHITE);

    //makes input invisible
    noecho();

    //makes cursor invisible
    curs_set(0);
}

json WinManager::toJson() const
{
    return {
        {"height", height},
        {"width", width}
    };
}

WinManager::~WinManager()
{
    delwin(infoWin->window);
    delwin(playWin->window);
    endwin();
}