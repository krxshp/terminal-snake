#ifndef FOOD_H
#define FOOD_H


#include <cstdlib>
#include <time.h>

#include "GameMechs.h"
#include "objPos.h"
#include "objPosArrayList.h"

using namespace std;

class Food
{
    private:
    objPosArrayList* foodBucket;
    int foodCount;
    GameMechs* gameRef; 

    public:
    Food(GameMechs* ref, int bucketSize);
    ~Food();

    objPosArrayList* getFoodList() const;
    void generateFood(objPosArrayList* blockOffList);

    void generateOneFood(objPosArrayList* blockOffList);
};

#endif