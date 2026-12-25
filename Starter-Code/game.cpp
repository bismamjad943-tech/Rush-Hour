
#include "util.h"
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Player taxi position
int carX = 10;
int carY = 750;

int score = 0;
bool collision = false;
bool movingLeft = true;
string statusMessage = "";

// Passenger positions
int passengerX[3] = {25, 410, 700};
int passengerY[3] = {200, 400, 600};

bool passengerActive[3] = {true, true, true};

// Custom colours
float myBrown[] = {0.36, 0.20, 0.14};
float myYellow[] = {1.0, 0.92, 0.0};

float treeBrown[] = {0.65, 0.38, 0.18};
float treeGreen[] = {0.0, 0.6, 0.1};

float white[] = {1.0, 1.0, 1.0};
float coneOrange[] = {1.0, 0.35, 0.0};
float coneBlack[] = {0.1, 0.1, 0.1};
float wheelGrey[] = {0.3, 0.3, 0.3};

// Traffic taxi colours
float trafficPurple[] = {0.6, 0.0, 0.8};
float trafficCyan[] = {0.0, 0.8, 0.9};

// Traffic taxi positions and movement
int trafficX[2] = {50, 400};
int trafficY[2] = {150, 500};
int trafficDX[2] = {0, 0};
int trafficDY[2] = {1, -1};

int trafficSpeed[2] = {5, 7};
int trafficDirection[2] = {1, -1};
void generateRandomTraffic() {
    for(int i = 0; i < 2; i++) {

        int area = rand() % 3;

        if(area == 0) {
            trafficX[i] = 20 + rand() % 130;
        }
        else if(area == 1) {
            trafficX[i] = 170 + rand() % 110;
        }
        else {
            trafficX[i] = 465 + rand() % 350;
        }

        trafficY[i] = 100 + rand() % 650;

        int direction = rand() % 4;

        trafficDX[i] = (direction == 2) ? 1 :
                       (direction == 3) ? -1 : 0;

        trafficDY[i] = (direction == 0) ? 1 :
                       (direction == 1) ? -1 : 0;
    }
}


// Canvas size
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// Player taxi
void drawCar() {
    DrawRectangle(carX, carY, 50, 30, myYellow);

    DrawCircle(carX + 10, carY, 6, wheelGrey);
    DrawCircle(carX + 40, carY, 6, wheelGrey);
}


// Passenger drawing
void drawPassenger(int x, int y) {
    DrawRectangle(x, y, 20, 30, white);
    DrawCircle(x + 10, y + 38, 8, white);
}


// Traffic taxis drawing
void drawTrafficTaxis() {
    for(int i = 0; i < 2; i++) {

        if(i == 0) {
            DrawRectangle(trafficX[i], trafficY[i],
                          50, 30, trafficPurple);
        }
        else {
            DrawRectangle(trafficX[i], trafficY[i],
                          50, 30, trafficCyan);
        }

        DrawCircle(trafficX[i] + 10, trafficY[i], 6, wheelGrey);
        DrawCircle(trafficX[i] + 40, trafficY[i], 6, wheelGrey);
    }
}


// Traffic cones
void DrawCone(int x, int y) {
    DrawTriangle(x, y, x + 40, y, x + 20, y + 50, coneOrange);
    DrawRectangle(x - 5, y - 5, 50, 5, coneBlack);
}


// Trees
void DrawTree(int x, int y) {
    DrawRectangle(x - 5, y, 10, 25, treeBrown);
    DrawCircle(x, y + 35, 20, treeGreen);
}


// Game display
void GameDisplay() {

    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    // Soil columns
    DrawRectangle(168, 95, 114, 650, myBrown);
    DrawRectangle(464, 95, 117, 628, myBrown);
    DrawRectangle(734, 106, 81, 632, myBrown);

    // First road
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
    DrawRectangle(165, 0, 3, 840, white);
    DrawRectangle(282, 0, 3, 840, white);

    DrawRectangle(461, 0, 3, 840, white);
    DrawRectangle(581, 0, 3, 840, white);

    DrawRectangle(731, 0, 3, 840, white);
    DrawRectangle(815, 0, 3, 840, white);

    // Trees on first soil column
    DrawTree(225, 599);
    DrawTree(225, 389);
    DrawTree(225, 181);

    // Trees on second soil column
    DrawTree(522, 599);
    DrawTree(522, 389);
    DrawTree(522, 181);

    // Trees on third soil column
    DrawTree(775, 599);
    DrawTree(775, 389);
    DrawTree(775, 181);

    // Traffic cones
    DrawCone(290, 650);
    DrawCone(550, 400);
    DrawCone(950, 500);
    DrawCone(290, 200);

    // Passengers
    for(int i = 0; i < 3; i++) {
        if(passengerActive[i]) {
            drawPassenger(passengerX[i], passengerY[i]);
        }
    }

    // Moving traffic taxis
    drawTrafficTaxis();
    DrawString(20, 800, "Score: " + to_string(score), colors[WHITE]);
DrawString(750, 800, statusMessage, colors[WHITE]);
    // Player taxi
    drawCar();

    glutSwapBuffers();
}


// Arrow key controls
void NonPrintableKeys(int key, int x, int y) {

    int newX = carX;
    int newY = carY;

    if(key == GLUT_KEY_LEFT)
        newX -= 10;
    else if(key == GLUT_KEY_RIGHT)
        newX += 10;
    else if(key == GLUT_KEY_UP)
        newY += 10;
    else if(key == GLUT_KEY_DOWN)
        newY -= 10;

    // Screen boundaries
    if(newX < 0 || newY < 0 ||
       newX + 50 > 1020 || newY + 30 > 840)
        return;

    // Traffic car collision
    for(int i = 0; i < 2; i++) {

        if(newX < trafficX[i] + 50 &&
           newX + 50 > trafficX[i] &&
           newY < trafficY[i] + 30 &&
           newY + 30 > trafficY[i]) {

            score -= 5;
            cout << "Traffic collision! Score: " << score << endl;
            return;
        }
    }

    carX = newX;
    carY = newY;

    glutPostRedisplay();
}


// Keyboard controls
void PrintableKeys(unsigned char key, int x, int y) {

    if(key == 27) {
        exit(0);
    }

    // Passenger pickup using Spacebar
    if(key == ' ') {

        for(int i = 0; i < 3; i++) {

            if(passengerActive[i] &&
               carX < passengerX[i] + 30 &&
               carX + 50 > passengerX[i] &&
               carY < passengerY[i] + 40 &&
               carY + 30 > passengerY[i]) {

                passengerActive[i] = false;
statusMessage = "Passenger Picked!";
                cout << "Passenger picked up!" << endl;
                break;
            }
        }
    }

    glutPostRedisplay();
}
// blocking prevention
bool isBlocked(int x, int y, int carIndex) {
    // Screen boundaries
if(x < 0 || y < 0 || x + 50 > 1020 || y + 30 > 840)
    return true;

   // Yellow buildings
int bx[] = {69, 69, 69, 354, 357, 357,
            639, 639, 639, 895, 895, 895};

int by[] = {644, 417, 174, 591, 374, 130,
            588, 342, 94, 622, 342, 85};

int bw[] = {27, 27, 27, 30, 30, 30,
            36, 36, 36, 29, 29, 29};

int bh[] = {153, 157, 161, 177, 168, 175,
            192, 170, 157, 172, 164, 192};

for(int i = 0; i < 12; i++) {
    if(x < bx[i] + bw[i] && x + 50 > bx[i] &&
       y < by[i] + bh[i] && y + 30 > by[i])
        return true;
}
        // Trees
int treeX[] = {225, 522, 775};
int treeY[] = {599, 389, 181};

for(int i = 0; i < 3; i++) {
    for(int j = 0; j < 3; j++) {

        if(x < treeX[i] + 20 && x + 50 > treeX[i] - 20 &&
           y < treeY[j] + 55 && y + 30 > treeY[j])
            return true;
    }
}

// Traffic cones
int coneX[] = {290, 550, 950, 290};
int coneY[] = {650, 400, 500, 200};

for(int i = 0; i < 4; i++) {
    if(x < coneX[i] + 45 && x + 50 > coneX[i] - 5 &&
       y < coneY[i] + 50 && y + 30 > coneY[i] - 5)
        return true;
}

    // Other traffic cars
    for(int i = 0; i < 2; i++) {
        if(i == carIndex) continue;

        if(x < trafficX[i] + 50 && x + 50 > trafficX[i] &&
           y < trafficY[i] + 30 && y + 30 > trafficY[i])
            return true;
    }

    return false;
}


// Timer: moves traffic taxis

void Timer(int value)
{
    for(int i = 0; i < 2; i++)
    {
        int newX = trafficX[i] + trafficDX[i] * trafficSpeed[i];
        int newY = trafficY[i] + trafficDY[i] * trafficSpeed[i];

        if(isBlocked(newX, newY, i))
        {
            bool moved = false;

            for(int attempt = 0; attempt < 4; attempt++)
            {
                int direction = rand() % 4;

                int dx = 0, dy = 0;

                if(direction == 0) dy = 1;
                else if(direction == 1) dy = -1;
                else if(direction == 2) dx = 1;
                else dx = -1;

                int testX = trafficX[i] + dx * trafficSpeed[i];
                int testY = trafficY[i] + dy * trafficSpeed[i];

                if(!isBlocked(testX, testY, i))
                {
                    trafficDX[i] = dx;
                    trafficDY[i] = dy;
                    moved = true;
                    break;
                }
            }

            if(!moved)
{
    trafficDX[i] *= -1;
    trafficDY[i] *= -1;
}
        }
        else
        {
            trafficX[i] = newX;
            trafficY[i] = newY;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(100, Timer, 0);
}


// Mouse movement
void MouseMoved(int x, int y) {
    glutPostRedisplay();
}


// Mouse drag
void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}


// Mouse click
void MouseClicked(int button, int state, int x, int y) {

    if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// Main function
int main(int argc, char* argv[]) {

    int windowWidth = 1020;
    int windowHeight = 840;

    InitRandomizer();
    generateRandomTraffic();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(windowWidth, windowHeight);

    glutCreateWindow("Rush Hour - Department of Computing");

    SetCanvasSize(windowWidth, windowHeight);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);

    glutTimerFunc(100, Timer, 0);

    glutMainLoop();

    return 0;
}
