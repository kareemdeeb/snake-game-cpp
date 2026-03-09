#include "objPosArrayList.h"

// Paste your Tested implementation here.
// Paste your Tested implementation here.
// Paste your Tested implementation here.
//constructor
objPosArrayList::objPosArrayList(){
    listSize = 0;
    arrayCapacity = ARRAY_MAX_CAP;
    aList = new objPos[arrayCapacity];
}
//destructor
objPosArrayList::~objPosArrayList(){
    delete[] aList;
    aList = nullptr;
    listSize = 0;
    arrayCapacity = 0;
}

int objPosArrayList::getSize() const{
    return listSize;
}
void objPosArrayList::insertHead(objPos thisPos){
    if (listSize >= arrayCapacity){
        return;
    }
   for (int i = listSize; i>0; --i){
    aList[i] = aList[i-1];  //move each element to the right starting with the tail
   }
   aList[0] = thisPos;
   listSize++;           //insert new element at snakes head
}
void objPosArrayList::insertTail(objPos thisPos){
    if (listSize >= arrayCapacity){
        return;
    }
    aList[listSize] = thisPos;
    listSize++;
}
void objPosArrayList::removeHead(){
    if (listSize<=0){
        return;
    }
    for (int i =0; i<listSize - 1; ++i){
        aList[i] = aList[i+1];       //shift everything to the left
    }
    listSize--;
}
void objPosArrayList::removeTail(){
    if (listSize<=0){
        return;//nothing to remove
    }
    listSize--;
}

objPos objPosArrayList::getHeadElement() const{
    if (listSize<=0){
        return objPos();
    }
    return aList[0];
}

objPos objPosArrayList::getTailElement() const{
    if (listSize<= 0){
        return objPos();
    }
    return aList[listSize - 1];
}
objPos objPosArrayList::getElement(int index) const{
    if (index<0 || index>= listSize)
    {
        return objPos();
    }
    return aList[index];
}