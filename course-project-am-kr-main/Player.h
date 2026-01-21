#ifndef PLAYER_H
#define PLAYER_H

#include "GameMechs.h"
#include "objPos.h"
#include "objPosArrayList.h"
#include "Food.h"



class Player
{
    // Construct the remaining declaration from the project manual.

    // Only some sample members are included here

    // You will include more data members and member functions to complete your design.

    public:
        enum Dir {UP, DOWN, LEFT, RIGHT, STOP};  // This is the direction state

        // Constructor to initialize player with pointers to GameMechs for board size and Food for eating logic
        Player(GameMechs* thisGMRef, Food* thisFoodRef);

        ~Player();

        
        // Returns a pointer to entire snake body list
        objPosArrayList* getPlayerPos() const;     

        void updatePlayerDir();
        void movePlayer();

        // More methods to be added here

        // Function to detect collisions
        bool checkSelfCollision(int currentX, int currentY);
       

    private:
        // Pointer to list object on the heap that tracks each segment of the snake
        objPosArrayList* playerPosList;

        enum Dir myDir;

        // Need a reference to the Main Game Mechanisms
        GameMechs* mainGameMechsRef;
        Food* mainFoodRef; // Reference to food class
};

#endif

 