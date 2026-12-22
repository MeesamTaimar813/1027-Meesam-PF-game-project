// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc
#include <cstdlib>   // new lib added

using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 400;

// The player's score (increases as the game progresses).
int score = 0;

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = true;

// ============================================================
// DAY 2: BOARD VARIABLES
// ============================================================

const int GRID_SIZE = 20;
const int CELL_SIZE = 30;

const int BOARD_X = 210;
const int BOARD_Y = 100;

// Board cell types
const int BUILDING = 0;
const int ROAD = 1;
const int TAXI = 2;
const int OTHER_CAR = 3;
const int TREE = 4;
const int BOX = 5;
const int PASSENGER = 6;

// Dynamically allocated 20x20 board
int** board = nullptr;

int passengerCount = 4;


// ============================================================
// DAY 1: FUNCTIONS, POINTERS AND DYNAMIC MEMORY
// ============================================================

// Function to display scores using a pointer
void displayScores(const int* scores, int size) {

    cout << "\nScores stored in dynamic memory:\n";

    for (int i = 0; i < size; i++) {

        cout << "Score " << i + 1 << " = "
             << *(scores + i) << endl;
    }
}


// Function to practise dynamic memory
void dayOneMemoryPractice() {

    int size = 5;

    // Dynamically allocate memory for five scores
    int* scores = new int[size];

    // Store initial values
    scores[0] = 10;
    scores[1] = 20;
    scores[2] = 30;
    scores[3] = 40;
    scores[4] = 50;

    cout << "\n========== DAY 1 PRACTICE ==========\n";

    // Call another function and pass the pointer
    displayScores(scores, size);

    // Display the memory address
    cout << "\nMemory address of first score: "
         << scores << endl;

    // Release dynamically allocated memory
    delete[] scores;

    // Avoid keeping a dangling pointer
    scores = nullptr;

    cout << "\nDynamic memory released successfully.\n";
    cout << "====================================\n\n";
}

// ============================================================
// DAY 2: FREE BOARD MEMORY
// ============================================================

void freeBoardMemory() {

    if (board != nullptr) {

        for (int i = 0; i < GRID_SIZE; i++) {
            delete[] board[i];
        }

        delete[] board;
        board = nullptr;
    }
}


// ============================================================
// DAY 2: PLACE RANDOM OBJECTS
// ============================================================

void placeRandomObjects(int objectType, int amount) {

    int placed = 0;

    while (placed < amount) {

        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;

        // Objects can only be placed on empty road cells
        if (board[row][col] == ROAD) {

            board[row][col] = objectType;

            placed++;
        }
    }
}


// ============================================================
// DAY 2: CREATE THE 20x20 BOARD
// ============================================================

void createBoard() {

    // Release old memory if a board already exists
    freeBoardMemory();

    // Allocate memory for 20 rows
    board = new int*[GRID_SIZE];

    // Allocate 20 columns for every row
    for (int i = 0; i < GRID_SIZE; i++) {
        board[i] = new int[GRID_SIZE];
    }

    // Create roads and buildings
    for (int row = 0; row < GRID_SIZE; row++) {

        for (int col = 0; col < GRID_SIZE; col++) {

            // Two road rows followed by three building rows,
            // repeated across the board.
            if (row % 5 < 2 || col % 5 < 2) {

                board[row][col] = ROAD;
            }
            else {

                board[row][col] = BUILDING;
            }
        }
    }

    // Place player's taxi at top-left corner
    board[0][0] = TAXI;

    // Place other cars
    placeRandomObjects(OTHER_CAR, 5);

    // Place trees
    placeRandomObjects(TREE, 5);

    // Place boxes
    placeRandomObjects(BOX, 5);

    // Generate between 3 and 5 passengers
    passengerCount = 3 + rand() % 3;

    // Place passengers
    placeRandomObjects(PASSENGER, passengerCount);

    cout << "\nDay 2 board generated successfully!\n";
    cout << "Board size: 20 x 20\n";
    cout << "Passengers: " << passengerCount << endl;
}


// ============================================================
// DAY 2: DRAW OTHER CARS
// ============================================================

void drawOtherCar(int x, int y, int row, int col) {

    float* carColor;

    // Other cars must not be red or yellow
    int choice = (row + col) % 4;

    if (choice == 0)
        carColor = colors[BLUE];
    else if (choice == 1)
        carColor = colors[ORANGE];
    else if (choice == 2)
        carColor = colors[PURPLE];
    else
        carColor = colors[CYAN];

    DrawRectangle(x + 4, y + 7, 22, 16, carColor);

    // Car windows
    DrawRectangle(x + 9, y + 10, 12, 10, colors[WHITE]);
}


// ============================================================
// DAY 2: DRAW THE PLAYER'S TAXI
// ============================================================

void drawPlayerTaxi(int x, int y) {

    // Yellow taxi for now
    // Taxi colour selection will be added later

    DrawRectangle(x + 4, y + 6, 22, 18, colors[YELLOW]);

    // Windows
    DrawRectangle(x + 9, y + 10, 12, 9, colors[WHITE]);
}


// ============================================================
// DAY 2: DRAW A TREE
// ============================================================

void drawTree(int x, int y) {

    DrawRectangle(x + 13, y + 4, 5, 10, colors[BROWN]);

    DrawCircle(x + 15, y + 18, 10, colors[GREEN]);
}


// ============================================================
// DAY 2: DRAW A BOX
// ============================================================

void drawBox(int x, int y) {

    DrawRectangle(x + 5, y + 5, 20, 20, colors[BROWN]);

    DrawLine(x + 5, y + 5, x + 25, y + 25,
             2, colors[WHITE]);

    DrawLine(x + 5, y + 25, x + 25, y + 5,
             2, colors[WHITE]);
}


// ============================================================
// DAY 2: DRAW A PASSENGER
// ============================================================

void drawPassenger(int x, int y) {

    // Head
    DrawCircle(x + 15, y + 22, 5, colors[ORANGE]);

    // Body
    DrawLine(x + 15, y + 17, x + 15, y + 7,
             3, colors[ORANGE]);

    // Arms
    DrawLine(x + 15, y + 14, x + 7, y + 10,
             2, colors[ORANGE]);

    DrawLine(x + 15, y + 14, x + 23, y + 10,
             2, colors[ORANGE]);

    // Legs
    DrawLine(x + 15, y + 7, x + 9, y + 2,
             2, colors[ORANGE]);

    DrawLine(x + 15, y + 7, x + 21, y + 2,
             2, colors[ORANGE]);
}




// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// ============================================================
//  drawCar
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================
void drawCar() {
    DrawSquare(carX, carY, 20, colors[WHITE]);
}


// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================
void moveDemoCar() {
    if (movingLeft) {
        carX -= 10;             // move left by 10 pixels
        if (carX < 100) {
            movingLeft = false; // reverse direction at the left edge
        }
    } else {
        carX += 10;             // move right by 10 pixels
        if (carX > 900) {
            movingLeft = true;  // reverse direction at the right edge
        }
    }
}


// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {

    // // --- Set background color (Red, Green, Blue, Alpha) ---
    // // All values are between 0.0 (dark) and 1.0 (bright).
    // // Currently set to solid black.
    // glClearColor(0.0, 0.0, 0.0, 1.0);
    // glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

    // // --- Draw game objects ---

    // // A red square near the bottom center (x=400, y=20, size=40)
    // DrawSquare(400, 20, 40, colors[RED]);

    // // A green square in the middle area
    // DrawSquare(250, 250, 20, colors[GREEN]);

    // // Display the player's score in the top-left area
    // DrawString(50, 800, "Score = " + Num2Str(score), colors[MISTY_ROSE]);

    // // A triangle: three corner points, then a color
    // DrawTriangle(300, 450,   // vertex 1 (x1, y1)
    //              340, 450,   // vertex 2 (x2, y2)
    //              320, 490,   // vertex 3 (x3, y3)
    //              colors[MISTY_ROSE]);

    // // A vertical line from (550, 50) to (550, 480) with thickness 10
    // DrawLine(550, 50, 550, 480, 10, colors[MISTY_ROSE]);

    // // Three red circles in a row (like traffic lights or lives)
    // DrawCircle(50, 670, 10, colors[RED]);
    // DrawCircle(70, 670, 10, colors[RED]);
    // DrawCircle(90, 670, 10, colors[RED]);

    // // Some rounded rectangles – (x, y, width, height, color, corner_radius)
    // DrawRoundRect(500, 200,  50, 100, colors[DARK_SEA_GREEN],   70);
    // DrawRoundRect(100, 200, 100,  50, colors[DARK_OLIVE_GREEN],  20);
    // DrawRoundRect(100, 100,  50, 100, colors[DARK_OLIVE_GREEN],  30);
    // DrawRoundRect(200, 100, 100,  50, colors[LIME_GREEN],        40);
    // DrawRoundRect(350, 100, 100,  50, colors[LIME_GREEN],        20);

    // // Draw the player's car
    // drawCar();

    // // Show everything on screen (do not remove this line)
    // glutSwapBuffers();


    glClearColor(0.25, 0.25, 0.25, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the complete 20 x 20 board
    for (int row = 0; row < GRID_SIZE; row++) {

        for (int col = 0; col < GRID_SIZE; col++) {

            int x = BOARD_X + col * CELL_SIZE;
            int y = BOARD_Y + (GRID_SIZE - 1 - row) * CELL_SIZE;

            // Draw road or building
            if (board[row][col] == BUILDING) {
                DrawRectangle(x, y, CELL_SIZE, CELL_SIZE,
                              colors[BLACK]);
            }
            else {
                DrawRectangle(x, y, CELL_SIZE, CELL_SIZE,
                              colors[WHITE]);
            }

            // Draw cell borders
            DrawLine(x, y, x + CELL_SIZE, y, 1, colors[BLACK]);
            DrawLine(x, y, x, y + CELL_SIZE, 1, colors[BLACK]);

            // Draw objects
            switch (board[row][col]) {

                case TAXI:
                    drawPlayerTaxi(x, y);
                    break;

                case OTHER_CAR:
                    drawOtherCar(x, y, row, col);
                    break;

                case TREE:
                    drawTree(x, y);
                    break;

                case BOX:
                    drawBox(x, y);
                    break;

                case PASSENGER:
                    drawPassenger(x, y);
                    break;
            }
        }
    }

    // Board information - outside both loops
    DrawString(210, 65, "Yellow Taxi: Player", colors[YELLOW]);

    DrawString(430, 65,
               "Blue/Orange/Purple/Cyan: Other Cars",
               colors[WHITE]);

    DrawString(210, 35,
               "Green: Trees   Brown: Boxes   Orange: Passengers",
               colors[WHITE]);

    DrawString(750, 750,
               "Passengers: " + Num2Str(passengerCount),
               colors[WHITE]);

    DrawString(750, 710,
               "Score = " + Num2Str(score),
               colors[WHITE]);

    glutSwapBuffers();


}


// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT) {
        carX -= 10;         // move car left
    }
    else if (key == GLUT_KEY_RIGHT) {
        carX += 10;         // move car right
    }
    else if (key == GLUT_KEY_UP) {
        carY += 10;         // move car up
    }
    else if (key == GLUT_KEY_DOWN) {
        carY -= 10;         // move car down
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    // Move the demo car back and forth automatically
    moveDemoCar();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {
    dayOneMemoryPractice();

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator
    // Day 2: Create and initialize the game board
    createBoard();

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    return 0;
}
