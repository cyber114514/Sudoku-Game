class SudokuUI {
    constructor() {
        this.selectedCell = null;
        this.selectedNumber = null;
        this.gameBoard = Array(9).fill().map(() => Array(9).fill(0));
        this.originalBoard = Array(9).fill().map(() => Array(9).fill(0));
        this.startTime = null;
        this.timerInterval = null;
        
        this.initializeGrid();
        this.bindEvents();
        this.startNewGame();
    }

    initializeGrid() {
        const grid = document.getElementById('sudoku-grid');
        grid.innerHTML = '';
        
        for (let row = 0; row < 9; row++) {
            for (let col = 0; col < 9; col++) {
                const cell = document.createElement('div');
                cell.className = 'sudoku-cell';
                cell.dataset.row = row;
                cell.dataset.col = col;
                cell.addEventListener('click', () => this.selectCell(row, col));
                grid.appendChild(cell);
            }
        }
    }

    bindEvents() {
        document.getElementById('new-game-btn').addEventListener('click', () => this.startNewGame());
        document.getElementById('hint-btn').addEventListener('click', () => this.getHint());
        document.getElementById('validate-btn').addEventListener('click', () => this.validateBoard());
        document.getElementById('clear-btn').addEventListener('click', () => this.clearAllUserMoves());
        document.getElementById('play-again-btn').addEventListener('click', () => this.startNewGame());
        
        document.querySelectorAll('.number-btn').forEach(btn => {
            btn.addEventListener('click', (e) => {
                const number = parseInt(e.target.dataset.number);
                this.selectNumber(number);
                if (this.selectedCell && number >= 0 && number <= 9) {
                    if (number === 0) {
                        this.clearCell(this.selectedCell.row, this.selectedCell.col);
                    } else {
                        this.makeMove(this.selectedCell.row, this.selectedCell.col, number);
                    }
                }
            });
        });

        document.addEventListener('keydown', (e) => this.handleKeyPress(e));
        
        document.addEventListener('click', (e) => {
            if (e.target.id === 'win-modal') {
                this.hideWinModal();
            }
        });
    }

    handleKeyPress(e) {
        if (!this.selectedCell) return;
        
        const key = e.key;
        if (key >= '1' && key <= '9') {
            const number = parseInt(key);
            this.selectNumber(number);
            this.makeMove(this.selectedCell.row, this.selectedCell.col, number);
        } else if (key === 'Delete' || key === 'Backspace' || key === '0') {
            this.selectNumber(0);
            this.clearCell(this.selectedCell.row, this.selectedCell.col);
        } else if (key === 'ArrowUp' || key === 'ArrowDown' || key === 'ArrowLeft' || key === 'ArrowRight') {
            e.preventDefault();
            this.moveSelection(key);
        }
    }

    moveSelection(direction) {
        if (!this.selectedCell) return;
        
        let { row, col } = this.selectedCell;
        
        switch (direction) {
            case 'ArrowUp': row = Math.max(0, row - 1); break;
            case 'ArrowDown': row = Math.min(8, row + 1); break;
            case 'ArrowLeft': col = Math.max(0, col - 1); break;
            case 'ArrowRight': col = Math.min(8, col + 1); break;
        }
        
        this.selectCell(row, col);
    }

    selectCell(row, col) {
        document.querySelectorAll('.sudoku-cell').forEach(cell => {
            cell.classList.remove('selected');
        });
        
        const cell = document.querySelector(`[data-row="${row}"][data-col="${col}"]`);
        if (cell) {
            cell.classList.add('selected');
            this.selectedCell = { row, col };
        }
    }

    selectNumber(number) {
        document.querySelectorAll('.number-btn').forEach(btn => {
            btn.classList.remove('active');
        });
        
        const btn = document.querySelector(`[data-number="${number}"]`);
        if (btn) {
            btn.classList.add('active');
            this.selectedNumber = number;
        }
    }

    async startNewGame() {
        const difficulty = document.getElementById('difficulty').value;
        
        try {
            const response = await fetch('/api/new-game', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                body: JSON.stringify({ difficulty })
            });
            
            const data = await response.json();
            
            if (data.success) {
                this.updateGameState(data.gameState);
                this.showMessage('New game started!', 'success');
                this.startTimer();
                this.hideWinModal();
            } else {
                this.showMessage('Error starting new game', 'error');
            }
        } catch (error) {
            console.error('Error starting new game:', error);
            this.showMessage('Error connecting to server', 'error');
        }
    }

    async makeMove(row, col, value) {
        try {
            const response = await fetch('/api/make-move', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                body: JSON.stringify({ row, col, value })
            });
            
            const data = await response.json();
            
            if (data.success) {
                this.updateGameState(data.gameState);
                this.showMessage('', '');
                
                if (data.gameState.isSolved) {
                    this.onGameWon();
                }
            } else {
                this.showMessage(data.message, 'error');
            }
        } catch (error) {
            console.error('Error making move:', error);
            this.showMessage('Error connecting to server', 'error');
        }
    }

    async clearCell(row, col) {
        try {
            const response = await fetch('/api/clear-cell', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                body: JSON.stringify({ row, col })
            });
            
            const data = await response.json();
            
            if (data.success) {
                this.updateGameState(data.gameState);
                this.showMessage('', '');
            } else {
                this.showMessage(data.message, 'error');
            }
        } catch (error) {
            console.error('Error clearing cell:', error);
            this.showMessage('Error connecting to server', 'error');
        }
    }

    async getHint() {
        try {
            const response = await fetch('/api/hint');
            const data = await response.json();
            
            if (data.success && data.hint) {
                const { row, col, value } = data.hint;
                await this.makeMove(row, col, value);
                
                const cell = document.querySelector(`[data-row="${row}"][data-col="${col}"]`);
                if (cell) {
                    cell.classList.add('hint');
                    setTimeout(() => {
                        cell.classList.remove('hint');
                    }, 2000);
                }
                
                this.showMessage(`Hint: ${value} placed at row ${row + 1}, column ${col + 1}`, 'info');
            } else {
                this.showMessage(data.message || 'No hints available', 'error');
            }
        } catch (error) {
            console.error('Error getting hint:', error);
            this.showMessage('Error connecting to server', 'error');
        }
    }

    async validateBoard() {
        try {
            const response = await fetch('/api/validate-board', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                }
            });
            
            const data = await response.json();
            
            document.querySelectorAll('.sudoku-cell').forEach(cell => {
                cell.classList.remove('error');
            });
            
            if (data.success) {
                if (data.valid) {
                    this.showMessage('Board is valid so far!', 'success');
                } else {
                    this.showMessage(`Found ${data.errors.length} error(s)`, 'error');
                    
                    data.errors.forEach(error => {
                        const cell = document.querySelector(`[data-row="${error.row}"][data-col="${error.col}"]`);
                        if (cell) {
                            cell.classList.add('error');
                        }
                    });
                }
            }
        } catch (error) {
            console.error('Error validating board:', error);
            this.showMessage('Error connecting to server', 'error');
        }
    }

    async clearAllUserMoves() {
        if (confirm('Are you sure you want to clear all your moves?')) {
            for (let row = 0; row < 9; row++) {
                for (let col = 0; col < 9; col++) {
                    if (this.originalBoard[row][col] === 0 && this.gameBoard[row][col] !== 0) {
                        await this.clearCell(row, col);
                    }
                }
            }
            this.showMessage('All user moves cleared', 'info');
        }
    }

    updateGameState(gameState) {
        this.gameBoard = gameState.board;
        this.originalBoard = gameState.originalBoard;
        
        document.querySelectorAll('.sudoku-cell').forEach(cell => {
            const row = parseInt(cell.dataset.row);
            const col = parseInt(cell.dataset.col);
            const value = this.gameBoard[row][col];
            const isOriginal = this.originalBoard[row][col] !== 0;
            
            cell.textContent = value === 0 ? '' : value;
            cell.classList.remove('original', 'error', 'hint');
            
            if (isOriginal) {
                cell.classList.add('original');
            }
        });
    }

    showMessage(message, type) {
        const statusElement = document.getElementById('game-status');
        statusElement.textContent = message;
        statusElement.className = `status-message ${type}`;
    }

    startTimer() {
        this.startTime = Date.now();
        
        if (this.timerInterval) {
            clearInterval(this.timerInterval);
        }
        
        this.timerInterval = setInterval(() => {
            const elapsed = Math.floor((Date.now() - this.startTime) / 1000);
            const minutes = Math.floor(elapsed / 60).toString().padStart(2, '0');
            const seconds = (elapsed % 60).toString().padStart(2, '0');
            document.getElementById('timer').textContent = `Time: ${minutes}:${seconds}`;
        }, 1000);
    }

    stopTimer() {
        if (this.timerInterval) {
            clearInterval(this.timerInterval);
            this.timerInterval = null;
        }
    }

    onGameWon() {
        this.stopTimer();
        const elapsed = Math.floor((Date.now() - this.startTime) / 1000);
        const minutes = Math.floor(elapsed / 60).toString().padStart(2, '0');
        const seconds = (elapsed % 60).toString().padStart(2, '0');
        
        document.getElementById('final-time').textContent = `${minutes}:${seconds}`;
        this.showWinModal();
        this.showMessage('Puzzle solved! Congratulations!', 'success');
    }

    showWinModal() {
        document.getElementById('win-modal').style.display = 'block';
    }

    hideWinModal() {
        document.getElementById('win-modal').style.display = 'none';
    }
}

document.addEventListener('DOMContentLoaded', () => {
    new SudokuUI();
});