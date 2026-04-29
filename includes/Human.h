#include "Animal.h"
#include "MoveDirectionEnum.h"
class World;
class Organism;

class Human : public Animal
{
public:
    MoveDirectionEnum moveDirection;
    Human(int x, int y);
    Human(const json& j);
    void action(World* world) override;
    void collision(Organism* other, World* world) override;
    void draw(World* world) override;
    ~Human() override;
    
    bool isSpecialActive();
    void setSpecial();
    int getSpecial();
protected:
    int specialTurns = 0;
    Organism* Clone() override;
};