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
#include <cmath>     // for cos, sin, sqrt, etc.

using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 10;
int carY = 750;

// The player's score (increases as the game progresses).
int score = 0;

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = true;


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
// custom colurs 
float myBrown[] = {0.36, 0.20, 0.14};
float myYellow[] = {1.0, 0.92, 0.0};
// treesss
float treeBrown[] = {0.65, 0.38, 0.18};
float treeGreen[] = {0.0, 0.6, 0.1};
float white[] = {1.0, 1.0, 1.0};
float coneOrange[] = {1.0, 0.35, 0.0};
float coneBlack[] = {0.1, 0.1, 0.1};
float wheelGrey[] = {0.3, 0.3, 0.3};
void drawCar() {
    // Temporary visible taxi body for testing
   DrawRectangle(carX, carY, 50, 30, myYellow);

    // Two black wheels
    DrawCircle(carX + 10, carY, 6, wheelGrey);
DrawCircle(carX + 40, carY, 6, wheelGrey);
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

//to draw traffic cones
void DrawCone(int x, int y)
{
    // Orange triangle
    DrawTriangle(x, y, x + 40, y, x + 20, y + 50, coneOrange);

    // Black base
    DrawRectangle(x - 5, y - 5, 50, 5, coneBlack);
}
//to draw trees
void DrawTree(int x, int y)
{
    // Tree trunk
    DrawRectangle(x - 5, y, 10, 25, treeBrown);

    // Tree leaves
    DrawCircle(x, y + 35, 20, treeGreen);
}
void GameDisplay()
{
    // Black background is repreentaion of road
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    // Brown rectangles are the representation of soil
    DrawRectangle(168, 95, 114, 650, myBrown);
    DrawRectangle(464, 95, 117, 628, myBrown);
    DrawRectangle(734, 106, 81, 632, myBrown);

    // Yellow rectangles - first column are the representaion 
    //of buildings ans also used to enhance the road
    DrawRectangle(69, 644, 27, 153, myYellow);
    DrawRectangle(69, 417, 27, 157, myYellow);
    DrawRectangle(69, 174, 27, 161, myYellow);

    // Second road
    DrawRectangle(354, 591, 30, 177, myYellow);
    DrawRectangle(357, 374, 30, 168, myYellow);
    DrawRectangle(357, 130, 30, 175, myYellow);

    // Third road
    DrawRectangle(639, 588, 36, 192, myYellow);
    DrawRectangle(639, 342, 36, 170, myYellow);
    DrawRectangle(639, 94, 36, 157, myYellow);

    // Fourth road
    DrawRectangle(895, 622, 29, 172, myYellow);
    DrawRectangle(895, 342, 29, 164, myYellow);
    DrawRectangle(895, 85, 29, 192, myYellow);
    // White boundary lines
// First patch
DrawRectangle(165, 0, 3, 840, white);
DrawRectangle(282, 0, 3, 840, white);

// Second patch
DrawRectangle(461, 0, 3, 840, white);
DrawRectangle(581, 0, 3, 840, white);

// Third patch
DrawRectangle(731, 0, 3, 840, white);
DrawRectangle(815, 0, 3, 840, white);
    //trees on first soil  column
DrawTree(225, 599);
DrawTree(225, 389);
DrawTree(225, 181);

// trees on second soil column
DrawTree(522, 599);
DrawTree(522, 389);
DrawTree(522, 181);

// Trees on third soil column
DrawTree(775, 599);
DrawTree(775, 389);
DrawTree(775, 181);
//trafic cone which represent the obstacles instead of boxes
DrawCone(290, 650);
DrawCone(550, 400);
DrawCone(950, 500);
DrawCone(290, 200);
// Draw car
drawCar();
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

    // Automatic demo movement is paused while testing taxi visibility.
    // Arrow keys will move the taxi.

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

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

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
