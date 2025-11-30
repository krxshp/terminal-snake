#include "objPos.h"

// Default constructor: Creates a new position object at (0,0) with no symbol.
objPos::objPos()
{
    pos = new Pos; //Dynamically allocate coordinate struct
    pos->x = 0;
    pos->y = 0;
    symbol = 0; //NULL
}

// Additional constructor: explicit coordinates and symbol
objPos::objPos(int xPos, int yPos, char sym)
{
    pos = new Pos;
    pos->x = xPos;
    pos->y = yPos;
    symbol = sym;
}

// Respect the rule of six / minimum four
// Destructor
objPos::~objPos()
{
    delete pos;
    pos = nullptr;
}

//Copy constructor: makes a new 'pos' pointer
objPos::objPos(const objPos& src)
{
    pos = new Pos;
    pos -> x = src.pos -> x;
    pos -> y = src.pos -> y;
    symbol = src.symbol;
}

//Copy assignment operator: without reallocating memory
objPos& objPos::operator=(const objPos& src)
{
    if(this != &src) //Prevents self assignment
    {
        if (pos == nullptr) //Prevents nulls
            pos = new Pos;

        pos->x = src.pos->x;
        pos->y = src.pos->y;
        symbol = src.symbol;
    }

    return *this;
}

// Set chosen object to match another objPos
void objPos::setObjPos(objPos o)
{
    pos->x = o.pos->x;
    pos->y = o.pos->y;
    symbol = o.symbol;
}

// Set coordinates and symbol
void objPos::setObjPos(int xPos, int yPos, char sym)
{
    pos->x = xPos;
    pos->y = yPos;
    symbol = sym;
}

// Return new objPos object with the same coordinate and symbol
objPos objPos::getObjPos() const
{
    objPos returnPos;
    returnPos.pos->x = pos->x;
    returnPos.pos->y = pos->y;
    returnPos.symbol = symbol;
    
    return returnPos;
}

// Returns specified tile's symbol
char objPos::getSymbol() const
{
    return symbol;
}

// Verifies if another objPos has the same coordinates
bool objPos::isPosEqual(const objPos* refPos) const
{
    return (refPos->pos->x == pos->x && refPos->pos->y == pos->y);
}

// Return symbol if positions match
char objPos::getSymbolIfPosEqual(const objPos* refPos) const
{
    if(isPosEqual(refPos))
        return symbol;
    else
        return 0; //returns NULL otherwise
}
