#ifndef FOOD_H
#define FOOD_H

#include "objPos.h"
#include "objPosArrayList.h"

class Food
{
private:
    objPos foodPos;        // the food’s position (x, y, symbol)
    int boardXLimit;       // width of the game board
    int boardYLimit;       // height of the game board

public:
    
    Food();
    ~Food();
    void generateFood(objPosArrayList* blockOff);
    objPos getFoodPos() const;
};

#endif
