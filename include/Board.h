/**
 * @file Board.h
 * @brief Chess board management and game state validation
 * @author Chess Game Project
 * @date 2024
 */

#ifndef BOARD_H
#define BOARD_H

#include "Piece.h"
#include "Move.h"
#include <vector>
#include <string>

/**
 * @class Board
 * @brief Manages the chess board state and validates game conditions
 * 
 * This class handles:
 * - Board initialization and piece placement
 * - Move execution and validation
 * - Game state checking (check, checkmate, stalemate)
 * - Board visualization
 * - Position parsing and conversion
 */
class Board {
private:
    std::vector<std::vector<Piece*>> squares;  ///< 8x8 grid representing the chess board
    static const int BOARD_SIZE = 8;           ///< Standard chess board size
    
    // Special move tracking
    std::pair<int, int> enPassantTarget;       ///< Square where en passant capture is possible (-1,-1 if none)
    bool whiteKingMoved;                       ///< Whether white king has moved (for castling)
    bool blackKingMoved;                       ///< Whether black king has moved (for castling)
    bool whiteRookKingMoved;                   ///< Whether white kingside rook has moved
    bool whiteRookQueenMoved;                   ///< Whether white queenside rook has moved
    bool blackRookKingMoved;                   ///< Whether black kingside rook has moved
    bool blackRookQueenMoved;                  ///< Whether black queenside rook has moved
    
    // Draw condition tracking
    int moveCount;                              ///< Number of moves since last pawn move or capture
    std::vector<std::string> positionHistory;  ///< History of board positions for threefold repetition
    
    // Move history for undo functionality
    std::vector<Move> moveHistory;             ///< History of all moves made

public:
    /**
     * @brief Constructor - initializes an empty board then sets up pieces
     */
    Board();
    
    /**
     * @brief Copy constructor - creates a deep copy of the board
     * @param other Board to copy from
     */
    Board(const Board& other);
    
    /**
     * @brief Assignment operator - creates a deep copy of the board
     * @param other Board to copy from
     * @return Reference to this board
     */
    Board& operator=(const Board& other);
    
    /**
     * @brief Destructor - cleans up all piece memory
     */
    ~Board();
    
    // Board initialization
    /**
     * @brief Initialize the board with pieces in starting positions
     */
    void initializeBoard();
    
    /**
     * @brief Clear all pieces from the board and free memory
     */
    void clearBoard();
    
    // Piece management
    /**
     * @brief Get the piece at a specific board position
     * @param row Row index (0-7)
     * @param col Column index (0-7)
     * @return Pointer to piece, or nullptr if empty
     */
    Piece* getPiece(int row, int col) const;
    
    /**
     * @brief Place a piece at a specific board position
     * @param row Row index (0-7)
     * @param col Column index (0-7)
     * @param piece Pointer to piece to place
     */
    void setPiece(int row, int col, Piece* piece);
    
    /**
     * @brief Move a piece from one position to another
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param promotionType Type to promote pawn to (if applicable)
     */
    void movePiece(int fromRow, int fromCol, int toRow, int toCol, PieceType promotionType = PieceType::QUEEN);
    
    /**
     * @brief Move a piece from one position to another (legacy method)
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     */
    void movePiece(int fromRow, int fromCol, int toRow, int toCol);
    
    // Board state
    /**
     * @brief Print the current board state to console
     */
    void printBoard() const;
    
    /**
     * @brief Check if coordinates are within board bounds
     * @param row Row index to check
     * @param col Column index to check
     * @return True if coordinates are valid
     */
    bool isInBounds(int row, int col) const;
    
    /**
     * @brief Check if a board position is empty
     * @param row Row index
     * @param col Column index
     * @return True if position is empty
     */
    bool isEmpty(int row, int col) const;
    
    // Game state checks
    /**
     * @brief Check if a king is in check
     * @param color Color of the king to check
     * @return True if the king is in check
     */
    bool isInCheck(Color color) const;
    
    /**
     * @brief Check if a player is in checkmate
     * @param color Color of the player to check
     * @return True if the player is in checkmate
     */
    bool isCheckmate(Color color);
    
    /**
     * @brief Check if a player is in stalemate
     * @param color Color of the player to check
     * @return True if the player is in stalemate
     */
    bool isStalemate(Color color) const;
    
    // Utility
    /**
     * @brief Convert board coordinates to algebraic notation
     * @param row Row index (0-7)
     * @param col Column index (0-7)
     * @return Algebraic notation string (e.g., "e4")
     */
    std::string getPositionString(int row, int col) const;
    
    /**
     * @brief Parse algebraic notation to board coordinates
     * @param position Algebraic notation string (e.g., "e4")
     * @return Pair of (row, col) coordinates, (-1, -1) if invalid
     */
    std::pair<int, int> parsePosition(const std::string& position) const;
    
    // Access to squares for Game class
    /**
     * @brief Get read-only access to the board squares
     * @return Const reference to the squares vector
     */
    const std::vector<std::vector<Piece*>>& getSquares() const;
    
    // Special move methods
    /**
     * @brief Check if en passant capture is possible
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @return True if en passant capture is valid
     */
    bool isValidEnPassant(int fromRow, int fromCol, int toRow, int toCol) const;
    
    /**
     * @brief Check if castling is possible
     * @param color Color of the player
     * @param kingside True for kingside castling, false for queenside
     * @return True if castling is valid
     */
    bool isValidCastling(Color color, bool kingside);
    
    /**
     * @brief Check if pawn promotion is possible
     * @param row Row position
     * @param col Column position
     * @param color Color of the pawn
     * @return True if pawn can be promoted
     */
    bool canPromotePawn(int row, int col, Color color) const;
    
    /**
     * @brief Get the current en passant target square
     * @return Pair of (row, col) coordinates, (-1, -1) if none
     */
    std::pair<int, int> getEnPassantTarget() const;
    
    /**
     * @brief Set the en passant target square
     * @param row Row coordinate
     * @param col Column coordinate
     */
    void setEnPassantTarget(int row, int col);
    
    /**
     * @brief Clear the en passant target square
     */
    void clearEnPassantTarget();
    
    // Draw condition methods
    /**
     * @brief Check if the game is drawn due to insufficient material
     * @return True if neither player can checkmate
     */
    bool isInsufficientMaterial() const;
    
    /**
     * @brief Check if the game is drawn due to threefold repetition
     * @return True if the same position has occurred three times
     */
    bool isThreefoldRepetition() const;
    
    /**
     * @brief Check if the game is drawn due to fifty-move rule
     * @return True if 50 moves have passed without pawn move or capture
     */
    bool isFiftyMoveRule() const;
    
    /**
     * @brief Get a string representation of the current board position
     * @return String representing the board state
     */
    std::string getPositionString() const;
    
    /**
     * @brief Add current position to history for threefold repetition tracking
     */
    void addPositionToHistory();
    
    /**
     * @brief Reset move count (called after pawn move or capture)
     */
    void resetMoveCount();
    
    /**
     * @brief Increment move count (called after each move)
     */
    void incrementMoveCount();
    
    // Undo functionality
    /**
     * @brief Undo the last move made
     * @return True if a move was undone, false if no moves to undo
     */
    bool undoLastMove();
    
    /**
     * @brief Check if there are moves available to undo
     * @return True if moves can be undone
     */
    bool canUndo() const;
    
    /**
     * @brief Get the number of moves in history
     * @return Number of moves that can be undone
     */
    int getMoveHistorySize() const;
    
    /**
     * @brief Get the last move made
     * @return Reference to the last move, or empty move if none
     */
    const Move& getLastMove() const;
    
    // Perft testing functionality
    /**
     * @brief Count all legal moves for a given color
     * @param color Color of the player to count moves for
     * @return Number of legal moves
     */
    int countLegalMoves(Color color);
    
    /**
     * @brief Perform perft test (count moves at given depth)
     * @param depth Depth to search to
     * @param color Color of the player to move
     * @return Number of legal moves at given depth
     */
    long long perft(int depth, Color color);
    
    /**
     * @brief Perform perft test with move breakdown
     * @param depth Depth to search to
     * @param color Color of the player to move
     * @param showMoves Whether to show individual moves
     */
    void perftWithBreakdown(int depth, Color color, bool showMoves = false);
    
private:
    /**
     * @brief Create a piece and place it on the board
     * @param type Type of piece to create
     * @param color Color of the piece
     * @param row Row position
     * @param col Column position
     */
    void createPiece(PieceType type, Color color, int row, int col);
    
    /**
     * @brief Find the king of a specific color
     * @param color Color of the king to find
     * @return Pointer to the king piece, or nullptr if not found
     */
    Piece* findKing(Color color) const;
};

#endif // BOARD_H
