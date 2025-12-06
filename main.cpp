/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/30/2025
 zbasler@pdx.edu
 main.cpp
 Assignment #2
 Purpose: Main driver entry point - creates and runs the game.
*/

#include "gamedriver.h"

/*
 Function: main()
 Purpose: Program entry point - creates game driver and runs game
 Input: None
 Output: Returns 0 on successful completion
 */
int main()
{
    GameDriver game;  // Create game object (initializes random seed)
    game.run();       // Start the game loop (runs until user exits)

    return 0;
}
