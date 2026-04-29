#include "Animal.h"
#include "MoveDirectionEnum.h"
class World;
class Organism;

class Human : public Animal
{
public:
    MoveDirectionEnum moveDirection;
    Human(int strength, int initiative, int x, int y);
    void action(World* world) override;
    void collision(Organism* other, World* world) override;
    ~Human() override;
protected:
    Organism* Clone() override;
};