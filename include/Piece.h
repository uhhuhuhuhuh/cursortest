/**
 * @file Piece.h
 * @brief Chess piece definitions and movement validation
 * @author Chess Game Project
 * @date 2024
 */

#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <vector>

/**
 * @enum PieceType
 * @brief Enumeration of all chess piece types
 */
enum class PieceType {
    PAWN,    ///< Pawn piece
    ROOK,    ///< Rook piece (castle)
    KNIGHT,  ///< Knight piece (horse)
    BISHOP,  ///< Bishop piece
    QUEEN,   ///< Queen piece
    KING     ///< King piece
};

/**
 * @enum Color
 * @brief Enumeration of piece colors
 */
enum class Color {
    WHITE,   ///< White pieces
    BLACK    ///< Black pieces
};

/**
 * @class Piece
 * @brief Represents a chess piece with type, color, and movement capabilities
 * 
 * This class encapsulates all chess piece functionality including:
 * - Piece type and color identification
 * - Movement validation for all piece types
 * - Visual representation (Unicode symbols)
 * - Move tracking (for special rules like castling)
 */
class Piece {
private:
    PieceType type;     ///< The type of chess piece
    Color color;        ///< The color of the piece (white or black)
    bool hasMoved;      ///< Whether the piece has moved (used for castling, pawn double-move)

public:
    /**
     * @brief Constructor for a chess piece
     * @param type The type of piece to create
     * @param color The color of the piece
     */
    Piece(PieceType type, Color color);
    
    // Getters
    /**
     * @brief Get the piece type
     * @return The type of this piece
     */
    PieceType getType() const;
    
    /**
     * @brief Get the piece color
     * @return The color of this piece
     */
    Color getColor() const;
    
    /**
     * @brief Check if the piece has moved
     * @return True if the piece has moved at least once
     */
    bool getHasMoved() const;
    
    // Setters
    /**
     * @brief Set the moved status of the piece
     * @param moved Whether the piece has moved
     */
    void setHasMoved(bool moved);
    
    // Utility functions
    /**
     * @brief Get the Unicode symbol for this piece
     * @return Unicode string representing the piece
     */
    std::string getSymbol() const;
    
    /**
     * @brief Get the name of this piece
     * @return String name of the piece (e.g., "Pawn", "Rook")
     */
    std::string getName() const;
    
    // Movement validation
    /**
     * @brief Validate if a move is legal for this piece
     * @param fromRow Source row (0-7)
     * @param fromCol Source column (0-7)
     * @param toRow Destination row (0-7)
     * @param toCol Destination column (0-7)
     * @param board Current board state
     * @return True if the move is valid for this piece type
     */
    virtual bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    // Individual piece movement validation
    /**
     * @brief Validate pawn movement
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @return True if the pawn move is valid
     */
    bool isValidPawnMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    /**
     * @brief Validate rook movement
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @return True if the rook move is valid
     */
    bool isValidRookMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    /**
     * @brief Validate knight movement
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @return True if the knight move is valid
     */
    bool isValidKnightMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    /**
     * @brief Validate bishop movement
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @return True if the bishop move is valid
     */
    bool isValidBishopMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    /**
     * @brief Validate queen movement
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @return True if the queen move is valid
     */
    bool isValidQueenMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    /**
     * @brief Validate king movement
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @return True if the king move is valid
     */
    bool isValidKingMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const;
    
    /**
     * @brief Validate en passant capture
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param board Current board state
     * @param enPassantTarget En passant target square
     * @return True if en passant capture is valid
     */
    bool isValidEnPassant(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board, const std::pair<int, int>& enPassantTarget) const;
    
    /**
     * @brief Virtual destructor
     */
    virtual ~Piece() = default;
};

#endif // PIECE_H
