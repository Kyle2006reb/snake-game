#include "Player.h"
#include "Food.h"


Player::Player(GameMechs* thisGMRef, Food* thisFoodRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;
    mainFoodRef = thisFoodRef;

    playerPosList = new objPosArrayList();

    // more actions to be included

    // Setting starting posotion of snake 
    objPos headPos (mainGameMechsRef->getBoardSizeX() / 2, mainGameMechsRef->getBoardSizeY() / 2, '*');

    playerPosList -> insertHead(headPos); 

}


Player::~Player()
{
    // delete any heap members here
    delete playerPosList;
}

objPosArrayList* Player :: getPlayerPos() const
{
    // return the reference to the playerPos arrray list

    return playerPosList;
    
}

void Player::updatePlayerDir()
{
    // PPA3 input processing logic   
        
    char input = mainGameMechsRef -> getInput();

    switch(input)
        {                      
        case 'w': // w key
            if (myDir == LEFT || myDir == RIGHT || myDir == STOP)
            {
                myDir = UP;
            }
    
            break;
            
        case 's': // s key
            if (myDir == LEFT || myDir == RIGHT || myDir == STOP)
            {
                myDir = DOWN; 
            }

            break;
        
        case 'a': // a key
            if (myDir == UP || myDir == DOWN || myDir == STOP)
            {
                myDir = LEFT;
            }
            break;
        
        case 'd': // d key
            if(myDir == UP || myDir == DOWN || myDir == STOP)
            {
                myDir = RIGHT;
            }
            break;
        
            default:
                break;
        }
}        

void Player::movePlayer()
{
    // PPA3 Finite State Machine logic

    //Ensure game does not end instantly due to initial collision check
    if(myDir == STOP)
    {
        return;
    }

    objPos currentHead = playerPosList -> getHeadElement();

    int boardX = mainGameMechsRef -> getBoardSizeX();
    int boardY = mainGameMechsRef -> getBoardSizeY();
    int currentX = currentHead.pos->x;
    int currentY = currentHead.pos->y;

    if (myDir == UP)
    {
        currentY --;
        if (currentY <= 0)
        {
            currentY = boardY - 2;
        }
    }

    else if (myDir == DOWN)
    {
        currentY ++;
        if(currentY >= boardY - 1)
        {
            currentY = 1;
        }
    }

    else if (myDir == LEFT)
    {
        currentX --;
        if(currentX <= 0)
        {
            currentX = boardX - 2;
        }
    }

    else if (myDir == RIGHT)
    {
        currentX ++;
        if(currentX >= boardX -1)
        {
            currentX = 1;
        }
    }

    // Collision check logic
    if(checkSelfCollision(currentX, currentY))
    {
        mainGameMechsRef-> setLoseFlag();

        mainGameMechsRef -> setExitTrue();

        return;
    }
    
    //Update new head position
    currentHead.setObjPos(currentX, currentY, currentHead.symbol);

    //Food consumption logic
    objPos foodPos = mainFoodRef->getFoodPos();

    if(foodPos.pos->x == currentX && foodPos.pos-> y == currentY)
    {
        playerPosList->insertHead(currentHead);

        mainFoodRef->generateFood(playerPosList);

        mainGameMechsRef->incrementScore();
    }

    else
    {
        playerPosList->insertHead(currentHead);

        playerPosList->removeTail();
    }
    
}

// More methods to be added

bool Player::checkSelfCollision(int currentX, int currentY)
{
    for(int i = 0; i < playerPosList->getSize(); i++)
    {
        objPos tempBody = playerPosList -> getElement(i);

        if(tempBody.pos->x == currentX && tempBody.pos->y == currentY)
        {
            return true; 
        }   
    }
    
    return false;
}



  