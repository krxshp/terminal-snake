#include "objPosArrayList.h"

// Check lecture contents on general purpose array list construction, 
// and modify it to support objPos array list construction.

objPosArrayList::objPosArrayList()
{
    aList = new objPos[ARRAY_MAX_CAP];
    listSize = 0;
    arrayCapacity = ARRAY_MAX_CAP;

    for(int c = 0; c < ARRAY_MAX_CAP; c++)
    {
        aList[c] = objPos();
    }
    
}
objPosArrayList::objPosArrayList(objPos player)
{
    aList = new objPos[ARRAY_MAX_CAP];
    listSize = 1;
    arrayCapacity = ARRAY_MAX_CAP;

    aList[0] = player;
    for(int c = 1; c < ARRAY_MAX_CAP; c++)
    {
        aList[c] = objPos();
    }
}
objPosArrayList::objPosArrayList(const objPosArrayList& list)
{
    listSize = list.listSize;
    arrayCapacity = list.arrayCapacity;
    aList = new objPos[arrayCapacity];

    for(int c = 0; c < listSize; c++)
        aList[c] = list.aList[c];
    
}
objPosArrayList& objPosArrayList::operator= (const objPosArrayList& list)
{
    if(this != &list)
    {
        listSize = list.listSize;
        arrayCapacity = list.arrayCapacity;

        if(this->aList == nullptr)
            this->aList = new objPos[arrayCapacity];

        for(int c = 0; c < listSize; c++)
            aList[c] = list.aList[c];
    }
}



objPosArrayList::~objPosArrayList()
{
    delete[] aList;
}

int objPosArrayList::getSize() const
{
    return listSize;
}

void objPosArrayList::insertHead(objPos thisPos)
{ 
    if(listSize == arrayCapacity)
    {
        return;
    }   

    for(int c = listSize-1; c >= 0; c--)
    {
        aList[c+1] = aList[c];
    }
    
    aList[0] = thisPos;   
    listSize++;
}

void objPosArrayList::insertTail(objPos thisPos)
{   
    if(listSize == arrayCapacity)
    {
        return;
    }   
    aList[listSize++] = thisPos;
}

void objPosArrayList::removeHead()
{   
    if (listSize == 0)
        return;

    for(int c = 0; c < listSize -1; c++)
    {
        aList[c] = aList[c+1];
    }
    listSize--;
}

void objPosArrayList::removeTail()
{
    if (listSize == 0)
        return;
    listSize--;
}

objPos objPosArrayList::getHeadElement() const
{
    return aList[0];
}

objPos objPosArrayList::getTailElement() const
{
    return aList[listSize-1];
}

objPos objPosArrayList::getElement(int index) const
{
    return aList[index];
}