#include "Game.h"
#include <iostream>

int main() {
    Game game;
    game.start();
    
    // Test countLegalMoves
    std::cout << "Testing countLegalMoves...\n";
    
    // This should show 20 legal moves for white in starting position
    std::cout << "Legal moves for white: " << game.getBoard().countLegalMoves(Color::WHITE) << "\n";
    
    // Test perft depth 0 (should return 1)
    std::cout << "Testing perft depth 0...\n";
    long long nodes0 = game.getBoard().perft(0, Color::WHITE);
    std::cout << "Perft(0) nodes: " << nodes0 << "\n";
    
    // Test perft depth 1 (should return 20)
    std::cout << "Testing perft depth 1...\n";
    long long nodes1 = game.getBoard().perft(1, Color::WHITE);
    std::cout << "Perft(1) nodes: " << nodes1 << "\n";
    
    return 0;
}
