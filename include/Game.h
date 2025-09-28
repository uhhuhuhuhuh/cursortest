/**
 * @file Game.h
 * @brief Chess game logic and user interface management
 * @author Chess Game Project
 * @date 2024
 */

#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Piece.h"

/**
 * @class Game
 * @brief Manages the chess game flow and user interaction
 * 
 * This class handles:
 * - Game initialization and setup
 * - User input processing and validation
 * - Move execution and game state management
 * - Turn management and game flow
 * - Game end detection and result reporting
 */
class Game {
private:
    Board board;                    ///< The chess board instance
    Color currentPlayer;            ///< Current active player (WHITE or BLACK)
    bool gameOver;                  ///< Whether the game has ended
    std::string gameResult;        ///< Result message when game ends

public:
    /**
     * @brief Constructor - initializes a new game
     */
    Game();
    
    // Game control
    /**
     * @brief Start a new game - display welcome message and initial board
     */
    void start();
    
    /**
     * @brief Reset the game to initial state
     */
    void reset();
    
    // Game loop
    /**
     * @brief Main game loop - handles user input and game progression
     */
    void play();
    
    /**
     * @brief Attempt to make a move
     * @param from Source position in algebraic notation (e.g., "e2")
     * @param to Destination position in algebraic notation (e.g., "e4")
     * @return True if move was successful
     */
    bool makeMove(const std::string& from, const std::string& to);
    
    // Game state
    /**
     * @brief Check if the game has ended
     * @return True if game is over
     */
    bool isGameOver() const;
    
    /**
     * @brief Get the game result message
     * @return String describing how the game ended
     */
    std::string getGameResult() const;
    
    /**
     * @brief Get the current active player
     * @return Color of the current player
     */
    Color getCurrentPlayer() const;
    
    /**
     * @brief Get the board instance (for testing)
     * @return Reference to the board
     */
    Board& getBoard();
    
    // Input validation
    /**
     * @brief Validate user input format
     * @param input User input string
     * @return True if input is in correct format (e.g., "e2e4")
     */
    bool isValidInput(const std::string& input) const;
    
    /**
     * @brief Parse move string into from/to positions
     * @param input Move string (e.g., "e2e4")
     * @return Pair of (from, to) position strings
     */
    std::pair<std::string, std::string> parseMove(const std::string& input) const;
    
    /**
     * @brief Undo the last move made
     * @return True if a move was undone
     */
    bool undoLastMove();
    
    // Perft testing functionality
    /**
     * @brief Run perft test with given depth
     * @param depth Depth to test to
     * @param showBreakdown Whether to show move breakdown
     */
    void runPerft(int depth, bool showBreakdown = false);
    
    /**
     * @brief Run standard perft test positions
     */
    void runPerftSuite();
    
private:
    /**
     * @brief Switch to the next player's turn
     */
    void switchPlayer();
    
    /**
     * @brief Check for game-ending conditions
     */
    void checkGameEnd();
    
    /**
     * @brief Display current game state information
     */
    void displayGameState();
    
    /**
     * @brief Display help information to the user
     */
    void displayHelp();
};

#endif // GAME_H
