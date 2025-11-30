#include "Player.h"
#include "objPosArrayList.h"

Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;
    //playerPosList = new objPosArrayList();
    playerPosList = new objPosArrayList(mainGameMechsRef->getBoardSizeX(), mainGameMechsRef->getBoardSizeY());

    int x_start = mainGameMechsRef-> getBoardSizeX() / 2;
    int y_start = mainGameMechsRef-> getBoardSizeY() / 2;

    objPos head(x_start,y_start, 'O');
    playerPosList -> insertHead(head);
}

Player::~Player()
{
    delete playerPosList;
    playerPosList = nullptr;
}

Player::Player(const Player& p)
{
    myDir = p.myDir;
    mainGameMechsRef = p.mainGameMechsRef;
    playerPosList = new objPosArrayList(*p.playerPosList);

}

void Player::getPlayerPos(objPosArrayList &returnPos) const
{
    // return the reference to the playerPos arrray list
    returnPos = *playerPosList;
}

void Player::updatePlayerDir()
{
    char input = mainGameMechsRef -> getInput();
    
    if (input != 0)
    {
        switch (input)
        {
            case 'w': case 'W':
                if (myDir == LEFT || myDir == RIGHT || myDir == STOP)
                    myDir = UP;
                break;

            case 's': case 'S':
                if (myDir == LEFT || myDir == RIGHT || myDir == STOP)
                    myDir = DOWN;
                break;

            case 'a': case 'A':
                if (myDir == UP || myDir == DOWN || myDir == STOP)
                    myDir = LEFT;
                break;

            case 'd': case 'D':
                if (myDir == UP || myDir == DOWN || myDir == STOP)
                    myDir = RIGHT;
                break;

            default:
                break;
        }

        mainGameMechsRef->clearInput();
    }
}

void Player::movePlayer()
{
    int x = playerPosList->getHeadElement().pos->x;
    int y = playerPosList->getHeadElement().pos->y;

    switch(myDir){
        case UP:
            y--; 
            break;
        case DOWN:
            y++;
            break;
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break; 
        case STOP:
            return;
    }

    //Boundary checking
    if(x < 1) x = mainGameMechsRef -> getBoardSizeX() - 2;
    if(x > mainGameMechsRef -> getBoardSizeX() - 2) x = 1;
    if(y < 1) y = mainGameMechsRef -> getBoardSizeY() - 2;
    if(y > mainGameMechsRef -> getBoardSizeY() - 2) y = 1;

    int length = playerPosList->getSize();
    int maximum = (grow ? length : length - 1);

    //Loop to check for self collision - excludes the tail as it is being moved in the next step (line above)
    for (int index = 0; index < maximum; index++) 
    { 
        if (x == playerPosList->getElement(index).pos->x && y == playerPosList->getElement(index).pos->y) 
        { 
            mainGameMechsRef->setLoseFlag(); 
            mainGameMechsRef->setExitTrue(); 
            return; 
        } 
    }

    // If the game exit status is not set to true 
    if (mainGameMechsRef->getExitFlagStatus() != true)
    {

        int maxSize = (mainGameMechsRef->getBoardSizeX() - 2)*(mainGameMechsRef->getBoardSizeY() - 2);

        //Checks the size of the snake array list to make sure it does not exceed the maxSize
        if (playerPosList->getSize() >= maxSize)
        {
            mainGameMechsRef->setWinFlag();
            return;   // stop moving
        }

        playerPosList->insertHead(objPos(x, y, 'O'));
    
        //tail handling
        if (!grow)
        {
            playerPosList->removeTail();
        }
        else
        {
            grow = false;
        }

        //Sets the elements of the snake list array after the head
        for (int i = 1; i < playerPosList->getSize(); i++)
        {
            objPos part = playerPosList->getElement(i);
            part.symbol = '*';
            playerPosList->set(i, part);
        }
    }
}

void Player::increaseLength()// length increase function
{
    grow = true;
}