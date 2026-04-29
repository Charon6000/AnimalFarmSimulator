#include "Animal.h"
#include "World.h"

#include "ncurses.h"
#include <stdlib.h>

#include "Organism.h"
#include "WinManager.h"
#include "WIN.h"
#include "Antelope.h"
#include "Turtle.h"
#include "Human.h"

// Zwykły konstrultor Zwierzecia
Animal::Animal(int strength, int initiative, int x, int y, char character)
    : Organism(strength, initiative, x, y, character) {}

// Konstruktor zwierzecie z jsona
Animal::Animal(const json& j) : Organism(j) {}

// Action of the animal each turn
void Animal::action(World* world)
{
    exX = this->x;
    exY = this->y;
    this->age++;
    move(world);
}

//odpowiedz na kolizje zwierzecia
void Animal::collision(Organism* other, World* world)
{
    if(!GetAlive() || !other || !other->GetAlive())
        return;

    if(other->GetCharacter() == this->GetCharacter())
    {
        reproduce(world, other);
        return;
    }

    switch (other->GetCharacter())
    {
    case 'A': // Antelope
        if (other->GetStrength() < this->GetStrength())
        {
            ((Antelope*)other)->dodgeAttack(world);
            if (!other->GetAlive())
                other->SetAlive(false);
        }
        else
            this->SetAlive(false);
        break;
    case 'T': // Turtle
        if (other->GetStrength() < this->GetStrength())
        {
            if (!((Turtle*)other)->dodgedAttack(this))
                other->SetAlive(false);
            else
            {
                this->SetX(this->exX); // Move back to previous position
                this->SetY(this->exY);
            }

        }
        else
            this->SetAlive(false);
        break;
    case 'F': // Fox
        if (other->GetStrength() < this->GetStrength())
        {
            other->SetAlive(false);
        }
        else
            this->SetAlive(false);
        break;   
    case 'R': // Guarana
        this->SetStrength(this->GetStrength() + 3); // Increase strength by 3 for Animal
        break;
    case 'B': // Blueberry
        other->SetAlive(false); // Blueberry dies after being eaten
        this->SetAlive(false); // Animal dies after eating Blueberry
        break;
    case 'C': // Human
            if(((Human*)other)->isSpecialActive())
                break;

            if (other->GetStrength() < this->GetStrength())
            {
                other->SetAlive(false);
            }
            else 
                this->SetAlive(false);
        break;
    default:
        if (other->GetStrength() < this->GetStrength())
        {
            other->SetAlive(false);
        }
        else
            this->SetAlive(false);
        break;
    }
}

// Rysowanie zwierzecia
void Animal::draw(World* world) 
{
    wattron(world->winM->playWin->window, COLOR_PAIR(world->winM->animalColor));
    mvwprintw(world->winM->playWin->window, this->y, this->x, "%c", this->character);
}

Animal::~Animal()
{
    // destruktor
}

//Klonowanie zwierzecia
Organism* Animal::Clone()
{
    return new Animal(this->strength, this->initiative, this->x, this->y, this->character);
}

// Movement logic of animal
void Animal::move(World* world, int range)
{
    int x = rand() % (3*range) - (1*range); // losowy ruch w osi x
    int y = rand() % (3*range) - (1*range); // losowy ruch w osi y

    if(this->x + x>0 && this->x + x < world->winM->playWin->width)
        this->x += x;

    if(this->y + y >0 && this->y + y < world->winM->playWin->height)
        this->y += y;
}

// Reproduce of the animal
void Animal::reproduce(World* world, Organism* other)
{
    const int directions[8][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}, {-1,-1}, {-1,1}, {1,-1}, {1,1}};
    for (int i = 0; i < 8; i++)
    {
        int x = this->x + directions[i][0];
        int y = this->y + directions[i][1];
        if((world->isColliding(x, y) == nullptr||world->isColliding(x, y)->GetStrength() < this->GetStrength()) && x > 0 && x < world->winM->playWin->width && y > 0 && y < world->winM->playWin->height)
        {
            Organism* clone = Clone();
            clone->SetX(x);
            clone->SetY(y);
            world->organisms.push_back(clone);
            return;
        }
    }
    
}