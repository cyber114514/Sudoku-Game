#include <iostream>
#include <vector>
#include <cassert>
#include <string>

class TestableGame {
private:
    static const int SIZE = 9;
    static const int EMPTY = 0;
    std::vector<std::vector<int>> board;
    std::vector<std::vector<int>> solution;

public:
    TestableGame() {
        board.resize(SIZE, std::vector<int>(SIZE, EMPTY));
        solution.resize(SIZE, std::vector<int>(SIZE, EMPTY));
    }

    void setBoard(const std::vector<std::vector<int>>& newBoard) {
        board = newBoard;
    }

    std::vector<std::vector<int>> getBoard() const {
        return board;
    }

    bool isValidMove(int row, int col, int num) {
        for (int i = 0; i < SIZE; i++) {
            if (board[row][i] == num || board[i][col] == num) {
                return false;
            }
        }
        
        int boxRow = (row / 3) * 3;
        int boxCol = (col / 3) * 3;
        for (int i = boxRow; i < boxRow + 3; i++) {
            for (int j = boxCol; j < boxCol + 3; j++) {
                if (board[i][j] == num) {
                    return false;
                }
            }
        }
        
        return true;
    }

    bool solveSudoku() {
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                if (board[row][col] == EMPTY) {
                    for (int num = 1; num <= 9; num++) {
                        if (isValidMove(row, col, num)) {
                            board[row][col] = num;
                            if (solveSudoku()) {
                                return true;
                            }
                            board[row][col] = EMPTY;
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }

    bool makeMove(char rowChar, int col, int num) {
        int row = rowChar - 'A';
        col--;
        
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
            return false;
        }
        
        if (num < 1 || num > 9) {
            return false;
        }
        
        if (board[row][col] != EMPTY) {
            return false;
        }
        
        if (!isValidMove(row, col, num)) {
            return false;
        }
        
        board[row][col] = num;
        return true;
    }

    bool isSolved() {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    return false;
                }
            }
        }
        return true;
    }

    void clearCell(char rowChar, int col) {
        int row = rowChar - 'A';
        col--;
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
            board[row][col] = EMPTY;
        }
    }

    void generatePuzzle(int difficulty = 40) {
        board.assign(SIZE, std::vector<int>(SIZE, EMPTY));
        
        fillDiagonalBoxes();
        solveSudoku();
        
        solution = board;
        
        removeCells(difficulty);
    }

private:
    void fillDiagonalBoxes() {
        for (int box = 0; box < 3; box++) {
            std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            
            int startRow = box * 3;
            int startCol = box * 3;
            int idx = 0;
            
            for (int i = startRow; i < startRow + 3; i++) {
                for (int j = startCol; j < startCol + 3; j++) {
                    board[i][j] = nums[idx++];
                }
            }
        }
    }

    void removeCells(int count) {
        int removed = 0;
        for (int i = 0; i < SIZE && removed < count; i++) {
            for (int j = 0; j < SIZE && removed < count; j++) {
                if (board[i][j] != EMPTY) {
                    board[i][j] = EMPTY;
                    removed++;
                }
            }
        }
    }
};

class TestRunner {
private:
    int totalTests = 0;
    int passedTests = 0;
    
public:
    void runTest(const std::string& testName, bool condition) {
        totalTests++;
        if (condition) {
            passedTests++;
            std::cout << "[PASS] " << testName << std::endl;
        } else {
            std::cout << "[FAIL] " << testName << std::endl;
        }
    }
    
    void printSummary() {
        std::cout << "\n=== TEST SUMMARY ===" << std::endl;
        std::cout << "Passed: " << passedTests << "/" << totalTests << std::endl;
        std::cout << "Success Rate: " << (100.0 * passedTests / totalTests) << "%" << std::endl;
    }
};

void testBoardInitialization(TestRunner& runner) {
    TestableGame game;
    auto board = game.getBoard();
    
    bool allEmpty = true;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] != 0) {
                allEmpty = false;
                break;
            }
        }
    }
    
    runner.runTest("Board initialization - all cells empty", allEmpty);
    runner.runTest("Board size - 9x9", board.size() == 9 && board[0].size() == 9);
}

void testMoveValidation(TestRunner& runner) {
    TestableGame game;
    
    runner.runTest("Valid move on empty board", game.makeMove('A', 1, 5));
    runner.runTest("Invalid move - same row", !game.makeMove('A', 2, 5));
    runner.runTest("Invalid move - same column", !game.makeMove('B', 1, 5));
    
    game.makeMove('B', 2, 1);
    game.makeMove('C', 3, 9);
    runner.runTest("Invalid move - same 3x3 box", !game.makeMove('B', 3, 1));
    
    runner.runTest("Invalid row character", !game.makeMove('Z', 1, 1));
    runner.runTest("Invalid column number", !game.makeMove('A', 10, 1));
    runner.runTest("Invalid number", !game.makeMove('D', 1, 10));
    
    runner.runTest("Move to occupied cell", !game.makeMove('A', 1, 7));
}

void testValidMoveFunctionality(TestRunner& runner) {
    TestableGame game;
    
    std::vector<std::vector<int>> testBoard = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    
    game.setBoard(testBoard);
    
    runner.runTest("Valid move check - empty cell, valid number", game.isValidMove(0, 2, 4));
    runner.runTest("Invalid move check - conflicts with row", !game.isValidMove(0, 2, 5));
    runner.runTest("Invalid move check - conflicts with column", !game.isValidMove(0, 2, 8));
    runner.runTest("Invalid move check - conflicts with 3x3 box", !game.isValidMove(0, 2, 6));
}

void testSudokuSolver(TestRunner& runner) {
    TestableGame game;
    
    std::vector<std::vector<int>> solvableBoard = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    
    game.setBoard(solvableBoard);
    bool canSolve = game.solveSudoku();
    
    runner.runTest("Solver can solve valid puzzle", canSolve);
    
    if (canSolve) {
        auto solvedBoard = game.getBoard();
        bool validSolution = true;
        
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (solvedBoard[i][j] < 1 || solvedBoard[i][j] > 9) {
                    validSolution = false;
                    break;
                }
            }
        }
        
        runner.runTest("Solved board has valid numbers", validSolution);
    }
    
    std::vector<std::vector<int>> unsolvableBoard = {
        {5, 5, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    
    TestableGame game2;
    game2.setBoard(unsolvableBoard);
    runner.runTest("Solver rejects unsolvable puzzle", !game2.solveSudoku());
}

void testPuzzleGeneration(TestRunner& runner) {
    TestableGame game;
    
    game.generatePuzzle(40);
    auto board = game.getBoard();
    
    int emptyCells = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                emptyCells++;
            }
        }
    }
    
    runner.runTest("Generated puzzle has correct number of empty cells", emptyCells == 40);
    
    bool hasValidNumbers = true;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] != 0 && (board[i][j] < 1 || board[i][j] > 9)) {
                hasValidNumbers = false;
                break;
            }
        }
    }
    
    runner.runTest("Generated puzzle has valid numbers", hasValidNumbers);
}

void testGameState(TestRunner& runner) {
    TestableGame game;
    
    runner.runTest("Empty board is not solved", !game.isSolved());
    
    std::vector<std::vector<int>> completedBoard = {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    };
    
    game.setBoard(completedBoard);
    runner.runTest("Completed board is solved", game.isSolved());
    
    game.clearCell('A', 1);
    runner.runTest("Board with cleared cell is not solved", !game.isSolved());
}

void testClearCell(TestRunner& runner) {
    TestableGame game;
    
    game.makeMove('A', 1, 5);
    auto board = game.getBoard();
    runner.runTest("Cell contains number after move", board[0][0] == 5);
    
    game.clearCell('A', 1);
    board = game.getBoard();
    runner.runTest("Cell is empty after clear", board[0][0] == 0);
    
    game.clearCell('Z', 1);
    game.clearCell('A', 10);
    runner.runTest("Invalid clear operations don't crash", true);
}

int main() {
    TestRunner runner;
    
    std::cout << "=== SUDOKU GAME TESTS ===" << std::endl << std::endl;
    
    std::cout << "Testing board initialization..." << std::endl;
    testBoardInitialization(runner);
    
    std::cout << "\nTesting move validation..." << std::endl;
    testMoveValidation(runner);
    
    std::cout << "\nTesting isValidMove functionality..." << std::endl;
    testValidMoveFunctionality(runner);
    
    std::cout << "\nTesting Sudoku solver..." << std::endl;
    testSudokuSolver(runner);
    
    std::cout << "\nTesting puzzle generation..." << std::endl;
    testPuzzleGeneration(runner);
    
    std::cout << "\nTesting game state..." << std::endl;
    testGameState(runner);
    
    std::cout << "\nTesting clear cell..." << std::endl;
    testClearCell(runner);
    
    runner.printSummary();
    
    return 0;
}