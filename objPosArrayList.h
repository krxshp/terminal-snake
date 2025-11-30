#ifndef OBJPOS_ARRAYLIST_H
#define OBJPOS_ARRAYLIST_H

#define ARRAY_MAX_CAP 364

#include "objPos.h"

class objPosArrayList
{
    private:
        objPos* aList;
        int listSize;
        int arrayCapacity;

    public:
        objPosArrayList();
        objPosArrayList(int xSize, int ySize);
        objPosArrayList(objPos player);
        objPosArrayList(const objPosArrayList& list);
		objPosArrayList& operator= (const objPosArrayList& list);
        ~objPosArrayList();

        void set(int index, const objPos &newPos);


        int getSize() const;
        void insertHead(objPos thisPos);
        void insertTail(objPos thisPos);
        void removeHead();
        void removeTail();
        void removeAtPosition(int index);
        
        objPos getHeadElement() const;
        objPos getTailElement() const;
        objPos getElement(int index) const;
};

#endif