/**
 * @file main.cpp
 * @brief Chess game entry point
 * @author Chess Game Project
 * @date 2024
 * 
 * This is the main entry point for the chess game application.
 * It creates a Game instance and starts the game loop.
 */

#include "Game.h"
#include <iostream>

/**
 * @brief Main function - entry point of the chess game
 * @return Exit status (0 for success)
 */
int main() {
    // Create and start a new chess game
    Game game;
    game.start();
    game.play();
    
    return 0;
}
