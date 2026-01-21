#include "Food.h"
#include <cstdlib>
#include <ctime>

Food::Food()
{
    boardXLimit = 30;
    boardYLimit = 15;

    foodPos.setObjPos(0, 0, 'o');   // safe default food position
}

void Food::generateFood(objPosArrayList* blockOff)
{
    int xcord, ycord;
    bool overlap;

    do
    {
        overlap = false;
        xcord = rand() % (boardXLimit - 2) + 1;
        ycord = rand() % (boardYLimit - 2) + 1;

        //checking food overlap with body
        for(int i=0; i < blockOff->getSize(); i++)
        {
            objPos tempBody = blockOff->getElement(i);

            if(xcord == tempBody.pos->x && ycord == tempBody.pos->y)
            {
                overlap = true;
                break;
            }
        }
    }
    while (overlap);

    //updating food position
    foodPos.setObjPos(xcord, ycord, 'o');
}

objPos Food::getFoodPos() const
{
    return foodPos;
}

Food::~Food()
{
}
