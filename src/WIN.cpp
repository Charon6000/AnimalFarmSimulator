#include "WIN.h"
#include "WinManager.h"
#include "ncurses.h"

WIN::WIN(WinManager* parent, int x, int y, int height, int width)
{
    this->height = height;
    this->width = width;
    this->x = x;
    this->y = y;

    this->color = 2;

    this->window = subwin(parent->mainWin, height, width, y, x);

    nodelay(this->window, TRUE);
    werase(this->window);
    wrefresh(parent->mainWin);
}

WIN::~WIN()
{
    delwin(this->window);
}