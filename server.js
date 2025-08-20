const express = require('express');
const cors = require('cors');
const bodyParser = require('body-parser');
const path = require('path');

const app = express();
const PORT = process.env.PORT || 3000;

app.use(cors());
app.use(bodyParser.json());
app.use(express.static('public'));

class SudokuGame {
    constructor() {
        this.SIZE = 9;
        this.EMPTY = 0;
        this.board = Array(this.SIZE).fill().map(() => Array(this.SIZE).fill(this.EMPTY));
        this.solution = Array(this.SIZE).fill().map(() => Array(this.SIZE).fill(this.EMPTY));
        this.originalBoard = Array(this.SIZE).fill().map(() => Array(this.SIZE).fill(this.EMPTY));
    }

    isValidMove(row, col, num) {
        for (let i = 0; i < this.SIZE; i++) {
            if (this.board[row][i] === num || this.board[i][col] === num) {
                return false;
            }
        }
        
        const boxRow = Math.floor(row / 3) * 3;
        const boxCol = Math.floor(col / 3) * 3;
        for (let i = boxRow; i < boxRow + 3; i++) {
            for (let j = boxCol; j < boxCol + 3; j++) {
                if (this.board[i][j] === num) {
                    return false;
                }
            }
        }
        
        return true;
    }

    solveSudoku(board = this.board) {
        for (let row = 0; row < this.SIZE; row++) {
            for (let col = 0; col < this.SIZE; col++) {
                if (board[row][col] === this.EMPTY) {
                    for (let num = 1; num <= 9; num++) {
                        if (this.isValidMoveForBoard(board, row, col, num)) {
                            board[row][col] = num;
                            if (this.solveSudoku(board)) {
                                return true;
                            }
                            board[row][col] = this.EMPTY;
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }

    isValidMoveForBoard(board, row, col, num) {
        for (let i = 0; i < this.SIZE; i++) {
            if (board[row][i] === num || board[i][col] === num) {
                return false;
            }
        }
        
        const boxRow = Math.floor(row / 3) * 3;
        const boxCol = Math.floor(col / 3) * 3;
        for (let i = boxRow; i < boxRow + 3; i++) {
            for (let j = boxCol; j < boxCol + 3; j++) {
                if (board[i][j] === num) {
                    return false;
                }
            }
        }
        
        return true;
    }

    fillDiagonalBoxes() {
        for (let box = 0; box < 3; box++) {
            const nums = [1, 2, 3, 4, 5, 6, 7, 8, 9];
            this.shuffleArray(nums);
            
            const startRow = box * 3;
            const startCol = box * 3;
            let idx = 0;
            
            for (let i = startRow; i < startRow + 3; i++) {
                for (let j = startCol; j < startCol + 3; j++) {
                    this.board[i][j] = nums[idx++];
                }
            }
        }
    }

    shuffleArray(array) {
        for (let i = array.length - 1; i > 0; i--) {
            const j = Math.floor(Math.random() * (i + 1));
            [array[i], array[j]] = [array[j], array[i]];
        }
    }

    removeCells(count) {
        let removed = 0;
        while (removed < count) {
            const row = Math.floor(Math.random() * this.SIZE);
            const col = Math.floor(Math.random() * this.SIZE);
            
            if (this.board[row][col] !== this.EMPTY) {
                this.board[row][col] = this.EMPTY;
                removed++;
            }
        }
    }

    generatePuzzle(difficulty = 'medium') {
        this.board = Array(this.SIZE).fill().map(() => Array(this.SIZE).fill(this.EMPTY));
        
        this.fillDiagonalBoxes();
        this.solveSudoku();
        
        this.solution = this.board.map(row => [...row]);
        
        const difficultyMap = {
            'easy': 35,
            'medium': 45,
            'hard': 55
        };
        
        this.removeCells(difficultyMap[difficulty] || 45);
        this.originalBoard = this.board.map(row => [...row]);
    }

    makeMove(row, col, num) {
        if (row < 0 || row >= this.SIZE || col < 0 || col >= this.SIZE) {
            return { success: false, message: 'Invalid position' };
        }
        
        if (this.originalBoard[row][col] !== this.EMPTY) {
            return { success: false, message: 'Cannot modify original puzzle cell' };
        }
        
        if (num < 1 || num > 9) {
            return { success: false, message: 'Number must be between 1 and 9' };
        }
        
        if (!this.isValidMove(row, col, num)) {
            return { success: false, message: 'Invalid move - conflicts with existing numbers' };
        }
        
        this.board[row][col] = num;
        return { success: true, message: 'Move successful' };
    }

    clearCell(row, col) {
        if (row >= 0 && row < this.SIZE && col >= 0 && col < this.SIZE) {
            if (this.originalBoard[row][col] === this.EMPTY) {
                this.board[row][col] = this.EMPTY;
                return { success: true, message: 'Cell cleared' };
            }
            return { success: false, message: 'Cannot clear original puzzle cell' };
        }
        return { success: false, message: 'Invalid position' };
    }

    isSolved() {
        for (let i = 0; i < this.SIZE; i++) {
            for (let j = 0; j < this.SIZE; j++) {
                if (this.board[i][j] === this.EMPTY) {
                    return false;
                }
            }
        }
        return true;
    }

    getHint() {
        const emptyCells = [];
        for (let i = 0; i < this.SIZE; i++) {
            for (let j = 0; j < this.SIZE; j++) {
                if (this.board[i][j] === this.EMPTY) {
                    emptyCells.push({ row: i, col: j });
                }
            }
        }
        
        if (emptyCells.length === 0) {
            return null;
        }
        
        const randomCell = emptyCells[Math.floor(Math.random() * emptyCells.length)];
        return {
            row: randomCell.row,
            col: randomCell.col,
            value: this.solution[randomCell.row][randomCell.col]
        };
    }

    getGameState() {
        return {
            board: this.board,
            originalBoard: this.originalBoard,
            isSolved: this.isSolved()
        };
    }
}

let currentGame = new SudokuGame();

app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'public', 'index.html'));
});

app.post('/api/new-game', (req, res) => {
    const { difficulty } = req.body;
    currentGame = new SudokuGame();
    currentGame.generatePuzzle(difficulty);
    res.json({
        success: true,
        gameState: currentGame.getGameState()
    });
});

app.post('/api/make-move', (req, res) => {
    const { row, col, value } = req.body;
    const result = currentGame.makeMove(row, col, value);
    res.json({
        ...result,
        gameState: currentGame.getGameState()
    });
});

app.post('/api/clear-cell', (req, res) => {
    const { row, col } = req.body;
    const result = currentGame.clearCell(row, col);
    res.json({
        ...result,
        gameState: currentGame.getGameState()
    });
});

app.get('/api/hint', (req, res) => {
    const hint = currentGame.getHint();
    if (hint) {
        res.json({
            success: true,
            hint: hint
        });
    } else {
        res.json({
            success: false,
            message: 'No hints available'
        });
    }
});

app.get('/api/game-state', (req, res) => {
    res.json({
        success: true,
        gameState: currentGame.getGameState()
    });
});

app.post('/api/validate-board', (req, res) => {
    let valid = true;
    const errors = [];
    
    for (let row = 0; row < currentGame.SIZE; row++) {
        for (let col = 0; col < currentGame.SIZE; col++) {
            if (currentGame.board[row][col] !== currentGame.EMPTY) {
                const num = currentGame.board[row][col];
                currentGame.board[row][col] = currentGame.EMPTY;
                
                if (!currentGame.isValidMove(row, col, num)) {
                    valid = false;
                    errors.push({ row, col, value: num });
                }
                
                currentGame.board[row][col] = num;
            }
        }
    }
    
    res.json({
        success: true,
        valid: valid,
        errors: errors
    });
});

app.listen(PORT, () => {
    console.log(`Sudoku server running on port ${PORT}`);
    console.log(`Open http://localhost:${PORT} to play the game`);
});