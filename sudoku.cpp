#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <ctime>

class SudokuGame {
private:
    static const int SIZE = 9;
    static const int EMPTY = 0;
    std::vector<std::vector<int>> board;
    std::vector<std::vector<int>> solution;

public:
    SudokuGame() {
        board.resize(SIZE, std::vector<int>(SIZE, EMPTY));
        solution.resize(SIZE, std::vector<int>(SIZE, EMPTY));
    }

    void displayBoard() {
        std::cout << "\n  ";
        for (int i = 0; i < SIZE; i++) {
            std::cout << " " << (i + 1) << " ";
            if ((i + 1) % 3 == 0 && i < SIZE - 1) std::cout << "|";
        }
        std::cout << "\n";
        
        for (int i = 0; i < SIZE; i++) {
            if (i % 3 == 0 && i > 0) {
                std::cout << "  ";
                for (int k = 0; k < SIZE * 3 + 2; k++) std::cout << "-";
                std::cout << "\n";
            }
            
            std::cout << (char)('A' + i) << " ";
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    std::cout << " . ";
                } else {
                    std::cout << " " << board[i][j] << " ";
                }
                if ((j + 1) % 3 == 0 && j < SIZE - 1) std::cout << "|";
            }
            std::cout << "\n";
        }
        std::cout << "\n";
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

    void generatePuzzle(int difficulty = 40) {
        board.assign(SIZE, std::vector<int>(SIZE, EMPTY));
        
        fillDiagonalBoxes();
        solveSudoku();
        
        solution = board;
        
        removeCells(difficulty);
    }

private:
    void fillDiagonalBoxes() {
        std::random_device rd;
        std::mt19937 gen(rd());
        
        for (int box = 0; box < 3; box++) {
            std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            std::shuffle(nums.begin(), nums.end(), gen);
            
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
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, SIZE - 1);
        
        int removed = 0;
        while (removed < count) {
            int row = dis(gen);
            int col = dis(gen);
            
            if (board[row][col] != EMPTY) {
                board[row][col] = EMPTY;
                removed++;
            }
        }
    }

public:
    bool makeMove(char rowChar, int col, int num) {
        int row = rowChar - 'A';
        col--; // Convert to 0-based index
        
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
            return false;
        }
        
        if (num < 1 || num > 9) {
            return false;
        }
        
        if (board[row][col] != EMPTY) {
            std::cout << "Cell already filled!\n";
            return false;
        }
        
        if (!isValidMove(row, col, num)) {
            std::cout << "Invalid move! Number " << num << " conflicts with existing numbers.\n";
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

    void showSolution() {
        std::cout << "Solution:\n";
        auto temp = board;
        board = solution;
        displayBoard();
        board = temp;
    }

    void clearCell(char rowChar, int col) {
        int row = rowChar - 'A';
        col--;
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
            board[row][col] = EMPTY;
        }
    }
};

void printInstructions() {
    std::cout << "=== SUDOKU GAME ===\n";
    std::cout << "Instructions:\n";
    std::cout << "- Enter moves as: ROW COL NUMBER (e.g., A 1 5)\n";
    std::cout << "- Rows are A-I, Columns are 1-9\n";
    std::cout << "- Enter 'hint' to see the solution\n";
    std::cout << "- Enter 'clear ROW COL' to clear a cell\n";
    std::cout << "- Enter 'quit' to exit\n\n";
}

int main() {
    SudokuGame game;
    std::string input;
    
    printInstructions();
    
    std::cout << "Choose difficulty:\n";
    std::cout << "1. Easy (30 empty cells)\n";
    std::cout << "2. Medium (40 empty cells)\n";
    std::cout << "3. Hard (50 empty cells)\n";
    std::cout << "Enter choice (1-3): ";
    
    int difficulty;
    std::cin >> difficulty;
    
    int emptyCells;
    switch (difficulty) {
        case 1: emptyCells = 30; break;
        case 2: emptyCells = 40; break;
        case 3: emptyCells = 50; break;
        default: emptyCells = 40; break;
    }
    
    game.generatePuzzle(emptyCells);
    
    while (true) {
        game.displayBoard();
        
        if (game.isSolved()) {
            std::cout << "Congratulations! You solved the puzzle!\n";
            break;
        }
        
        std::cout << "Enter command: ";
        std::cin >> input;
        
        if (input == "quit") {
            break;
        } else if (input == "hint") {
            game.showSolution();
            continue;
        } else if (input == "clear") {
            char row;
            int col;
            std::cin >> row >> col;
            game.clearCell(std::toupper(row), col);
            continue;
        }
        
        char row = std::toupper(input[0]);
        int col, num;
        std::cin >> col >> num;
        
        if (!game.makeMove(row, col, num)) {
            std::cout << "Invalid input! Try again.\n";
        }
    }
    
    std::cout << "Thanks for playing!\n";
    return 0;
}