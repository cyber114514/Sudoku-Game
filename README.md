# Sudoku Game - Full Stack Web Application

A modern, responsive Sudoku game with a Node.js backend and interactive web frontend.

## Features

### Frontend
- **Interactive 9x9 Sudoku grid** with visual feedback
- **Three difficulty levels**: Easy, Medium, Hard
- **Number pad input** and keyboard support
- **Real-time validation** with error highlighting
- **Timer** to track solving time
- **Hint system** for assistance
- **Responsive design** for mobile and desktop
- **Win detection** with celebration modal

### Backend
- **RESTful API** built with Express.js
- **Sudoku puzzle generation** algorithm
- **Move validation** ensuring rule compliance
- **Backtracking solver** for hints and validation
- **Game state management**
- **CORS enabled** for cross-origin requests

## Installation

1. **Install dependencies**:
   ```bash
   npm install
   ```

2. **Start the server**:
   ```bash
   npm start
   ```
   
   Or for development with auto-restart:
   ```bash
   npm run dev
   ```

3. **Open your browser** and navigate to:
   ```
   http://localhost:3000
   ```

## API Endpoints

### Game Management
- `POST /api/new-game` - Start a new game with specified difficulty
- `GET /api/game-state` - Get current game state

### Game Actions
- `POST /api/make-move` - Place a number on the board
- `POST /api/clear-cell` - Clear a cell
- `GET /api/hint` - Get a hint for the next move
- `POST /api/validate-board` - Validate current board state

## How to Play

1. **Select a cell** by clicking on it
2. **Enter numbers** using the number pad or keyboard (1-9)
3. **Clear cells** using the ✗ button or Delete key
4. **Use hints** sparingly when stuck
5. **Validate** your progress anytime
6. **Complete the puzzle** following Sudoku rules:
   - Each row must contain digits 1-9
   - Each column must contain digits 1-9
   - Each 3×3 box must contain digits 1-9

## Controls

### Mouse
- Click cells to select
- Click number pad buttons to enter numbers
- Click ✗ to clear selected cell

### Keyboard
- **1-9**: Enter numbers
- **Delete/Backspace/0**: Clear cell
- **Arrow keys**: Navigate between cells

## Technologies Used

### Backend
- **Node.js** - Runtime environment
- **Express.js** - Web framework
- **CORS** - Cross-origin resource sharing
- **Body-parser** - Request parsing

### Frontend
- **HTML5** - Structure
- **CSS3** - Styling with Grid and Flexbox
- **Vanilla JavaScript** - Interactivity
- **Fetch API** - Backend communication

## File Structure

```
sudoku-game/
├── server.js          # Express server and game logic
├── package.json       # Dependencies and scripts
├── public/            # Frontend files
│   ├── index.html     # Main HTML structure
│   ├── styles.css     # CSS styling
│   └── script.js      # Frontend JavaScript
└── README.md          # Documentation
```

## Game Algorithm

The Sudoku generator uses:
1. **Diagonal box filling** with random numbers
2. **Backtracking solver** to complete the grid
3. **Cell removal** based on difficulty level
4. **Validation** ensuring unique solutions

## Browser Support

- Chrome 60+
- Firefox 55+
- Safari 12+
- Edge 79+

## License

MIT License - Feel free to use and modify!