/**
 * @file Move.h
 * @brief Chess move representation and history tracking
 * @author Chess Game Project
 * @date 2024
 */

#ifndef MOVE_H
#define MOVE_H

#include "Piece.h"
#include <string>

/**
 * @struct Move
 * @brief Represents a complete chess move with all necessary information for undoing
 *
 * This structure contains all the information needed to:
 * - Display the move in algebraic notation
 * - Undo the move completely
 * - Track special move states
 */
struct Move {
    // Basic move information
    int fromRow, fromCol;           ///< Source position
    int toRow, toCol;               ///< Destination position
    PieceType pieceType;            ///< Type of piece that moved
    Color pieceColor;               ///< Color of piece that moved
    
    // Capture information
    bool wasCapture;                ///< Whether a piece was captured
    PieceType capturedType;         ///< Type of captured piece (if any)
    Color capturedColor;            ///< Color of captured piece (if any)
    
    // Special move information
    bool wasEnPassant;              ///< Whether this was an en passant capture
    int enPassantCapturedRow;       ///< Row of pawn captured by en passant
    int enPassantCapturedCol;       ///< Column of pawn captured by en passant
    
    bool wasCastling;               ///< Whether this was a castling move
    bool wasKingsideCastling;       ///< True for kingside, false for queenside
    int rookFromRow, rookFromCol;    ///< Rook's original position
    int rookToRow, rookToCol;       ///< Rook's new position
    
    bool wasPromotion;               ///< Whether this was a pawn promotion
    PieceType promotionType;        ///< Type promoted to
    
    // State tracking
    bool pieceHadMoved;             ///< Whether piece had moved before this move
    std::pair<int, int> enPassantTargetBefore; ///< En passant target before move
    bool whiteKingMovedBefore;       ///< White king moved status before
    bool blackKingMovedBefore;       ///< Black king moved status before
    bool whiteRookKingMovedBefore;   ///< White kingside rook moved status before
    bool whiteRookQueenMovedBefore;  ///< White queenside rook moved status before
    bool blackRookKingMovedBefore;   ///< Black kingside rook moved status before
    bool blackRookQueenMovedBefore; ///< Black queenside rook moved status before
    
    /**
     * @brief Constructor for a basic move
     * @param fromRow Source row
     * @param fromCol Source column
     * @param toRow Destination row
     * @param toCol Destination column
     * @param pieceType Type of piece moving
     * @param pieceColor Color of piece moving
     */
    Move(int fromRow, int fromCol, int toRow, int toCol, 
         PieceType pieceType, Color pieceColor);
    
    /**
     * @brief Get algebraic notation representation of the move
     * @return String in algebraic notation (e.g., "e2e4", "O-O", "exd5")
     */
    std::string getAlgebraicNotation() const;
    
    /**
     * @brief Get the move count for fifty-move rule tracking
     * @return True if this move should reset the fifty-move counter
     */
    bool shouldResetMoveCount() const;
};

#endif // MOVE_H
