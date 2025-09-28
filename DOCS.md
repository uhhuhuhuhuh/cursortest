# Chess Game - Technical Documentation

## Overview

This document provides detailed technical information about the chess game implementation, including architecture, design decisions, and implementation details.

## Architecture

### Class Hierarchy

```
Game
├── Board
│   └── Piece (multiple instances)
│       ├── Pawn
│       ├── Rook
│       ├── Knight
│       ├── Bishop
│       ├── Queen
│       └── King
```

### Core Components

#### 1. Piece Class (`Piece.h/cpp`)
- **Purpose**: Represents individual chess pieces with movement validation
- **Key Features**:
  - Piece type and color identification
  - Movement validation for all piece types
  - Unicode symbol representation
  - Move tracking for special rules

#### 2. Board Class (`Board.h/cpp`)
- **Purpose**: Manages the 8x8 chess board and game state
- **Key Features**:
  - Board initialization and piece placement
  - Move execution and validation
  - Game state checking (check, checkmate, stalemate)
  - Board visualization
  - Position parsing (algebraic notation ↔ coordinates)

#### 3. Game Class (`Game.h/cpp`)
- **Purpose**: Orchestrates the game flow and user interaction
- **Key Features**:
  - Game initialization and setup
  - User input processing
  - Turn management
  - Game end detection

## Data Structures

### Board Representation
```cpp
std::vector<std::vector<Piece*>> squares;  // 8x8 grid
```
- **Coordinates**: (0,0) = top-left (a8), (7,7) = bottom-right (h1)
- **Memory Management**: Board owns all piece objects, deletes them in destructor

### Position System
- **Internal**: Row/column indices (0-7)
- **External**: Algebraic notation (a1-h8)
- **Conversion**: `parsePosition()` and `getPositionString()`

## Movement Validation

### Piece Movement Rules

#### Pawn
- Forward movement: 1 square (2 squares from starting position)
- Diagonal capture only
- Direction depends on color (white: up, black: down)

#### Rook
- Horizontal and vertical movement
- Cannot jump over pieces
- Path validation checks for blocking pieces

#### Knight
- L-shaped movement (2+1 squares)
- Can jump over pieces
- No path validation needed

#### Bishop
- Diagonal movement
- Cannot jump over pieces
- Path validation checks for blocking pieces

#### Queen
- Combines rook and bishop movement
- Uses `isValidRookMove()` and `isValidBishopMove()`

#### King
- One square in any direction
- No path validation needed

### Move Validation Process

1. **Basic Validation**:
   - Check bounds
   - Verify piece exists
   - Ensure piece belongs to current player
   - Check destination (no self-capture)

2. **Piece-Specific Validation**:
   - Call appropriate `isValid*Move()` method
   - Validate piece movement rules
   - Check for blocking pieces (rook, bishop, queen)

3. **Game State Validation**:
   - Simulate move
   - Check if move puts own king in check
   - Restore board state
   - Reject move if king would be in check

## Game State Management

### Check Detection
```cpp
bool Board::isInCheck(Color color) const
```
- Finds the king of the specified color
- Checks if any opponent piece can attack the king
- Uses piece movement validation

### Checkmate Detection
```cpp
bool Board::isCheckmate(Color color)
```
- Must be in check
- Try all possible moves for the color
- If no move can escape check, it's checkmate

### Stalemate Detection
```cpp
bool Board::isStalemate(Color color) const
```
- Must NOT be in check
- Check if any legal moves exist
- If no legal moves, it's stalemate

## Input Processing

### Move Format
- **Format**: `[from][to]` (e.g., "e2e4")
- **Validation**: 4 characters, valid algebraic notation
- **Parsing**: Split into source and destination positions

### Commands
- `help`: Display help information
- `quit`: Exit the game

## Error Handling

### Input Validation
- Format validation (4 characters, valid coordinates)
- Move validation (piece exists, belongs to player, legal move)
- Game state validation (no self-check)

### Error Messages
- Clear, user-friendly error messages
- Guidance on correct input format
- Help system for user assistance

## Memory Management

### Ownership
- **Board**: Owns all piece objects
- **Game**: Owns the board
- **Destructors**: Proper cleanup to prevent memory leaks

### RAII Principles
- Constructor initializes resources
- Destructor cleans up resources
- Exception-safe design

## Performance Considerations

### Move Validation
- O(n) for path validation (rook, bishop, queen)
- O(1) for simple moves (pawn, knight, king)
- Efficient check detection using piece movement validation

### Board Representation
- Direct array access for piece lookup
- No unnecessary copying of board state
- Minimal memory overhead

## Extensibility

### Adding New Features
- **En Passant**: Add to pawn movement validation
- **Castling**: Add to king movement validation
- **Pawn Promotion**: Extend move execution
- **Move History**: Add to Game class
- **AI Player**: Implement in Game class

### Design Patterns
- **Strategy Pattern**: Different movement validation per piece type
- **Command Pattern**: Move execution and validation
- **Observer Pattern**: Game state changes (future enhancement)

## Testing Considerations

### Unit Testing
- Piece movement validation
- Board state management
- Game flow logic

### Integration Testing
- Complete game scenarios
- Edge cases (checkmate, stalemate)
- Input validation

### Test Cases
- Valid moves for each piece type
- Invalid moves (blocked, self-capture, etc.)
- Check and checkmate scenarios
- Input format validation

## Future Enhancements

### Planned Features
1. **En Passant Capture**
2. **Castling**
3. **Pawn Promotion**
4. **Move History**
5. **Save/Load Games**
6. **Computer Opponent**
7. **GUI Interface**

### Technical Improvements
1. **Move Generation Optimization**
2. **Position Evaluation**
3. **Opening Book**
4. **Endgame Tablebase**
5. **Multi-threading Support**

## Dependencies

### System Requirements
- C++17 compatible compiler
- CMake 3.10+
- Terminal with Unicode support

### External Libraries
- None (pure C++ standard library)

## Build System

### CMake Configuration
- C++17 standard
- Debug symbols enabled
- Warning flags: `-Wall -Wextra -Wpedantic`
- Include directories: `include/`

### Compilation
```bash
mkdir build
cd build
cmake ..
make
```

## Code Style

### Naming Conventions
- **Classes**: PascalCase (`Piece`, `Board`, `Game`)
- **Functions**: camelCase (`isValidMove`, `getPiece`)
- **Variables**: camelCase (`currentPlayer`, `gameOver`)
- **Constants**: UPPER_CASE (`BOARD_SIZE`)

### Documentation
- Doxygen-style comments
- File headers with purpose and author
- Function documentation with parameters and return values
- Inline comments for complex logic

## Security Considerations

### Input Validation
- Strict input format validation
- Bounds checking for all array access
- No buffer overflow vulnerabilities

### Memory Safety
- RAII for automatic cleanup
- No raw pointers in public interface
- Exception-safe operations
