#ifndef PLAYER_H
#define PLAYER_H

#include "GameMechs.h"
#include "objPos.h"
#include "objPosArrayList.h"

class Player
{
    public:

        enum Dir {UP, DOWN, LEFT, RIGHT, STOP};  // This is the direction state

        Player(GameMechs* thisGMRef);
        Player(const Player& p);
        ~Player();

        void getPlayerPos(objPosArrayList &returnPos) const;
        void updatePlayerDir();
        void movePlayer();

        void increaseLength();

    private:

        bool grow = false;
        objPosArrayList* playerPosList;     
        enum Dir myDir;

        // Need a reference to the Main Game Mechanisms
        GameMechs* mainGameMechsRef;
};

#endif