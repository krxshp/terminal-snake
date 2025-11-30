#include "objPosArrayList.h"

// Default constructor: creates an empty list with full capacity of default boardSize
objPosArrayList::objPosArrayList() 
{
    aList = new objPos[ARRAY_MAX_CAP];
    listSize = 0;
    arrayCapacity = ARRAY_MAX_CAP;

    for(int c = 0; c < ARRAY_MAX_CAP; c++)// Loop to initialize all positions to a default objPos
    {
        aList[c] = objPos();
    }
}

//Additonal constructor is used for when the additional gameMechs constuctor is invoked with custom board size
objPosArrayList::objPosArrayList(int xSize, int ySize)
{   
    arrayCapacity = (xSize-2)*(ySize-2);
    aList = new objPos[arrayCapacity];
    listSize = 0;

    for(int c = 0; c < arrayCapacity; c++) // Fill remaining capacity with default positions
    {
        aList[c] = objPos();
    }
}

//Single element constructor (used for snake head) and defualt boardSize
objPosArrayList::objPosArrayList(objPos player)
{   
    arrayCapacity = ARRAY_MAX_CAP;
    aList = new objPos[arrayCapacity];
    listSize = 1;

    aList[0] = player;
    for(int c = 1; c < arrayCapacity; c++) // Fill remaining capacity with default positions
    {
        aList[c] = objPos();
    }
}


// Copy constructor
objPosArrayList::objPosArrayList(const objPosArrayList& list)
{
    listSize = list.listSize;
    arrayCapacity = list.arrayCapacity;
    aList = new objPos[arrayCapacity];

    for(int c = 0; c < listSize; c++) // loop to copy elements
        aList[c] = list.aList[c];
    
}

// Copy assignment operator
objPosArrayList& objPosArrayList::operator= (const objPosArrayList& list)
{
    if(this != &list) // Avoid same list assignment
    {
        if (arrayCapacity != list.arrayCapacity) //Reallocate only if capacity is different
        {
            delete[] aList;
            aList = new objPos[list.arrayCapacity];
            arrayCapacity = list.arrayCapacity;
        }

        listSize = list.listSize; //Copy new size

        for(int c = 0; c < listSize; c++) // Loop to copy elements 
            aList[c] = list.aList[c];
    }

    return *this;
}


// Destructor: used to free allocated memory
objPosArrayList::~objPosArrayList()
{
    delete[] aList;
}

// Returns number of elements in the list
int objPosArrayList::getSize() const
{
    return listSize;
}

// Insert element at the head (index 0)
void objPosArrayList::insertHead(objPos thisPos)
{ 
    if(listSize == arrayCapacity) // Make sure list is not full
    {
        return;
    }   

    for(int c = listSize-1; c >= 0; c--) // Shift elements to the right
    {
        aList[c+1] = aList[c];
    }
    
    aList[0] = thisPos;   
    listSize++;
}

// Insert body section of snake (appending elements at end of list)
void objPosArrayList::insertTail(objPos thisPos)
{   
    if(listSize == arrayCapacity)
    {
        return;
    }

    aList[listSize++] = thisPos;
}

// Remove snake's head (first element in list)
void objPosArrayList::removeHead()
{   
    if (listSize == 0)
        return;

    for(int c = 0; c < listSize -1; c++) // Shift other elements to the left
    {
        aList[c] = aList[c+1];
    }
    listSize--;
}

// Remove snake's tail (last element in list)
void objPosArrayList::removeTail()
{
    if (listSize == 0)
        return;
    listSize--; // Simple decrement
}

// Return value of first element in list
objPos objPosArrayList::getHeadElement() const
{
    return aList[0];
}

// Return value of last element in list
objPos objPosArrayList::getTailElement() const
{
    return aList[listSize-1];
}

// Return element at specific index in list
objPos objPosArrayList::getElement(int index) const
{
    return aList[index];
}

// Set element at specific index in list
void objPosArrayList::set(int index, const objPos &newPos)
{
    if(index >= 0 && index < listSize)
    {
        aList[index] = newPos;
    }
}

// Remove specified element by swapping with last element (quick swap)
void objPosArrayList::removeAtPosition(int index)
{
    if (index < 0 || index >= listSize)
        return;

    // Replace the element at index with the last element
    aList[index] = aList[listSize - 1];

    // Remove the last element
    listSize--;
}