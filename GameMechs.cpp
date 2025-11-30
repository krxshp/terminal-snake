#include "GameMechs.h"
#include "MacUILib.h"
#include <cstdlib>

// Defulat Constructor
GameMechs::GameMechs()
{   
    input = 0;
    score = 0;
    boardSizeY = 15;
    boardSizeX = 30;

    exitFlag = false;
    loseFlag = false;
    winFlag = false;
    
}

//Additional Constructor
GameMechs::GameMechs(int boardX, int boardY)
{   
    input = 0;
    score = 0;

    boardSizeX = boardX;
    boardSizeY = boardY;

    exitFlag = false;
    loseFlag = false;
    winFlag = false;
}

//Default Constructor. No elements were creatd on heap so no destrcutor needed
GameMechs::~GameMechs()
{
    //Nothing
}

//Return bool value of exit flag.
bool GameMechs::getExitFlagStatus() const
{   
    return exitFlag;
}

//Return bool value of lose flag
bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
}

//Return Input
char GameMechs::getInput() const
{
    return input;
}

//Return score
int GameMechs::getScore() const
{
    return score;
}

//Increase value of score by 1
void GameMechs::incrementScore()
{
    score += 1;
}

//Return x dimension of board
int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

//Return y dimension of board
int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}

//Set value of exitFlag variable to true, so game can end at right conditions
void GameMechs::setExitTrue()
{
    exitFlag = true;
}

//Set value of loseflag variable to true so correct game end message can be displayed later
void GameMechs::setLoseFlag()
{
    loseFlag = true;
}

//Set value on input equal to this_input which will represent char entered by user
void GameMechs::setInput(char this_input)
{
    input = this_input;
}

//Clear input
void GameMechs::clearInput()
{
    input = 0;
}


//Process input will evaluate wheteher input equals space which is our exit key and set exitFlag to ue accordingly
void GameMechs::processInput()
{
    if (input != 0)
    {   
        
        switch(input)
        {
            case ' ':
                setExitTrue();
                break;
        }
         
    }
}

//Gets value of winstatus
bool GameMechs::getWinFlagStatus() const
{
    return winFlag;
}

//Sets value of winflag and exitFlag to true so game can end and correct gamend message can be displayed
void GameMechs::setWinFlag()
{
    winFlag = true;
    exitFlag = true;
}
   