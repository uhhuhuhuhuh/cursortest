# Chess Game

A simple chess game implementation in C++ with a text-based interface.

## Features

- Complete chess rule implementation
- Special moves: En passant, castling, pawn promotion
- Move undo functionality
- Perft testing for move generation validation
- Text-based user interface
- Move validation
- Check and checkmate detection
- Stalemate detection
- Draw conditions: Insufficient material, threefold repetition, fifty-move rule
- Unicode chess piece symbols

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running

```bash
./chess
```

## How to Play

1. The game starts with white pieces
2. Enter moves in the format `[from][to]` (e.g., `e2e4`)
3. Use algebraic notation:
   - Files: a-h (left to right)
   - Ranks: 1-8 (bottom to top)
4. Commands:
   - `help` - Show help information
   - `quit` - Exit the game

## Example Moves

- `e2e4` - Move pawn from e2 to e4
- `g1f3` - Move knight from g1 to f3
- `e1g1` - Castle kingside (king from e1 to g1)

## Project Structure

```
├── CMakeLists.txt    # CMake build configuration
├── README.md         # This file
├── USER_GUIDE.md     # User manual and gameplay guide
├── DOCS.md           # Technical documentation
├── include/          # Header files
│   ├── Board.h
│   ├── Game.h
│   └── Piece.h
├── src/              # Source files
│   ├── Board.cpp
│   ├── Game.cpp
│   ├── Piece.cpp
│   └── main.cpp
└── build/            # Build directory (created during build)
```

## Requirements

- C++17 compatible compiler (g++, clang++, etc.)
- CMake 3.10+
- Terminal with Unicode support (for chess piece symbols)

## Game Rules

This implementation follows standard chess rules:

- All pieces move according to their standard rules
- Pawns can move two squares on their first move
- En passant capture is not implemented
- Castling is not implemented
- Pawn promotion is not implemented
- The game ends on checkmate or stalemate

## Documentation

- **[User Guide](USER_GUIDE.md)** - Complete user manual with gameplay instructions
- **[Technical Documentation](DOCS.md)** - Detailed technical information and architecture
- **Code Comments** - Doxygen-style documentation in all source files

## Future Enhancements

- En passant capture
- Castling
- Pawn promotion
- Move history
- Save/load games
- Computer opponent
- GUI interface
