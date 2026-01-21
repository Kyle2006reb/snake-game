#include <iostream>
#include "MacUILib.h"
#include "objPos.h"
#include "Player.h"
#include "GameMechs.h"
#include "Food.h"
#include <ctime>
using namespace std;

#define DELAY_CONST 100000


// Global Pointers
Player* playerPtr;
GameMechs* myGM;
Food* myFood;


void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);


int main(void)
{

    Initialize();

    while(myGM -> getExitFlagStatus() == false)  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    srand(time(NULL));
    MacUILib_init();
    MacUILib_clearScreen();

    myGM = new GameMechs(30, 15); // Instantiates Game Mechanics on the heap with board size of 30x15
    myFood = new Food(); // Created before player so it can be passed in as a parameter
    playerPtr = new Player(myGM, myFood); // Allowing player to interact with game board and food elements

    // Generate initial food item
    // Passing entire player position list to ensure food does not accidentally spawn on snake
    myFood->generateFood(playerPtr->getPlayerPos());

}

void GetInput(void)
{
   if (MacUILib_hasChar())
   {
     myGM -> setInput(MacUILib_getChar());
   }
}

void RunLogic(void)
{
    char input = myGM -> getInput();

    if(input == 27) // ESC key to exit
    {
        myGM -> setExitTrue();
    }

    playerPtr -> updatePlayerDir();

    playerPtr -> movePlayer();

    myGM -> clearInput();
}


void DrawScreen(void)
{
    MacUILib_clearScreen();
    
    objPosArrayList* playerBody = playerPtr->getPlayerPos();
    objPos tempBody;
    objPos food = myFood->getFoodPos();   // food object

    for (int y = 0; y < myGM->getBoardSizeY(); y++)
    {
        for (int x = 0; x < myGM->getBoardSizeX(); x++)
        {
            bool printed = false;

            // Bodrder Check
            if (y == 0 || y == myGM->getBoardSizeY() - 1 ||
                x == 0 || x == myGM->getBoardSizeX() - 1)
            {
                MacUILib_printf("#");
                printed = true;
            }

            // Snake body check
            if (!printed)
            {
                for (int k = 0; k < playerBody->getSize(); k++)
                {
                    tempBody = playerBody->getElement(k);

                    if (tempBody.pos->x == x && tempBody.pos->y == y)
                    {
                        MacUILib_printf("%c", tempBody.symbol);
                        printed = true;
                        break;   //Stop checking snake segments
                    }
                }
            }

            // Food check
            if (!printed)
            {
                if (food.pos->x == x && food.pos->y == y)
                {
                    MacUILib_printf("%c", food.symbol);
                    printed = true;
                }
            }

            // Empty space
            if (!printed)
            {
                MacUILib_printf(" ");
            }
        }

        MacUILib_printf("\n");
    }

    // Constantly printing / updating score
    MacUILib_printf("Score: %d\n", myGM -> getScore());
    
    // Check lose condition
    if(myGM -> getLoseFlagStatus() == true)
    {
        MacUILib_printf("YOU HIT YOUSELF!! GAME OVER!!");
        MacUILib_Delay(2500000); // 2.5 seconds for user to see end game message.
    } 

    // Check exit condition
    if(myGM->getExitFlagStatus() == true && myGM -> getLoseFlagStatus() == false)
    {
        MacUILib_printf("You pressed ESC key!! GAME EXITS!!");
        MacUILib_Delay(2500000);
    }
    
}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{

    MacUILib_clearScreen();  
    
    MacUILib_uninit();

    delete myGM;
    delete playerPtr;
    delete myFood;
}


