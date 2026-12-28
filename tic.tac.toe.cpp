#include <GL/freeglut.h>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

using namespace std;

// Window dimensions
int windowWidth = 600;
int windowHeight = 650;

// Board dimensions
int boardLeft = 75;
int boardBottom = 100;
int cellSize = 150;

// Game variables
char board[3][3];
char currentPlayer = 'X';
char winner = ' ';
bool gameOver = false;
int moves = 0;

// Structure for scoreboard
struct Score {
    int xWins;
    int oWins;
    int draws;
};

Score score = {0, 0, 0};

// Pointer to structure
Score *ptr = &score;


// ========================================
// FILE HANDLING
// ========================================

void saveScore() {
    ofstream file("scores.txt");

    if (file.is_open()) {
        file << ptr->xWins << " "
             << ptr->oWins << " "
             << ptr->draws << endl;

        file.close();
    }
}

void loadScore() {
    ifstream file("scores.txt");

    int x, o, d;

    if (file.is_open()) {

        while (file >> x >> o >> d) {
            ptr->xWins = x;
            ptr->oWins = o;
            ptr->draws = d;
        }

        file.close();
    }
}


// ========================================
// RESET GAME USING DO-WHILE LOOP
// ========================================

void resetGame() {
    int row = 0;

    do {
        for (int col = 0; col < 3; col++) {
            board[row][col] = ' ';
        }

        row++;

    } while (row < 3);

    currentPlayer = 'X';
    winner = ' ';
    gameOver = false;
    moves = 0;
}


// ========================================
// DRAW TEXT
// ========================================

void drawText(int x, int y, string text) {

    glRasterPos2i(x, y);

    for (int i = 0; i < text.length(); i++) {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18,
            text[i]
        );
    }
}


// ========================================
// DRAW BACKGROUND
// ========================================

void drawBackground() {

    glColor3f(0.08, 0.10, 0.14);

    glBegin(GL_QUADS);

        glVertex2f(0, 0);
        glVertex2f(windowWidth, 0);
        glVertex2f(windowWidth, windowHeight);
        glVertex2f(0, windowHeight);

    glEnd();
}


// ========================================
// DRAW GAME BOARD
// ========================================

void drawBoard() {

    glColor3f(0.12, 0.16, 0.22);

    glBegin(GL_QUADS);

        glVertex2f(75, 100);
        glVertex2f(525, 100);
        glVertex2f(525, 550);
        glVertex2f(75, 550);

    glEnd();

    glColor3f(0.6, 0.6, 0.7);
    glLineWidth(4);

    glBegin(GL_LINES);

    for (int i = 0; i <= 3; i++) {

        // Vertical lines
        glVertex2f(
            boardLeft + i * cellSize,
            boardBottom
        );

        glVertex2f(
            boardLeft + i * cellSize,
            boardBottom + 3 * cellSize
        );

        // Horizontal lines
        glVertex2f(
            boardLeft,
            boardBottom + i * cellSize
        );

        glVertex2f(
            boardLeft + 3 * cellSize,
            boardBottom + i * cellSize
        );
    }

    glEnd();
}


// ========================================
// DRAW X
// ========================================

void drawX(int x, int y) {

    glColor3f(0.2, 0.8, 1.0);
    glLineWidth(8);

    glBegin(GL_LINES);

        glVertex2f(x - 40, y - 40);
        glVertex2f(x + 40, y + 40);

        glVertex2f(x - 40, y + 40);
        glVertex2f(x + 40, y - 40);

    glEnd();
}


// ========================================
// DRAW O
// ========================================

void drawO(int x, int y) {

    glColor3f(1.0, 0.6, 0.2);
    glLineWidth(8);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 360; i++) {

        float angle = i * 3.14159 / 180;

        glVertex2f(
            x + 45 * cos(angle),
            y + 45 * sin(angle)
        );
    }

    glEnd();
}


// ========================================
// DISPLAY X AND O ON BOARD
// ========================================

void drawSymbols() {

    for (int row = 0; row < 3; row++) {

        for (int col = 0; col < 3; col++) {

            int x = boardLeft
                    + col * cellSize
                    + cellSize / 2;

            int y = boardBottom
                    + row * cellSize
                    + cellSize / 2;

            if (board[row][col] == 'X') {
                drawX(x, y);
            }

            else if (board[row][col] == 'O') {
                drawO(x, y);
            }
        }
    }
}


// ========================================
// CHECK WINNER
// ========================================

char checkWinner() {

    for (int i = 0; i < 3; i++) {

        // Check rows
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {

            return board[i][0];
        }

        // Check columns
        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i]) {

            return board[0][i];
        }
    }

    // First diagonal
    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {

        return board[0][0];
    }

    // Second diagonal
    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {

        return board[0][2];
    }

    return ' ';
}


// ========================================
// UPDATE SCORE USING POINTERS
// ========================================

void updateScore(char result, Score *s) {

    if (result == 'X') {
        s->xWins++;
    }

    else if (result == 'O') {
        s->oWins++;
    }

    else {
        s->draws++;
    }

    saveScore();
}


// ========================================
// DRAW SCOREBOARD
// ========================================

void drawScoreboard() {

    glColor3f(1.0, 1.0, 1.0);

    drawText(230, 620, "TIC TAC TOE");

    drawText(75, 580,
        "X Wins: " + to_string(ptr->xWins));

    drawText(250, 580,
        "Draws: " + to_string(ptr->draws));

    drawText(420, 580,
        "O Wins: " + to_string(ptr->oWins));
}


// ========================================
// DISPLAY GAME STATUS
// ========================================

void drawStatus() {

    glColor3f(0.3, 1.0, 0.5);

    if (winner == 'X') {
        drawText(220, 65, "Player X Wins!");
    }

    else if (winner == 'O') {
        drawText(220, 65, "Player O Wins!");
    }

    else if (gameOver) {
        drawText(250, 65, "Game Draw!");
    }

    else {

        string message = "Player ";
        message += currentPlayer;
        message += "'s Turn";

        drawText(220, 65, message);
    }

    glColor3f(0.8, 0.8, 0.8);

    drawText(90, 25,
        "R: Restart | C: Clear Scores | ESC: Exit");
}


// ========================================
// DISPLAY FUNCTION
// ========================================

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    drawBackground();
    drawBoard();
    drawSymbols();
    drawScoreboard();
    drawStatus();

    glutSwapBuffers();
}


// ========================================
// MOUSE CONTROLS
// ========================================

void mouse(int button, int state, int x, int y) {

    if (button != GLUT_LEFT_BUTTON ||
        state != GLUT_DOWN || gameOver) {

        return;
    }

    // Convert mouse coordinates
    y = windowHeight - 1 - y;

    // Check if click is inside the board
    if (x >= boardLeft &&
        x < boardLeft + 3 * cellSize &&
        y >= boardBottom &&
        y < boardBottom + 3 * cellSize) {

        int col = (x - boardLeft) / cellSize;
        int row = (y - boardBottom) / cellSize;

        // Check if selected cell is empty
        if (board[row][col] == ' ') {

            board[row][col] = currentPlayer;
            moves++;

            winner = checkWinner();

            if (winner != ' ') {

                gameOver = true;
                updateScore(winner, ptr);
            }

            else if (moves == 9) {

                gameOver = true;
                updateScore('D', ptr);
            }

            else {

                if (currentPlayer == 'X') {
                    currentPlayer = 'O';
                }

                else {
                    currentPlayer = 'X';
                }
            }
        }
    }

    glutPostRedisplay();
}


// ========================================
// KEYBOARD CONTROLS
// ========================================

void keyboard(unsigned char key, int x, int y) {

    switch (key) {

        case 'r':
        case 'R':

            resetGame();
            break;

        case 'c':
        case 'C':

            ptr->xWins = 0;
            ptr->oWins = 0;
            ptr->draws = 0;

            saveScore();
            resetGame();
            break;

        case 27:

            saveScore();
            glutLeaveMainLoop();
            break;
    }

    glutPostRedisplay();
}


// ========================================
// WINDOW RESIZE
// ========================================

void reshape(int width, int height) {

    glutReshapeWindow(windowWidth, windowHeight);

    glViewport(0, 0, windowWidth, windowHeight);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// ========================================
// MAIN FUNCTION
// ========================================

int main(int argc, char **argv) {

    loadScore();
    resetGame();

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(windowWidth, windowHeight);

    glutInitWindowPosition(100, 100);

    glutCreateWindow("Tic Tac Toe Game");

    glClearColor(0.08, 0.10, 0.14, 1.0);

    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}