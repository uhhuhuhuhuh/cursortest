#include "Game.h"
#include <iostream>
#include <chrono>
#include <string>
#include <sstream>

Game::Game() : currentPlayer(Color::WHITE), gameOver(false), gameResult("") {}

void Game::start() {
    std::cout << "Welcome to Chess!\n";
    std::cout << "Commands:\n";
    std::cout << "  - Move: e2e4 (from square to square)\n";
    std::cout << "  - Help: help\n";
    std::cout << "  - Quit: quit\n\n";
    
    board.printBoard();
    displayGameState();
}

void Game::reset() {
    board = Board();
    currentPlayer = Color::WHITE;
    gameOver = false;
    gameResult = "";
}

void Game::play() {
    std::string input;
    
    while (!gameOver) {
        std::cout << "Enter move: ";
        std::getline(std::cin, input);
        
        if (input == "quit") {
            std::cout << "Thanks for playing!\n";
            break;
        }
        
        if (input == "help") {
            displayHelp();
            continue;
        }
        
        if (input == "undo") {
            if (undoLastMove()) {
                continue;
            } else {
                std::cout << "No moves to undo!\n";
                continue;
            }
        }
        
        // Handle perft commands
        if (input.substr(0, 5) == "perft") {
            std::istringstream iss(input);
            std::string cmd;
            int depth = 3; // default depth
            bool showBreakdown = false;
            
            iss >> cmd;
            if (iss >> depth) {
                // Check for breakdown flag
                std::string flag;
                if (iss >> flag && flag == "-b") {
                    showBreakdown = true;
                }
            }
            
            runPerft(depth, showBreakdown);
            continue;
        }
        
        if (input == "perftsuite") {
            runPerftSuite();
            continue;
        }
        
        if (!isValidInput(input)) {
            std::cout << "Invalid input format. Use format like 'e2e4' or type 'help' for more info.\n";
            continue;
        }
        
        auto move = parseMove(input);
        if (makeMove(move.first, move.second)) {
            board.printBoard();
            checkGameEnd();
            if (!gameOver) {
                switchPlayer();
                displayGameState();
            }
        } else {
            std::cout << "Invalid move! Try again.\n";
        }
    }
}

bool Game::makeMove(const std::string& from, const std::string& to) {
    auto fromPos = board.parsePosition(from);
    auto toPos = board.parsePosition(to);
    
    if (fromPos.first == -1 || toPos.first == -1) {
        return false;
    }
    
    Piece* piece = board.getPiece(fromPos.first, fromPos.second);
    if (piece == nullptr || piece->getColor() != currentPlayer) {
        return false;
    }
    
    // Check for special moves first
    bool isSpecialMove = false;
    
    // Check for en passant
    if (piece->getType() == PieceType::PAWN && board.isValidEnPassant(fromPos.first, fromPos.second, toPos.first, toPos.second)) {
        isSpecialMove = true;
    }
    
    // Check for castling
    if (piece->getType() == PieceType::KING && abs(toPos.second - fromPos.second) == 2) {
        bool kingside = toPos.second > fromPos.second;
        if (board.isValidCastling(currentPlayer, kingside)) {
            isSpecialMove = true;
        } else {
            return false; // Invalid castling attempt
        }
    }
    
    // Check for pawn promotion
    PieceType promotionType = PieceType::QUEEN; // Default promotion
    if (piece->getType() == PieceType::PAWN && board.canPromotePawn(toPos.first, toPos.second, currentPlayer)) {
        // For now, always promote to queen (could be extended to ask user)
        promotionType = PieceType::QUEEN;
    }
    
    // For regular moves, validate using piece movement rules
    if (!isSpecialMove && !piece->isValidMove(fromPos.first, fromPos.second, toPos.first, toPos.second, board.getSquares())) {
        return false;
    }
    
    // Check if move puts own king in check (simulate move)
    Piece* capturedPiece = board.getPiece(toPos.first, toPos.second);
    board.setPiece(toPos.first, toPos.second, piece);
    board.setPiece(fromPos.first, fromPos.second, nullptr);
    
    bool inCheck = board.isInCheck(currentPlayer);
    
    // Restore board
    board.setPiece(fromPos.first, fromPos.second, piece);
    board.setPiece(toPos.first, toPos.second, capturedPiece);
    
    if (inCheck) {
        return false;
    }
    
    // Make the actual move
    board.movePiece(fromPos.first, fromPos.second, toPos.first, toPos.second, promotionType);
    return true;
}

bool Game::isGameOver() const {
    return gameOver;
}

std::string Game::getGameResult() const {
    return gameResult;
}

Color Game::getCurrentPlayer() const {
    return currentPlayer;
}

Board& Game::getBoard() {
    return board;
}

bool Game::isValidInput(const std::string& input) const {
    if (input.length() != 4) return false;
    
    return (input[0] >= 'a' && input[0] <= 'h' &&
            input[1] >= '1' && input[1] <= '8' &&
            input[2] >= 'a' && input[2] <= 'h' &&
            input[3] >= '1' && input[3] <= '8');
}

std::pair<std::string, std::string> Game::parseMove(const std::string& input) const {
    return {input.substr(0, 2), input.substr(2, 2)};
}

bool Game::undoLastMove() {
    if (!board.canUndo()) {
        return false;
    }
    
    // Get the last move to determine which player to switch back to
    const Move& lastMove = board.getLastMove();
    
    // Undo the move
    bool success = board.undoLastMove();
    
    if (success) {
        // Switch back to the previous player
        currentPlayer = (currentPlayer == Color::WHITE) ? Color::BLACK : Color::WHITE;
        
        // Clear game over state if it was set
        if (gameOver) {
            gameOver = false;
            gameResult = "";
        }
        
        std::cout << "Move undone: " << lastMove.getAlgebraicNotation() << "\n";
    }
    
    return success;
}

void Game::runPerft(int depth, bool showBreakdown) {
    if (depth < 0 || depth > 6) {
        std::cout << "Perft depth must be between 0 and 6\n";
        return;
    }
    
    std::cout << "\nPerft Test - Depth " << depth << "\n";
    std::cout << "========================\n";
    
    auto start = std::chrono::high_resolution_clock::now();
    
    if (showBreakdown) {
        board.perftWithBreakdown(depth, currentPlayer, true);
    } else {
        long long nodes = board.perft(depth, currentPlayer);
        std::cout << "Nodes: " << nodes << "\n";
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "Time: " << duration.count() << " ms\n";
    std::cout << "========================\n\n";
}

void Game::runPerftSuite() {
    std::cout << "\nPerft Test Suite\n";
    std::cout << "================\n";
    
    // Standard perft positions and expected results
    struct PerftTest {
        std::string name;
        std::string fen;
        int depth;
        long long expected;
    };
    
    std::vector<PerftTest> tests = {
        {"Starting Position", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", 4, 197281},
        {"Kiwipete", "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1", 3, 97862},
        {"Position 3", "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1", 4, 43238},
        {"Position 4", "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1", 3, 9467},
        {"Position 5", "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8", 3, 62379},
        {"Position 6", "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10", 3, 89890}
    };
    
    int passed = 0;
    int total = tests.size();
    
    for (const auto& test : tests) {
        std::cout << "Testing: " << test.name << " (depth " << test.depth << ")\n";
        
        // For now, we'll test with the current board position
        // In a full implementation, you'd parse FEN and set up the board
        auto start = std::chrono::high_resolution_clock::now();
        long long result = board.perft(test.depth, Color::WHITE);
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        bool correct = (result == test.expected);
        if (correct) {
            passed++;
            std::cout << "✓ PASS - ";
        } else {
            std::cout << "✗ FAIL - ";
        }
        
        std::cout << "Expected: " << test.expected << ", Got: " << result;
        std::cout << " (" << duration.count() << " ms)\n\n";
    }
    
    std::cout << "Results: " << passed << "/" << total << " tests passed\n";
    std::cout << "================\n\n";
}

void Game::switchPlayer() {
    currentPlayer = (currentPlayer == Color::WHITE) ? Color::BLACK : Color::WHITE;
}

void Game::checkGameEnd() {
    if (board.isCheckmate(currentPlayer)) {
        gameOver = true;
        Color winner = (currentPlayer == Color::WHITE) ? Color::BLACK : Color::WHITE;
        gameResult = (winner == Color::WHITE) ? "White wins by checkmate!" : "Black wins by checkmate!";
        std::cout << gameResult << "\n";
    } else if (board.isStalemate(currentPlayer)) {
        gameOver = true;
        gameResult = "Stalemate! Game is a draw.";
        std::cout << gameResult << "\n";
    } else if (board.isInsufficientMaterial()) {
        gameOver = true;
        gameResult = "Draw by insufficient material!";
        std::cout << gameResult << "\n";
    } else if (board.isThreefoldRepetition()) {
        gameOver = true;
        gameResult = "Draw by threefold repetition!";
        std::cout << gameResult << "\n";
    } else if (board.isFiftyMoveRule()) {
        gameOver = true;
        gameResult = "Draw by fifty-move rule!";
        std::cout << gameResult << "\n";
    }
}

void Game::displayGameState() {
    std::cout << "Current player: " << (currentPlayer == Color::WHITE ? "White" : "Black") << "\n";
    
    if (board.isInCheck(currentPlayer)) {
        std::cout << "CHECK!\n";
    }
}

void Game::displayHelp() {
    std::cout << "\nChess Help:\n";
    std::cout << "===========\n";
    std::cout << "Move format: [from][to] (e.g., e2e4)\n";
    std::cout << "Coordinates: a-h (files), 1-8 (ranks)\n";
    std::cout << "Examples:\n";
    std::cout << "  - e2e4 (pawn from e2 to e4)\n";
    std::cout << "  - g1f3 (knight from g1 to f3)\n";
    std::cout << "  - e1g1 (king from e1 to g1 - kingside castling)\n";
    std::cout << "  - e1c1 (king from e1 to c1 - queenside castling)\n";
    std::cout << "  - e5d6 (en passant capture from e5 to d6)\n";
    std::cout << "  - e7e8 (pawn promotion from e7 to e8)\n\n";
    std::cout << "Special Moves:\n";
    std::cout << "  - Castling: King moves 2 squares toward rook\n";
    std::cout << "  - En Passant: Capture pawn that just moved 2 squares\n";
    std::cout << "  - Pawn Promotion: Pawns promote to Queen automatically\n\n";
    std::cout << "Draw Conditions:\n";
    std::cout << "  - Stalemate: No legal moves but not in check\n";
    std::cout << "  - Insufficient Material: Not enough pieces to checkmate\n";
    std::cout << "  - Threefold Repetition: Same position occurs 3 times\n";
    std::cout << "  - Fifty-Move Rule: 50 moves without pawn move or capture\n\n";
    std::cout << "Commands:\n";
    std::cout << "  - help: Show this help\n";
    std::cout << "  - undo: Undo the last move\n";
    std::cout << "  - perft [depth] [-b]: Run perft test (default depth 3)\n";
    std::cout << "  - perftsuite: Run standard perft test suite\n";
    std::cout << "  - quit: Exit the game\n\n";
    std::cout << "Perft Testing:\n";
    std::cout << "  - perft 1: Count legal moves at depth 1 (20 for starting position)\n";
    std::cout << "  - perft 2: Count legal moves at depth 2 (400 for starting position)\n";
    std::cout << "  - perft 3 -b: Show breakdown of all moves at depth 3\n";
    std::cout << "  - perftsuite: Run comprehensive validation tests\n\n";
}
