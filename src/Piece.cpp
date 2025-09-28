#include "Piece.h"
#include <iostream>

Piece::Piece(PieceType type, Color color) : type(type), color(color), hasMoved(false) {}

PieceType Piece::getType() const {
    return type;
}

Color Piece::getColor() const {
    return color;
}

bool Piece::getHasMoved() const {
    return hasMoved;
}

void Piece::setHasMoved(bool moved) {
    hasMoved = moved;
}

std::string Piece::getSymbol() const {
    std::string symbols[] = {"♟", "♜", "♞", "♝", "♛", "♚"};
    std::string whiteSymbols[] = {"♙", "♖", "♘", "♗", "♕", "♔"};
    
    int index = static_cast<int>(type);
    return (color == Color::WHITE) ? whiteSymbols[index] : symbols[index];
}

std::string Piece::getName() const {
    std::string names[] = {"Pawn", "Rook", "Knight", "Bishop", "Queen", "King"};
    return names[static_cast<int>(type)];
}

bool Piece::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    // Basic bounds checking
    if (toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8) {
        return false;
    }
    
    // Can't move to the same position
    if (fromRow == toRow && fromCol == toCol) {
        return false;
    }
    
    // Can't capture own piece
    Piece* targetPiece = board[toRow][toCol];
    if (targetPiece && targetPiece->getColor() == color) {
        return false;
    }
    
    // Piece-specific movement validation
    switch (type) {
        case PieceType::PAWN:
            return isValidPawnMove(fromRow, fromCol, toRow, toCol, board);
        case PieceType::ROOK:
            return isValidRookMove(fromRow, fromCol, toRow, toCol, board);
        case PieceType::KNIGHT:
            return isValidKnightMove(fromRow, fromCol, toRow, toCol, board);
        case PieceType::BISHOP:
            return isValidBishopMove(fromRow, fromCol, toRow, toCol, board);
        case PieceType::QUEEN:
            return isValidQueenMove(fromRow, fromCol, toRow, toCol, board);
        case PieceType::KING:
            return isValidKingMove(fromRow, fromCol, toRow, toCol, board);
        default:
            return false;
    }
}

bool Piece::isValidPawnMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    int direction = (color == Color::WHITE) ? -1 : 1;
    int startRow = (color == Color::WHITE) ? 6 : 1;
    
    // Forward move
    if (fromCol == toCol) {
        if (board[toRow][toCol] != nullptr) return false; // Can't capture forward
        
        if (fromRow + direction == toRow) return true; // One square forward
        if (fromRow == startRow && fromRow + 2 * direction == toRow) return true; // Two squares from start
    }
    
    // Diagonal capture
    if (abs(fromCol - toCol) == 1 && fromRow + direction == toRow) {
        return board[toRow][toCol] != nullptr; // Must capture
    }
    
    return false;
}

bool Piece::isValidRookMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    // Must move in straight line
    if (fromRow != toRow && fromCol != toCol) return false;
    
    // Check for pieces in the path
    int rowStep = (toRow > fromRow) ? 1 : (toRow < fromRow) ? -1 : 0;
    int colStep = (toCol > fromCol) ? 1 : (toCol < fromCol) ? -1 : 0;
    
    int currentRow = fromRow + rowStep;
    int currentCol = fromCol + colStep;
    
    while (currentRow != toRow || currentCol != toCol) {
        if (board[currentRow][currentCol] != nullptr) return false;
        currentRow += rowStep;
        currentCol += colStep;
    }
    
    return true;
}

bool Piece::isValidKnightMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    int rowDiff = abs(toRow - fromRow);
    int colDiff = abs(toCol - fromCol);
    
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}

bool Piece::isValidBishopMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    // Must move diagonally
    if (abs(toRow - fromRow) != abs(toCol - fromCol)) return false;
    
    // Check for pieces in the path
    int rowStep = (toRow > fromRow) ? 1 : -1;
    int colStep = (toCol > fromCol) ? 1 : -1;
    
    int currentRow = fromRow + rowStep;
    int currentCol = fromCol + colStep;
    
    while (currentRow != toRow && currentCol != toCol) {
        if (board[currentRow][currentCol] != nullptr) return false;
        currentRow += rowStep;
        currentCol += colStep;
    }
    
    return true;
}

bool Piece::isValidQueenMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    // Queen combines rook and bishop moves
    return isValidRookMove(fromRow, fromCol, toRow, toCol, board) || 
           isValidBishopMove(fromRow, fromCol, toRow, toCol, board);
}

bool Piece::isValidKingMove(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board) const {
    int rowDiff = abs(toRow - fromRow);
    int colDiff = abs(toCol - fromCol);
    
    // Normal king move (one square in any direction)
    if (rowDiff <= 1 && colDiff <= 1) {
        return true;
    }
    
    // Castling move (king moves 2 squares horizontally)
    if (rowDiff == 0 && colDiff == 2) {
        // This is a castling move - validation will be done in Board class
        return true;
    }
    
    return false;
}

bool Piece::isValidEnPassant(int fromRow, int fromCol, int toRow, int toCol, const std::vector<std::vector<Piece*>>& board, const std::pair<int, int>& enPassantTarget) const {
    if (type != PieceType::PAWN) return false;
    if (enPassantTarget.first == -1) return false;
    
    // Check if moving to en passant target square
    if (toRow != enPassantTarget.first || toCol != enPassantTarget.second) return false;
    
    // Check if it's a diagonal move
    if (abs(fromCol - toCol) != 1) return false;
    
    // Check if there's an opponent pawn to capture
    int capturedRow = (color == Color::WHITE) ? toRow + 1 : toRow - 1;
    Piece* capturedPawn = board[capturedRow][toCol];
    if (!capturedPawn || capturedPawn->getType() != PieceType::PAWN || 
        capturedPawn->getColor() == color) return false;
    
    return true;
}
