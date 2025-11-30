#include <iostream>
#include "MacUILib.h"
#include "objPos.h"
#include "GameMechs.h"
#include "Player.h"
#include "Food.h"

using namespace std;

#define DELAY_CONST 100000

// Global pointers
GameMechs* gGame = nullptr;
Player* Player_main = nullptr;
Food* food = nullptr;

objPosArrayList tempList; //Temp list for snake pos and food

bool exitFlag;

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);

int main(void)
{

    Initialize();

    // Main game loop runs until exit flag is set
    while(gGame->getExitFlagStatus() == false)  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();

    // Allocate game objects
    gGame = new GameMechs();
    Player_main = new Player(gGame);
    food = new Food(gGame, 3);

    Player_main->getPlayerPos(tempList); // Initialize tempList with snake's starting pos

    food->generateFood(&tempList); // Generate initial food, not allowing snake's starting pos

}

// Function to store one key press
void GetInput(void)
{
    if (MacUILib_hasChar())
        gGame->setInput(MacUILib_getChar());
}

void RunLogic(void)
{
    gGame->processInput();
    Player_main->updatePlayerDir();
    Player_main->movePlayer();

    objPosArrayList* foodList = food->getFoodList(); //Pointer to foodList is created so the program.cpp can acess its elements
    Player_main->getPlayerPos(tempList); //Temp list is used as reference so program.ccp can acsess the snake list array elements

    //Loops through each item in food list
    for (int i = 0; i < foodList->getSize(); i++)
    {   
        objPos f = foodList->getElement(i); // Creates a temporary objPos for the current food object in food list

        //Checks to see is the x and y positions of the current food is the same as the head of the snake
        if (f.pos->x == tempList.getHeadElement().pos->x && f.pos->y == tempList.getHeadElement().pos->y)
        {   
            //If the positons are the same checks the symbol to decide how the socre and length of snake is affected
            if(f.getSymbol() == '&')
            {
                for(int c = 0; c<10; ++c)
                {
                    gGame->incrementScore();
                }
                Player_main->increaseLength();
            }
            else if (f.getSymbol() == '@')
            {
                for(int c = 0; c<5; ++c)
                {   
                    gGame->incrementScore();
                }
                Player_main->increaseLength();
            }
            else
            {   
                gGame->incrementScore();
                Player_main->increaseLength();
            }
            
            foodList->removeAtPosition(i);// remove the piece of food that was eaten

            int maxPlaySize = (gGame->getBoardSizeX() - 2) * (gGame->getBoardSizeY() - 2);
            
            if (tempList.getSize() + foodList->getSize() < maxPlaySize)
            {
                food->generateOneFood(&tempList); // spawn in one new food using generateOneFood
            }
        }
    }
    

}

void DrawScreen(void)
{
    MacUILib_clearScreen();

    int width = gGame->getBoardSizeX();
    int height = gGame->getBoardSizeY();

    objPosArrayList snakeList;
    Player_main->getPlayerPos(snakeList);

    objPosArrayList* foodList = food->getFoodList();

    //Nested for loop resresents each square in gid
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {   
            //Checks if the x and y values equal the positions of the borders and prints border symbol
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1)
            {
                MacUILib_printf("#");
                continue; //Once border element has been printed skip to next loop iteration
            } //border

            bool snake = false; //Variable snake is used verify whether snake has been printed

            //For loop prints every filled index in snake list-array.
            for (int i = 0; i < snakeList.getSize(); i++)
            {
                objPos segment = snakeList.getElement(i);

                if (segment.pos->x == x && segment.pos->y == y)
                {
                    MacUILib_printf("%c", segment.symbol);
                    snake = true;
                    break;
                }
            } //snake+

            if (snake) continue; // If snake has been printed skip to next loop iteration
           
            bool food_there = false; //Variable food-there is used verify whether food has been printed

            //For loop prints every element in food list
            for (int i = 0; i < foodList->getSize(); i++)
            {
                objPos f = foodList->getElement(i);

                if (f.pos->x == x && f.pos->y == y)
                {
                    MacUILib_printf("%c", f.symbol);
                    food_there = true;
                    break;
                }
            }//food
                
            if (food_there) continue; //if food has been printed go to next loop iteration. Use for organization
            
            // If nothing else has been printed whitespace is printed
            MacUILib_printf(" ");
            
        }
        MacUILib_printf("\n");
    }
    MacUILib_printf("\n");
    MacUILib_printf("To move the snake or quit, Enter the corresponding inputs!\n");
    MacUILib_printf("Up: W, Down: S, Left: A, Right: D, Stop: Press Space\n");
    MacUILib_printf("Score: %d\n", gGame->getScore());
    


}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}

void CleanUp(void)
{
    MacUILib_clearScreen();    

    if (gGame->getLoseFlagStatus()) // If snake self-collision
    {
        MacUILib_printf("GAME OVER\n");
        MacUILib_printf("Self collision!\n");
    }

    else if (gGame-> getWinFlagStatus()) // If max length possible reached
    {
        MacUILib_printf("WINNER\n");
        MacUILib_printf("Max snake length reached\n");
    }

    else
    {
        MacUILib_printf("Game exit.\n");
    }

    MacUILib_printf("Final score: %d\n", gGame-> getScore());

    //Delete all elements allocated on heap
    delete gGame;
    delete Player_main;
    delete food;

    MacUILib_uninit();
}
