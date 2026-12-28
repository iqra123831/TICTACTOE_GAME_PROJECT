# Tic Tac Toe Game

## Project Information

- **Student Name:** IQRA RIAZ
- **Registration Number:** 260201057
- **Project Title:** Tic Tac Toe Game
- **Language:** C++
- **Graphics Library:** OpenGL / FreeGLUT

## Project Description

This project is a graphical two-player Tic Tac Toe game developed in C++ using the FreeGLUT graphics library. Two players take turns placing **X** and **O** symbols on a 3 × 3 game board. The game checks the board after each move to determine whether a player has won or the game has ended in a draw.

The application also displays a scoreboard and saves the scores in a text file so that they can be loaded again when the program is started.

## Features

- Graphical 3 × 3 Tic Tac Toe board.
- Two-player gameplay using the mouse.
- Automatic checking of rows, columns, and diagonals for a winner.
- Detection of a draw when all nine cells are filled without a winner.
- Scoreboard for Player X wins, Player O wins, and draws.
- Score saving and loading through `scores.txt`.
- Keyboard controls to restart the game, clear scores, or exit.
- Current player's turn and game result displayed on the screen.

## Files Included

| File | Description |
|---|---|
| `tic.tac.toe.cpp` | Main C++ source code for the game. |
| `scores.txt` | Stores the X wins, O wins, and draw counts. |
| `tic_tac_toe.exe` | Windows executable supplied with the project. |

## Requirements

To compile the source code, you need:

- A C++ compiler, such as MinGW-w64 G++.
- FreeGLUT development files.
- OpenGL and GLU libraries.
- A Windows environment with the required FreeGLUT runtime files available.

## How to Run

### Option 1: Run the supplied executable

1. Keep `tic_tac_toe.exe` and `scores.txt` in the same project folder.
2. Make sure the required FreeGLUT runtime DLLs are available to Windows.
3. Double-click `tic_tac_toe.exe` to start the game.

### Option 2: Compile from source (MinGW on Windows)

Open a terminal in the project folder and run:

```bash
g++ tic.tac.toe.cpp -o tic_tac_toe.exe -lfreeglut -lopengl32 -lglu32
```

Then run:

```bash
./tic_tac_toe.exe
```

The exact compile command may vary depending on how FreeGLUT is installed and configured on your computer.

## Controls

| Control | Action |
|---|---|
| Left mouse button | Place the current player's symbol in an empty cell. |
| `R` or `r` | Restart the current game. |
| `C` or `c` | Clear all saved scores and restart the game. |
| `ESC` | Save the scores and exit the game. |

## Game Rules

1. Player X starts the game.
2. Player O takes the next turn after Player X.
3. Players take turns selecting empty cells on the board.
4. A player wins by placing three matching symbols in one row, one column, or one diagonal.
5. If all nine cells are filled and neither player has won, the game is declared a draw.
6. Once the game ends, no more moves are accepted until the game is restarted.

## Programming Concepts Used

- **Two-dimensional array:** Stores the symbols in the 3 × 3 game board.
- **Structures:** The `Score` structure groups the win and draw counters.
- **Pointers:** A pointer to the `Score` structure is used to access and update the scoreboard.
- **Functions:** Separate functions handle drawing, input, winner checking, score updates, and resetting.
- **Loops:** Nested `for` loops draw and inspect the board; a `do-while` loop clears the board during reset.
- **Conditional statements:** Determine valid moves, player turns, wins, and draws.
- **File handling:** `ifstream` reads saved scores and `ofstream` writes updated scores.
- **Switch statement:** Handles keyboard commands.
- **Mouse and keyboard event handling:** FreeGLUT callbacks process player input.
- **Graphics:** OpenGL commands draw the background, board, symbols, and text.

## Score File Format

The `scores.txt` file stores three integer values in this order:

```text
X-wins O-wins Draws
```

The supplied score file currently contains:

```text
1 0 0
```

This represents 1 win for Player X, 0 wins for Player O, and 0 draws. The game updates this file when a round ends and when the user clears the scores.

## Notes

- Keep `scores.txt` in the program's working directory so the game can load and save scores correctly.
- If `scores.txt` does not exist or cannot be opened, the program starts with the initialized score values.
- The source code uses the FreeGLUT header `GL/freeglut.h`; FreeGLUT must be installed and configured before compiling.
