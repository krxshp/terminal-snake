#include "Food.h"

Food::Food(GameMechs* ref, int bucketSize){

    gameRef = ref;
    foodCount = bucketSize;
    foodBucket = new objPosArrayList();
    srand(time(NULL));
}

Food::~Food(){
    delete foodBucket;
}

objPosArrayList* Food::getFoodList() const{
   
    return foodBucket;
}

// Geereates 3 new food objects and is used during initialization
void Food::generateFood(objPosArrayList* blockOffList){

    int boardX = gameRef->getBoardSizeX();
    int boardY = gameRef->getBoardSizeY();

    for (int i = 0; i < foodCount; i++)
    {
        int x, y, special;
        bool error; //Error checks whether valid x and y values are generated. 

        //error is used the condition of the while loop as long as error is true new number will be generated
        do{
            error = false; //Error is set to false and code evaluates if an error occurs.

            //Generates random number between board dimensions
            x = rand() % (boardX - 2) + 1;
            y = rand() % (boardY - 2) + 1;

            // Check snake position (body & head)
            for (int j = 0; j < blockOffList->getSize(); j++)
            {
                objPos bodySeg = blockOffList->getElement(j);

                if (bodySeg.pos->x == x && bodySeg.pos->y == y){
                    error = true;
                    break;
                }
            }

            // Check existing food location
            for (int j = 0; j < foodBucket->getSize() && !error; j++)
            {
                objPos existingFood = foodBucket->getElement(j);

                if (existingFood.pos->x == x && existingFood.pos->y == y)
                {
                    error = true;
                    break;
                }
            }
        } while (error);

        //This block of code determines the symbol and the type of food (special or defualt)
        special = (rand() % 10) + 1; //Generates a random number between 1 and 10

        //number generated corresponds to special type of food or defualt food
        if (special == 1)
        {
            objPos newFood(x, y, '@');
            foodBucket->insertHead(newFood);
        }
        else if (special == 5 || special == 6 || special == 7)
        {
            objPos newFood(x, y, '&');
            foodBucket->insertHead(newFood);
        }
        
        else
        {
            objPos newFood(x, y, '%');
            foodBucket->insertHead(newFood);
        }

    }
}  

//Genereates one food object and i used during the main program loop
void Food::generateOneFood(objPosArrayList* blockOffList){

    int boardX = gameRef->getBoardSizeX();
    int boardY = gameRef->getBoardSizeY();

    int x, y, special;
    bool error; //Error checks whether valid x and y values are generated. 
    //error is used the condition of the while loop as long as error is true new number will be generated
    do{
        error = false; //Error is set to false and code evaluates if an error occurs.

        //Generates random number between board dimensions
        x = rand() % (boardX - 2) + 1;
        y = rand() % (boardY - 2) + 1;

        // Check snake position (body & head)
        for (int j = 0; j < blockOffList->getSize(); j++){

            objPos seg = blockOffList->getElement(j);

            if (seg.pos->x == x && seg.pos->y == y) {
                error = true;
                break;
            }
        }

        // Check existing food location
        for (int j = 0; j < foodBucket->getSize() && !error; j++){

            objPos f = foodBucket->getElement(j);
            if (f.pos->x == x && f.pos->y == y) {
                error = true;
                break;
            }
        }

    } while (error);

    //This block of code determines the symbol and the type of food (special or defualt)
    special = (rand() % 10) + 1; //Generates a random number between 1 and 10

    objPos newFood;

    //number generated corresponds to special type of food or defualt food
    if (special == 1)
    {
        newFood = objPos(x, y, '@');
    }
    else if (special == 5 || special == 6 || special == 7)
    {
        newFood = objPos(x, y, '&');
    }
    else
    {
        newFood = objPos(x, y, '%');
    }

    foodBucket->insertHead(newFood);
}
