#include "Move.h"
#include <sstream>

Move::Move(int fromRow, int fromCol, int toRow, int toCol, 
           PieceType pieceType, Color pieceColor)
    : fromRow(fromRow), fromCol(fromCol), toRow(toRow), toCol(toCol),
      pieceType(pieceType), pieceColor(pieceColor),
      wasCapture(false), capturedType(PieceType::PAWN), capturedColor(Color::WHITE),
      wasEnPassant(false), enPassantCapturedRow(-1), enPassantCapturedCol(-1),
      wasCastling(false), wasKingsideCastling(false),
      rookFromRow(-1), rookFromCol(-1), rookToRow(-1), rookToCol(-1),
      wasPromotion(false), promotionType(PieceType::QUEEN),
      pieceHadMoved(false), enPassantTargetBefore({-1, -1}),
      whiteKingMovedBefore(false), blackKingMovedBefore(false),
      whiteRookKingMovedBefore(false), whiteRookQueenMovedBefore(false),
      blackRookKingMovedBefore(false), blackRookQueenMovedBefore(false) {
}

std::string Move::getAlgebraicNotation() const {
    std::stringstream ss;
    
    // Convert coordinates to algebraic notation
    char fromFile = 'a' + fromCol;
    char fromRank = '8' - fromRow;
    char toFile = 'a' + toCol;
    char toRank = '8' - toRow;
    
    if (wasCastling) {
        return wasKingsideCastling ? "O-O" : "O-O-O";
    }
    
    // Add piece symbol for non-pawn moves
    if (pieceType != PieceType::PAWN) {
        switch (pieceType) {
            case PieceType::ROOK: ss << "R"; break;
            case PieceType::KNIGHT: ss << "N"; break;
            case PieceType::BISHOP: ss << "B"; break;
            case PieceType::QUEEN: ss << "Q"; break;
            case PieceType::KING: ss << "K"; break;
            default: break;
        }
    }
    
    // Add source square for disambiguation (simplified)
    ss << fromFile << fromRank;
    
    // Add capture indicator
    if (wasCapture) {
        ss << "x";
    }
    
    // Add destination square
    ss << toFile << toRank;
    
    // Add promotion
    if (wasPromotion) {
        switch (promotionType) {
            case PieceType::ROOK: ss << "=R"; break;
            case PieceType::KNIGHT: ss << "=N"; break;
            case PieceType::BISHOP: ss << "=B"; break;
            case PieceType::QUEEN: ss << "=Q"; break;
            default: break;
        }
    }
    
    return ss.str();
}

bool Move::shouldResetMoveCount() const {
    return pieceType == PieceType::PAWN || wasCapture;
}
