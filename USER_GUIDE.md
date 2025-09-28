# Chess Game - User Guide

## Getting Started

### Installation

1. **Clone or download** the chess game project
2. **Build the game**:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```
3. **Run the game**:
   ```bash
   ./chess
   ```

### System Requirements

- **Operating System**: Linux, macOS, or Windows with C++ compiler
- **Compiler**: C++17 compatible (g++, clang++, MSVC)
- **Terminal**: Unicode support for chess piece symbols
- **Memory**: Minimal requirements (less than 10MB)

## How to Play

### Starting a Game

When you run the chess game, you'll see:

```
Welcome to Chess!
Commands:
  - Move: e2e4 (from square to square)
  - Help: help
  - Quit: quit

   a   b   c   d   e   f   g   h
 +---+---+---+---+---+---+---+---+
8| ♜ | ♞ | ♝ | ♛ | ♚ | ♝ | ♞ | ♜ | 8
 +---+---+---+---+---+---+---+---+
7| ♟ | ♟ | ♟ | ♟ | ♟ | ♟ | ♟ | ♟ | 7
 +---+---+---+---+---+---+---+---+
6|   |   |   |   |   |   |   |   | 6
 +---+---+---+---+---+---+---+
5|   |   |   |   |   |   |   |   | 5
 +---+---+---+---+---+---+---+---+
4|   |   |   |   |   |   |   |   | 4
 +---+---+---+---+---+---+---+---+
3|   |   |   |   |   |   |   |   | 3
 +---+---+---+---+---+---+---+---+
2| ♙ | ♙ | ♙ | ♙ | ♙ | ♙ | ♙ | ♙ | 2
 +---+---+---+---+---+---+---+---+
1| ♖ | ♘ | ♗ | ♕ | ♔ | ♗ | ♘ | ♖ | 1
 +---+---+---+---+---+---+---+---+
   a   b   c   d   e   f   g   h

Current player: White
Enter move:
```

### Making Moves

#### Move Format
Enter moves in the format `[from][to]`:
- **Example**: `e2e4` (move from e2 to e4)
- **Format**: Always 4 characters - 2 for source, 2 for destination

#### Algebraic Notation
The game uses standard chess algebraic notation:

- **Files** (columns): a, b, c, d, e, f, g, h (left to right)
- **Ranks** (rows): 1, 2, 3, 4, 5, 6, 7, 8 (bottom to top)
- **Squares**: Combination of file and rank (e.g., e4, a1, h8)

#### Examples of Moves

**Opening Moves:**
- `e2e4` - Move pawn from e2 to e4
- `d2d4` - Move pawn from d2 to d4
- `g1f3` - Move knight from g1 to f3
- `b1c3` - Move knight from b1 to c3

**Piece Moves:**
- `e1g1` - Castle kingside (king from e1 to g1)
- `e1c1` - Castle queenside (king from e1 to c1)
- `d1h5` - Move queen from d1 to h5
- `f1c4` - Move bishop from f1 to c4

### Game Commands

#### Help Command
Type `help` to see detailed help information:
```
Chess Help:
===========
Move format: [from][to] (e.g., e2e4)
Coordinates: a-h (files), 1-8 (ranks)
Examples:
  - e2e4 (pawn from e2 to e4)
  - g1f3 (knight from g1 to f3)
  - e1g1 (king from e1 to g1 - castling)

Commands:
  - help: Show this help
  - undo: Undo the last move
  - quit: Exit the game
```

#### Quit Command
Type `quit` to exit the game at any time.

#### Undo Command
Type `undo` to undo the last move made. This will:
- Restore the board to its previous state
- Switch back to the previous player's turn
- Restore all game state (castling rights, en passant, etc.)
- Display the move that was undone

**Note**: You can only undo moves that have been made. If there are no moves to undo, you'll see "No moves to undo!"

#### Perft Testing Commands
Perft (Performance Test) is a standard method for testing chess engine move generation:

- **`perft [depth]`**: Run perft test to specified depth (default depth 3)
- **`perft [depth] -b`**: Run perft test with move breakdown showing individual move counts
- **`perftsuite`**: Run standard perft test suite with known positions

**Examples**:
- `perft 1` - Count legal moves at depth 1 (should be 20 for starting position)
- `perft 2` - Count legal moves at depth 2 (should be 400 for starting position)  
- `perft 3 -b` - Show breakdown of all moves at depth 3
- `perftsuite` - Run comprehensive perft validation tests

**Perft Results** (Starting Position):
- Depth 0: 1 node
- Depth 1: 20 nodes
- Depth 2: 400 nodes
- Depth 3: 8,902 nodes
- Depth 4: 197,281 nodes

### Game Rules

#### Standard Chess Rules
This implementation follows standard chess rules:

- **Piece Movement**: All pieces move according to their standard rules
- **Pawn Movement**: 
  - Forward 1 square, or 2 squares from starting position
  - Diagonal capture only
  - En passant capture
  - Promotion to Queen when reaching the end
- **Castling**: King moves 2 squares toward rook (kingside or queenside)
- **En Passant**: Capture opponent pawn that just moved 2 squares
- **Pawn Promotion**: Pawns automatically promote to Queen

#### Game End Conditions

**Checkmate**: When a king is in check and cannot escape
- The game ends immediately
- The attacking player wins

**Stalemate**: When a player has no legal moves but is not in check
- The game ends in a draw

**Draw Conditions**:
- **Insufficient Material**: Neither player has enough pieces to checkmate
  - King vs King
  - King and Knight vs King
  - King and Bishop vs King
  - King and Bishop vs King and Bishop (same color squares)
- **Threefold Repetition**: The same board position occurs three times
- **Fifty-Move Rule**: 50 moves pass without a pawn move or capture

**Check**: When a king is under attack
- The game displays "CHECK!" message
- The player must move to get out of check

### Understanding the Display

#### Board Layout
- **White pieces** are at the bottom (ranks 1-2)
- **Black pieces** are at the top (ranks 7-8)
- **Coordinates** are shown around the board edges

#### Piece Symbols
- **White Pieces**: ♔ (King), ♕ (Queen), ♖ (Rook), ♗ (Bishop), ♘ (Knight), ♙ (Pawn)
- **Black Pieces**: ♚ (King), ♛ (Queen), ♜ (Rook), ♝ (Bishop), ♞ (Knight), ♟ (Pawn)

#### Game State Information
- **Current Player**: Shows whose turn it is
- **Check Warning**: Displays "CHECK!" when a king is in danger
- **Game Result**: Shows the outcome when the game ends

### Common Scenarios

#### Opening Game
1. Start with `e2e4` or `d2d4` for a strong opening
2. Develop knights with `g1f3` and `b1c3`
3. Castle early for king safety

#### Middle Game
- Control the center of the board
- Develop all pieces before attacking
- Look for tactical opportunities

#### End Game
- Activate your king
- Promote pawns when possible
- Use your pieces efficiently

### Troubleshooting

#### Invalid Move Messages
- **"Invalid input format"**: Check that your move is exactly 4 characters
- **"Invalid move!"**: The move violates chess rules or puts your king in check
- **"Piece not found"**: No piece exists at the source square
- **"Wrong player"**: It's not your turn or you're trying to move opponent's piece

#### Common Input Errors
- **Missing characters**: `e2e` instead of `e2e4`
- **Wrong case**: `E2E4` instead of `e2e4`
- **Invalid squares**: `i2e4` (i is not a valid file)
- **Numbers**: `e2e5` instead of `e2e4`

#### Display Issues
- **Missing piece symbols**: Ensure your terminal supports Unicode
- **Misaligned board**: Try resizing your terminal window
- **Color issues**: The game works in any terminal color scheme

### Tips for Beginners

#### Basic Strategy
1. **Control the center**: Place pieces in the center of the board
2. **Develop pieces**: Get knights and bishops into active positions
3. **Castle early**: Protect your king
4. **Don't move the same piece twice**: Develop all pieces first

#### Common Mistakes to Avoid
- Moving pawns too much in the opening
- Leaving the king in the center too long
- Moving pieces without a plan
- Not considering opponent's threats

#### Learning Resources
- Practice basic piece movements
- Learn common opening patterns
- Study endgame positions
- Analyze your games after playing

### Advanced Features

#### Move Validation
The game automatically validates:
- Piece movement rules
- Blocking pieces
- Self-check prevention
- Game state legality

#### Game State Detection
- **Check detection**: Automatically identifies when a king is in danger
- **Checkmate detection**: Ends the game when checkmate occurs
- **Stalemate detection**: Ends the game in a draw when appropriate

### Customization

#### Future Enhancements
The game is designed to be extensible. Planned features include:
- En passant capture
- Castling
- Pawn promotion
- Move history
- Save/load games
- Computer opponent
- GUI interface

### Getting Help

#### In-Game Help
- Type `help` for move format information
- Type `quit` to exit the game

#### Technical Support
- Check the `DOCS.md` file for technical details
- Review the source code for implementation details
- Ensure your system meets the requirements

### Frequently Asked Questions

**Q: Why can't I castle?**
A: Castling is not implemented in this version. It's planned for future updates.

**Q: Why can't I capture en passant?**
A: En passant capture is not implemented in this version. It's planned for future updates.

**Q: What happens when a pawn reaches the end?**
A: Pawn promotion is not implemented in this version. The pawn remains a pawn.

**Q: Can I save my game?**
A: Game saving is not implemented in this version. It's planned for future updates.

**Q: Is there a computer opponent?**
A: No computer opponent is available in this version. It's planned for future updates.

**Q: Can I play online?**
A: This is a local two-player game. Online play is not implemented.

### Conclusion

This chess game provides a solid foundation for playing chess with proper rule enforcement and a clean interface. While some advanced features are not yet implemented, the core gameplay is complete and enjoyable.

For technical details about the implementation, see the `DOCS.md` file. For the latest updates and features, check the project repository.
