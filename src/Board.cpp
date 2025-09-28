#include "Board.h"
#include <iostream>
#include <iomanip>

Board::Board() {
    squares.resize(BOARD_SIZE, std::vector<Piece*>(BOARD_SIZE, nullptr));
    
    // Initialize special move tracking
    enPassantTarget = {-1, -1};
    whiteKingMoved = false;
    blackKingMoved = false;
    whiteRookKingMoved = false;
    whiteRookQueenMoved = false;
    blackRookKingMoved = false;
    blackRookQueenMoved = false;
    
    // Initialize draw condition tracking
    moveCount = 0;
    positionHistory.clear();
    
    // Initialize move history
    moveHistory.clear();
    
    initializeBoard();
}

Board::Board(const Board& other) {
    squares.resize(BOARD_SIZE, std::vector<Piece*>(BOARD_SIZE, nullptr));
    
    // Copy all pieces (deep copy)
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (other.squares[row][col] != nullptr) {
                squares[row][col] = new Piece(*other.squares[row][col]);
            } else {
                squares[row][col] = nullptr;
            }
        }
    }
    
    // Copy special move tracking
    enPassantTarget = other.enPassantTarget;
    whiteKingMoved = other.whiteKingMoved;
    blackKingMoved = other.blackKingMoved;
    whiteRookKingMoved = other.whiteRookKingMoved;
    whiteRookQueenMoved = other.whiteRookQueenMoved;
    blackRookKingMoved = other.blackRookKingMoved;
    blackRookQueenMoved = other.blackRookQueenMoved;
    
    // Copy draw condition tracking
    moveCount = other.moveCount;
    positionHistory = other.positionHistory;
    
    // Copy move history
    moveHistory = other.moveHistory;
}

Board& Board::operator=(const Board& other) {
    if (this != &other) {
        // Clear current board
        clearBoard();
        
        // Copy all pieces (deep copy)
        for (int row = 0; row < BOARD_SIZE; row++) {
            for (int col = 0; col < BOARD_SIZE; col++) {
                if (other.squares[row][col] != nullptr) {
                    squares[row][col] = new Piece(*other.squares[row][col]);
                } else {
                    squares[row][col] = nullptr;
                }
            }
        }
        
        // Copy special move tracking
        enPassantTarget = other.enPassantTarget;
        whiteKingMoved = other.whiteKingMoved;
        blackKingMoved = other.blackKingMoved;
        whiteRookKingMoved = other.whiteRookKingMoved;
        whiteRookQueenMoved = other.whiteRookQueenMoved;
        blackRookKingMoved = other.blackRookKingMoved;
        blackRookQueenMoved = other.blackRookQueenMoved;
        
        // Copy draw condition tracking
        moveCount = other.moveCount;
        positionHistory = other.positionHistory;
        
        // Copy move history
        moveHistory = other.moveHistory;
    }
    return *this;
}

Board::~Board() {
    clearBoard();
}

void Board::initializeBoard() {
    clearBoard();
    
    // Initialize black pieces
    createPiece(PieceType::ROOK, Color::BLACK, 0, 0);
    createPiece(PieceType::KNIGHT, Color::BLACK, 0, 1);
    createPiece(PieceType::BISHOP, Color::BLACK, 0, 2);
    createPiece(PieceType::QUEEN, Color::BLACK, 0, 3);
    createPiece(PieceType::KING, Color::BLACK, 0, 4);
    createPiece(PieceType::BISHOP, Color::BLACK, 0, 5);
    createPiece(PieceType::KNIGHT, Color::BLACK, 0, 6);
    createPiece(PieceType::ROOK, Color::BLACK, 0, 7);
    
    for (int col = 0; col < BOARD_SIZE; col++) {
        createPiece(PieceType::PAWN, Color::BLACK, 1, col);
    }
    
    // Initialize white pieces
    for (int col = 0; col < BOARD_SIZE; col++) {
        createPiece(PieceType::PAWN, Color::WHITE, 6, col);
    }
    
    createPiece(PieceType::ROOK, Color::WHITE, 7, 0);
    createPiece(PieceType::KNIGHT, Color::WHITE, 7, 1);
    createPiece(PieceType::BISHOP, Color::WHITE, 7, 2);
    createPiece(PieceType::QUEEN, Color::WHITE, 7, 3);
    createPiece(PieceType::KING, Color::WHITE, 7, 4);
    createPiece(PieceType::BISHOP, Color::WHITE, 7, 5);
    createPiece(PieceType::KNIGHT, Color::WHITE, 7, 6);
    createPiece(PieceType::ROOK, Color::WHITE, 7, 7);
}

void Board::clearBoard() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (squares[row][col] != nullptr) {
                delete squares[row][col];
                squares[row][col] = nullptr;
            }
        }
    }
}

Piece* Board::getPiece(int row, int col) const {
    if (!isInBounds(row, col)) return nullptr;
    return squares[row][col];
}

void Board::setPiece(int row, int col, Piece* piece) {
    if (isInBounds(row, col)) {
        squares[row][col] = piece;
    }
}

void Board::movePiece(int fromRow, int fromCol, int toRow, int toCol, PieceType promotionType) {
    if (!isInBounds(fromRow, fromCol) || !isInBounds(toRow, toCol)) return;
    
    Piece* piece = squares[fromRow][fromCol];
    if (piece == nullptr) return;
    
    // Create move record before making the move
    Move move(fromRow, fromCol, toRow, toCol, piece->getType(), piece->getColor());
    
    // Record captured piece information
    Piece* capturedPiece = squares[toRow][toCol];
    if (capturedPiece != nullptr) {
        move.wasCapture = true;
        move.capturedType = capturedPiece->getType();
        move.capturedColor = capturedPiece->getColor();
    }
    
    // Record piece movement status
    move.pieceHadMoved = piece->getHasMoved();
    
    // Record en passant information
    move.enPassantTargetBefore = enPassantTarget;
    
    // Record castling rights
    move.whiteKingMovedBefore = whiteKingMoved;
    move.blackKingMovedBefore = blackKingMoved;
    move.whiteRookKingMovedBefore = whiteRookKingMoved;
    move.whiteRookQueenMovedBefore = whiteRookQueenMoved;
    move.blackRookKingMovedBefore = blackRookKingMoved;
    move.blackRookQueenMovedBefore = blackRookQueenMoved;
    
    // Handle en passant capture
    if (piece->getType() == PieceType::PAWN && 
        toRow == enPassantTarget.first && toCol == enPassantTarget.second) {
        move.wasEnPassant = true;
        move.enPassantCapturedRow = (piece->getColor() == Color::WHITE) ? toRow + 1 : toRow - 1;
        move.enPassantCapturedCol = toCol;
        
        // Remove the captured pawn
        if (squares[move.enPassantCapturedRow][move.enPassantCapturedCol] != nullptr) {
            delete squares[move.enPassantCapturedRow][move.enPassantCapturedCol];
            squares[move.enPassantCapturedRow][move.enPassantCapturedCol] = nullptr;
        }
    }
    
    // Handle castling
    if (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2) {
        move.wasCastling = true;
        move.wasKingsideCastling = (toCol > fromCol);
        
        // Move the rook
        if (move.wasKingsideCastling) { // Kingside castling
            move.rookFromRow = fromRow;
            move.rookFromCol = 7;
            move.rookToRow = fromRow;
            move.rookToCol = 5;
            
            Piece* rook = squares[fromRow][7];
            squares[fromRow][5] = rook;
            squares[fromRow][7] = nullptr;
        } else { // Queenside castling
            move.rookFromRow = fromRow;
            move.rookFromCol = 0;
            move.rookToRow = fromRow;
            move.rookToCol = 3;
            
            Piece* rook = squares[fromRow][0];
            squares[fromRow][3] = rook;
            squares[fromRow][0] = nullptr;
        }
    }
    
    // Handle pawn promotion
    if (piece->getType() == PieceType::PAWN && 
        ((piece->getColor() == Color::WHITE && toRow == 0) ||
         (piece->getColor() == Color::BLACK && toRow == 7))) {
        move.wasPromotion = true;
        move.promotionType = promotionType;
        delete piece;
        piece = new Piece(promotionType, piece->getColor());
    }
    
    // Check if this is a capture or pawn move (resets fifty-move rule)
    bool isCapture = (squares[toRow][toCol] != nullptr);
    bool isPawnMove = (piece->getType() == PieceType::PAWN);
    
    // Delete captured piece
    if (squares[toRow][toCol] != nullptr) {
        delete squares[toRow][toCol];
    }
    
    // Move piece
    squares[toRow][toCol] = piece;
    squares[fromRow][fromCol] = nullptr;
    
    // Mark piece as moved
    piece->setHasMoved(true);
    
    // Update move tracking for draw conditions
    if (isCapture || isPawnMove) {
        resetMoveCount();
    } else {
        incrementMoveCount();
    }
    
    // Add position to history for threefold repetition
    addPositionToHistory();
    
    // Add move to history for undo functionality
    moveHistory.push_back(move);
    
    // Update castling rights
    if (piece->getType() == PieceType::KING) {
        if (piece->getColor() == Color::WHITE) {
            whiteKingMoved = true;
        } else {
            blackKingMoved = true;
        }
    } else if (piece->getType() == PieceType::ROOK) {
        if (piece->getColor() == Color::WHITE) {
            if (fromRow == 7 && fromCol == 7) whiteRookKingMoved = true;
            if (fromRow == 7 && fromCol == 0) whiteRookQueenMoved = true;
        } else {
            if (fromRow == 0 && fromCol == 7) blackRookKingMoved = true;
            if (fromRow == 0 && fromCol == 0) blackRookQueenMoved = true;
        }
    }
    
    // Update en passant target
    if (piece->getType() == PieceType::PAWN && abs(toRow - fromRow) == 2) {
        enPassantTarget = {(fromRow + toRow) / 2, toCol};
    } else if (!(piece->getType() == PieceType::PAWN && 
                 toRow == enPassantTarget.first && toCol == enPassantTarget.second)) {
        // Clear en passant target if not using it (not an en passant capture)
        enPassantTarget = {-1, -1};
    }
}

void Board::movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    movePiece(fromRow, fromCol, toRow, toCol, PieceType::QUEEN);
}

void Board::printBoard() const {
    std::cout << "\n   a   b   c   d   e   f   g   h\n";
    std::cout << " +---+---+---+---+---+---+---+---+\n";
    
    for (int row = 0; row < BOARD_SIZE; row++) {
        std::cout << 8 - row << "|";
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (squares[row][col] != nullptr) {
                std::cout << " " << squares[row][col]->getSymbol() << " |";
            } else {
                std::cout << "   |";
            }
        }
        std::cout << " " << 8 - row << "\n";
        std::cout << " +---+---+---+---+---+---+---+---+\n";
    }
    
    std::cout << "   a   b   c   d   e   f   g   h\n\n";
}

bool Board::isInBounds(int row, int col) const {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

bool Board::isEmpty(int row, int col) const {
    return isInBounds(row, col) && squares[row][col] == nullptr;
}

bool Board::isInCheck(Color color) const {
    Piece* king = findKing(color);
    if (king == nullptr) return false;
    
    // Find king position
    int kingRow = -1, kingCol = -1;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (squares[row][col] == king) {
                kingRow = row;
                kingCol = col;
                break;
            }
        }
        if (kingRow != -1) break;
    }
    
    // Check if any opponent piece can attack the king
    Color opponentColor = (color == Color::WHITE) ? Color::BLACK : Color::WHITE;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece* piece = squares[row][col];
            if (piece != nullptr && piece->getColor() == opponentColor) {
                if (piece->isValidMove(row, col, kingRow, kingCol, squares)) {
                    return true;
                }
            }
        }
    }
    
    return false;
}

bool Board::isCheckmate(Color color) {
    if (!isInCheck(color)) return false;
    
    // Try all possible moves for this color
    for (int fromRow = 0; fromRow < BOARD_SIZE; fromRow++) {
        for (int fromCol = 0; fromCol < BOARD_SIZE; fromCol++) {
            Piece* piece = squares[fromRow][fromCol];
            if (piece != nullptr && piece->getColor() == color) {
                for (int toRow = 0; toRow < BOARD_SIZE; toRow++) {
                    for (int toCol = 0; toCol < BOARD_SIZE; toCol++) {
                        if (piece->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
                            // Simulate move
                            Piece* capturedPiece = squares[toRow][toCol];
                            squares[toRow][toCol] = piece;
                            squares[fromRow][fromCol] = nullptr;
                            
                            bool stillInCheck = isInCheck(color);
                            
                            // Restore board
                            squares[fromRow][fromCol] = piece;
                            squares[toRow][toCol] = capturedPiece;
                            
                            if (!stillInCheck) return false; // Found a valid move
                        }
                    }
                }
            }
        }
    }
    
    return true; // No valid moves found
}

bool Board::isStalemate(Color color) const {
    if (isInCheck(color)) return false;
    
    // Check if there are any legal moves
    for (int fromRow = 0; fromRow < BOARD_SIZE; fromRow++) {
        for (int fromCol = 0; fromCol < BOARD_SIZE; fromCol++) {
            Piece* piece = squares[fromRow][fromCol];
            if (piece != nullptr && piece->getColor() == color) {
                for (int toRow = 0; toRow < BOARD_SIZE; toRow++) {
                    for (int toCol = 0; toCol < BOARD_SIZE; toCol++) {
                        if (piece->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
                            return false; // Found a legal move
                        }
                    }
                }
            }
        }
    }
    
    return true; // No legal moves found
}

std::string Board::getPositionString(int row, int col) const {
    if (!isInBounds(row, col)) return "";
    return std::string(1, 'a' + col) + std::string(1, '8' - row);
}

std::pair<int, int> Board::parsePosition(const std::string& position) const {
    if (position.length() != 2) return {-1, -1};
    
    int col = position[0] - 'a';
    int row = '8' - position[1];
    
    if (!isInBounds(row, col)) return {-1, -1};
    return {row, col};
}

void Board::createPiece(PieceType type, Color color, int row, int col) {
    squares[row][col] = new Piece(type, color);
}

Piece* Board::findKing(Color color) const {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece* piece = squares[row][col];
            if (piece != nullptr && piece->getType() == PieceType::KING && piece->getColor() == color) {
                return piece;
            }
        }
    }
    return nullptr;
}

const std::vector<std::vector<Piece*>>& Board::getSquares() const {
    return squares;
}

bool Board::isValidEnPassant(int fromRow, int fromCol, int toRow, int toCol) const {
    if (enPassantTarget.first == -1) return false;
    
    Piece* piece = squares[fromRow][fromCol];
    if (!piece || piece->getType() != PieceType::PAWN) return false;
    
    // Check if moving to en passant target square
    if (toRow != enPassantTarget.first || toCol != enPassantTarget.second) return false;
    
    // Check if it's a diagonal move
    if (abs(fromCol - toCol) != 1) return false;
    
    // Check if there's an opponent pawn to capture
    int capturedRow = (piece->getColor() == Color::WHITE) ? toRow + 1 : toRow - 1;
    Piece* capturedPawn = squares[capturedRow][toCol];
    if (!capturedPawn || capturedPawn->getType() != PieceType::PAWN || 
        capturedPawn->getColor() == piece->getColor()) return false;
    
    return true;
}

bool Board::isValidCastling(Color color, bool kingside) {
    int row = (color == Color::WHITE) ? 7 : 0;
    int kingCol = 4;
    int rookCol = kingside ? 7 : 0;
    
    // Check if king and rook haven't moved
    if (color == Color::WHITE) {
        if (whiteKingMoved) return false;
        if (kingside && whiteRookKingMoved) return false;
        if (!kingside && whiteRookQueenMoved) return false;
    } else {
        if (blackKingMoved) return false;
        if (kingside && blackRookKingMoved) return false;
        if (!kingside && blackRookQueenMoved) return false;
    }
    
    // Check if king and rook are in correct positions
    Piece* king = squares[row][kingCol];
    Piece* rook = squares[row][rookCol];
    if (!king || king->getType() != PieceType::KING || king->getColor() != color) return false;
    if (!rook || rook->getType() != PieceType::ROOK || rook->getColor() != color) return false;
    
    // Check if squares between king and rook are empty
    int startCol = std::min(kingCol, rookCol) + 1;
    int endCol = std::max(kingCol, rookCol);
    for (int col = startCol; col < endCol; col++) {
        if (squares[row][col] != nullptr) return false;
    }
    
    // Check if king is not in check
    if (isInCheck(color)) return false;
    
    // Check if king would pass through or end up in check
    int kingTargetCol = kingside ? 6 : 2;
    int kingPassCol = kingside ? 5 : 3;
    
    // Simulate king move to check for check
    Piece* temp = squares[row][kingTargetCol];
    squares[row][kingTargetCol] = king;
    squares[row][kingCol] = nullptr;
    
    bool inCheck = isInCheck(color);
    
    // Restore board
    squares[row][kingCol] = king;
    squares[row][kingTargetCol] = temp;
    
    if (inCheck) return false;
    
    // Check intermediate square for kingside castling
    if (kingside) {
        temp = squares[row][kingPassCol];
        squares[row][kingPassCol] = king;
        squares[row][kingCol] = nullptr;
        
        inCheck = isInCheck(color);
        
        squares[row][kingCol] = king;
        squares[row][kingPassCol] = temp;
        
        if (inCheck) return false;
    }
    
    return true;
}

bool Board::canPromotePawn(int row, int col, Color color) const {
    Piece* piece = squares[row][col];
    if (!piece || piece->getType() != PieceType::PAWN) return false;
    
    if (color == Color::WHITE && row == 0) return true;
    if (color == Color::BLACK && row == 7) return true;
    
    return false;
}

std::pair<int, int> Board::getEnPassantTarget() const {
    return enPassantTarget;
}

void Board::setEnPassantTarget(int row, int col) {
    enPassantTarget = {row, col};
}

void Board::clearEnPassantTarget() {
    enPassantTarget = {-1, -1};
}

bool Board::isInsufficientMaterial() const {
    int whitePieces = 0, blackPieces = 0;
    int whiteKnights = 0, blackKnights = 0;
    int whiteBishops = 0, blackBishops = 0;
    
    // Count pieces for each color
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece* piece = squares[row][col];
            if (piece != nullptr) {
                if (piece->getColor() == Color::WHITE) {
                    whitePieces++;
                    if (piece->getType() == PieceType::KNIGHT) whiteKnights++;
                    if (piece->getType() == PieceType::BISHOP) whiteBishops++;
                } else {
                    blackPieces++;
                    if (piece->getType() == PieceType::KNIGHT) blackKnights++;
                    if (piece->getType() == PieceType::BISHOP) blackBishops++;
                }
            }
        }
    }
    
    // King vs King
    if (whitePieces == 1 && blackPieces == 1) return true;
    
    // King and Knight vs King
    if ((whitePieces == 2 && whiteKnights == 1 && blackPieces == 1) ||
        (blackPieces == 2 && blackKnights == 1 && whitePieces == 1)) return true;
    
    // King and Bishop vs King
    if ((whitePieces == 2 && whiteBishops == 1 && blackPieces == 1) ||
        (blackPieces == 2 && blackBishops == 1 && whitePieces == 1)) return true;
    
    // King and Bishop vs King and Bishop (same color squares)
    if (whitePieces == 2 && blackPieces == 2 && 
        whiteBishops == 1 && blackBishops == 1) {
        // Check if bishops are on same color squares
        bool sameColor = true;
        int whiteBishopSquare = -1, blackBishopSquare = -1;
        
        for (int row = 0; row < BOARD_SIZE; row++) {
            for (int col = 0; col < BOARD_SIZE; col++) {
                Piece* piece = squares[row][col];
                if (piece != nullptr && piece->getType() == PieceType::BISHOP) {
                    int squareColor = (row + col) % 2;
                    if (piece->getColor() == Color::WHITE) {
                        whiteBishopSquare = squareColor;
                    } else {
                        blackBishopSquare = squareColor;
                    }
                }
            }
        }
        
        if (whiteBishopSquare == blackBishopSquare) return true;
    }
    
    return false;
}

bool Board::isThreefoldRepetition() const {
    if (positionHistory.size() < 3) return false;
    
    std::string currentPosition = getPositionString();
    int count = 0;
    
    // Count occurrences of current position in history
    for (const std::string& position : positionHistory) {
        if (position == currentPosition) {
            count++;
        }
    }
    
    return count >= 3;
}

bool Board::isFiftyMoveRule() const {
    return moveCount >= 50;
}

std::string Board::getPositionString() const {
    std::string position = "";
    
    // Add piece positions
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece* piece = squares[row][col];
            if (piece != nullptr) {
                char pieceChar = ' ';
                switch (piece->getType()) {
                    case PieceType::PAWN: pieceChar = 'P'; break;
                    case PieceType::ROOK: pieceChar = 'R'; break;
                    case PieceType::KNIGHT: pieceChar = 'N'; break;
                    case PieceType::BISHOP: pieceChar = 'B'; break;
                    case PieceType::QUEEN: pieceChar = 'Q'; break;
                    case PieceType::KING: pieceChar = 'K'; break;
                }
                
                if (piece->getColor() == Color::BLACK) {
                    pieceChar = tolower(pieceChar);
                }
                position += pieceChar;
            } else {
                position += '.';
            }
        }
    }
    
    // Add castling rights
    position += (whiteKingMoved ? "0" : "1");
    position += (blackKingMoved ? "0" : "1");
    position += (whiteRookKingMoved ? "0" : "1");
    position += (whiteRookQueenMoved ? "0" : "1");
    position += (blackRookKingMoved ? "0" : "1");
    position += (blackRookQueenMoved ? "0" : "1");
    
    // Add en passant target
    if (enPassantTarget.first != -1) {
        position += getPositionString(enPassantTarget.first, enPassantTarget.second);
    } else {
        position += "-";
    }
    
    return position;
}

void Board::addPositionToHistory() {
    positionHistory.push_back(getPositionString());
    
    // Keep only last 100 positions to prevent memory issues
    if (positionHistory.size() > 100) {
        positionHistory.erase(positionHistory.begin());
    }
}

void Board::resetMoveCount() {
    moveCount = 0;
}

void Board::incrementMoveCount() {
    moveCount++;
}

bool Board::undoLastMove() {
    if (moveHistory.empty()) return false;
    
    Move lastMove = moveHistory.back();
    moveHistory.pop_back();
    
    // Restore the piece to its original position
    Piece* piece = squares[lastMove.toRow][lastMove.toCol];
    squares[lastMove.fromRow][lastMove.fromCol] = piece;
    squares[lastMove.toRow][lastMove.toCol] = nullptr;
    
    // Restore piece movement status
    piece->setHasMoved(lastMove.pieceHadMoved);
    
    // Restore captured piece
    if (lastMove.wasCapture) {
        Piece* capturedPiece = new Piece(lastMove.capturedType, lastMove.capturedColor);
        squares[lastMove.toRow][lastMove.toCol] = capturedPiece;
    }
    
    // Restore en passant capture
    if (lastMove.wasEnPassant) {
        Piece* capturedPawn = new Piece(PieceType::PAWN, lastMove.capturedColor);
        squares[lastMove.enPassantCapturedRow][lastMove.enPassantCapturedCol] = capturedPawn;
    }
    
    // Restore castling
    if (lastMove.wasCastling) {
        Piece* rook = squares[lastMove.rookToRow][lastMove.rookToCol];
        squares[lastMove.rookFromRow][lastMove.rookFromCol] = rook;
        squares[lastMove.rookToRow][lastMove.rookToCol] = nullptr;
    }
    
    // Restore pawn promotion
    if (lastMove.wasPromotion) {
        delete piece;
        piece = new Piece(PieceType::PAWN, lastMove.pieceColor);
        squares[lastMove.fromRow][lastMove.fromCol] = piece;
    }
    
    // Restore castling rights
    whiteKingMoved = lastMove.whiteKingMovedBefore;
    blackKingMoved = lastMove.blackKingMovedBefore;
    whiteRookKingMoved = lastMove.whiteRookKingMovedBefore;
    whiteRookQueenMoved = lastMove.whiteRookQueenMovedBefore;
    blackRookKingMoved = lastMove.blackRookKingMovedBefore;
    blackRookQueenMoved = lastMove.blackRookQueenMovedBefore;
    
    // Restore en passant target
    enPassantTarget = lastMove.enPassantTargetBefore;
    
    // Remove last position from history
    if (!positionHistory.empty()) {
        positionHistory.pop_back();
    }
    
    return true;
}

bool Board::canUndo() const {
    return !moveHistory.empty();
}

int Board::getMoveHistorySize() const {
    return moveHistory.size();
}

const Move& Board::getLastMove() const {
    static Move emptyMove(0, 0, 0, 0, PieceType::PAWN, Color::WHITE);
    if (moveHistory.empty()) return emptyMove;
    return moveHistory.back();
}

int Board::countLegalMoves(Color color) {
    int count = 0;
    
    for (int fromRow = 0; fromRow < BOARD_SIZE; fromRow++) {
        for (int fromCol = 0; fromCol < BOARD_SIZE; fromCol++) {
            Piece* piece = squares[fromRow][fromCol];
            if (piece != nullptr && piece->getColor() == color) {
                for (int toRow = 0; toRow < BOARD_SIZE; toRow++) {
                    for (int toCol = 0; toCol < BOARD_SIZE; toCol++) {
                        // Check if move is valid for the piece
                        if (piece->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
                            // Check for special moves
                            bool isSpecialMove = false;
                            
                            // Check en passant
                            if (piece->getType() == PieceType::PAWN && 
                                isValidEnPassant(fromRow, fromCol, toRow, toCol)) {
                                isSpecialMove = true;
                            }
                            
                            // Check castling
                            if (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2) {
                                bool kingside = toCol > fromCol;
                                if (isValidCastling(color, kingside)) {
                                    isSpecialMove = true;
                                }
                            }
                            
                            // For regular moves or valid special moves, check if it doesn't put king in check
                            if (!isSpecialMove || 
                                (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2)) {
                                
                                // Simulate move to check for check
                                Piece* capturedPiece = squares[toRow][toCol];
                                squares[toRow][toCol] = piece;
                                squares[fromRow][fromCol] = nullptr;
                                
                                bool inCheck = isInCheck(color);
                                
                                // Restore board
                                squares[fromRow][fromCol] = piece;
                                squares[toRow][toCol] = capturedPiece;
                                
                                if (!inCheck) {
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    return count;
}

long long Board::perft(int depth, Color color) {
    if (depth == 0) {
        return 1;
    }
    
    long long nodes = 0;
    
    for (int fromRow = 0; fromRow < BOARD_SIZE; fromRow++) {
        for (int fromCol = 0; fromCol < BOARD_SIZE; fromCol++) {
            Piece* piece = squares[fromRow][fromCol];
            if (piece != nullptr && piece->getColor() == color) {
                for (int toRow = 0; toRow < BOARD_SIZE; toRow++) {
                    for (int toCol = 0; toCol < BOARD_SIZE; toCol++) {
                        // Check if move is valid for the piece
                        if (piece->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
                            // Check for special moves
                            bool isSpecialMove = false;
                            
                            // Check en passant
                            if (piece->getType() == PieceType::PAWN && 
                                isValidEnPassant(fromRow, fromCol, toRow, toCol)) {
                                isSpecialMove = true;
                            }
                            
                            // Check castling
                            if (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2) {
                                bool kingside = toCol > fromCol;
                                if (isValidCastling(color, kingside)) {
                                    isSpecialMove = true;
                                }
                            }
                            
                            // For regular moves or valid special moves, check if it doesn't put king in check
                            if (!isSpecialMove || 
                                (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2)) {
                                
                                // Simulate move to check for check
                                Piece* capturedPiece = squares[toRow][toCol];
                                squares[toRow][toCol] = piece;
                                squares[fromRow][fromCol] = nullptr;
                                
                                bool inCheck = isInCheck(color);
                                
                                // Restore board
                                squares[fromRow][fromCol] = piece;
                                squares[toRow][toCol] = capturedPiece;
                                
                                if (!inCheck) {
                                    // Make the move temporarily for recursion
                                    Board tempBoard = *this;
                                    tempBoard.movePiece(fromRow, fromCol, toRow, toCol, PieceType::QUEEN);
                                    
                                    // Recursively count moves
                                    Color nextColor = (color == Color::WHITE) ? Color::BLACK : Color::WHITE;
                                    nodes += tempBoard.perft(depth - 1, nextColor);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    return nodes;
}

void Board::perftWithBreakdown(int depth, Color color, bool showMoves) {
    if (depth == 0) {
        std::cout << "Total: 1\n";
        return;
    }
    
    long long totalNodes = 0;
    
    for (int fromRow = 0; fromRow < BOARD_SIZE; fromRow++) {
        for (int fromCol = 0; fromCol < BOARD_SIZE; fromCol++) {
            Piece* piece = squares[fromRow][fromCol];
            if (piece != nullptr && piece->getColor() == color) {
                for (int toRow = 0; toRow < BOARD_SIZE; toRow++) {
                    for (int toCol = 0; toCol < BOARD_SIZE; toCol++) {
                        // Check if move is valid for the piece
                        if (piece->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
                            // Check for special moves
                            bool isSpecialMove = false;
                            
                            // Check en passant
                            if (piece->getType() == PieceType::PAWN && 
                                isValidEnPassant(fromRow, fromCol, toRow, toCol)) {
                                isSpecialMove = true;
                            }
                            
                            // Check castling
                            if (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2) {
                                bool kingside = toCol > fromCol;
                                if (isValidCastling(color, kingside)) {
                                    isSpecialMove = true;
                                }
                            }
                            
                            // For regular moves or valid special moves, check if it doesn't put king in check
                            if (!isSpecialMove || 
                                (piece->getType() == PieceType::KING && abs(toCol - fromCol) == 2)) {
                                
                                // Simulate move to check for check
                                Piece* capturedPiece = squares[toRow][toCol];
                                squares[toRow][toCol] = piece;
                                squares[fromRow][fromCol] = nullptr;
                                
                                bool inCheck = isInCheck(color);
                                
                                // Restore board
                                squares[fromRow][fromCol] = piece;
                                squares[toRow][toCol] = capturedPiece;
                                
                                if (!inCheck) {
                                    // Make the move temporarily for recursion
                                    Board tempBoard = *this;
                                    tempBoard.movePiece(fromRow, fromCol, toRow, toCol, PieceType::QUEEN);
                                    
                                    // Get move notation
                                    std::string moveNotation = getPositionString(fromRow, fromCol) + 
                                                              getPositionString(toRow, toCol);
                                    
                                    // Recursively count moves
                                    Color nextColor = (color == Color::WHITE) ? Color::BLACK : Color::WHITE;
                                    long long moveNodes = tempBoard.perft(depth - 1, nextColor);
                                    
                                    if (showMoves) {
                                        std::cout << moveNotation << ": " << moveNodes << "\n";
                                    }
                                    
                                    totalNodes += moveNodes;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    std::cout << "Total: " << totalNodes << "\n";
}
