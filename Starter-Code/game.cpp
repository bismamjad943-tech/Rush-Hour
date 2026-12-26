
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
bool passengerPicked = false;
int destinationX = 0;
int destinationY = 0;
bool destinationActive = false;

// Passenger positions
int passengerX[5] = {0, 0, 0, 0, 0};
int passengerY[5] = {0, 0, 0, 0, 0};

bool passengerActive[5] = {true, true, true, false, false};
bool passengerHit[5] = {false, false, false, false, false};
bool isPassengerBlocked(int x, int y);
void spawnPassenger(int slot);
bool isDestinationBlocked(int x, int y);
bool gameOver = false;
int timeLeft = 180;
bool trafficOvertaken[5] = {false, false, false, false, false};
bool gameStarted = true;
void generatePassengers();
bool showStartMenu = true;
void GameClock(int value);
// Custom colours
float myBrown[] = {0.36, 0.20, 0.14};
float myYellow[] = {1.0, 0.92, 0.0};
float myRed[] = {1.0, 0.0, 0.0};
float* playerColor = myYellow;
bool showNameInput = false;
string playerName = "";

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
int trafficX[5] = {50, 400, 0, 0, 0};
int trafficY[5] = {150, 500, 0, 0, 0};

int trafficDX[5] = {0, 0, 0, 0, 0};
int trafficDY[5] = {1, -1, 0, 0, 0};

int trafficSpeed[5] = {5, 7, 0, 0, 0};

int totalTraffic = 2;
int deliveredPassengers = 0;


int trafficDirection[2] = {1, -1};
bool isBlocked(int x, int y, int carIndex);

void generateRandomTraffic() {

    for(int i = 0; i < 2; i++) {

        bool blocked;

        do {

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

            blocked = isBlocked(trafficX[i], trafficY[i], i);

        } while(blocked);

        int direction = rand() % 4;

        trafficDX[i] = (direction == 2) ? 1 :
                       (direction == 3) ? -1 : 0;

        trafficDY[i] = (direction == 0) ? 1 :
                       (direction == 1) ? -1 : 0;

        trafficSpeed[i] = 5 + i * 2;
    }
}

void addTrafficCar() {

    if(totalTraffic >= 5)
        return;

    int i = totalTraffic;
    bool blocked;

    do {
        int area = rand() % 3;

        if(area == 0)
            trafficX[i] = 20 + rand() % 130;
        else if(area == 1)
            trafficX[i] = 170 + rand() % 110;
        else
            trafficX[i] = 465 + rand() % 350;

        trafficY[i] = 100 + rand() % 650;

        blocked = isBlocked(trafficX[i], trafficY[i], i);

    } while(blocked);

    int direction = rand() % 4;

    trafficDX[i] = (direction == 2) ? 1 :
                   (direction == 3) ? -1 : 0;

    trafficDY[i] = (direction == 0) ? 1 :
                   (direction == 1) ? -1 : 0;

    trafficSpeed[i] = 5 + i;

    totalTraffic++;

    cout << "New traffic car added!" << endl;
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
   DrawRectangle(carX, carY, 50, 30, playerColor);

    DrawCircle(carX + 10, carY, 6, wheelGrey);
    DrawCircle(carX + 40, carY, 6, wheelGrey);
}


// Passenger drawing
void drawPassenger(int x, int y) {
    DrawRectangle(x, y, 20, 30, white);
    DrawCircle(x + 10, y + 38, 8, white);
}
// emoji 
// Crying sad emoji
// Small crying emoji
void drawSadEmoji(int x, int y) {

    float yellowFace[] = {1.0, 0.85, 0.0};
    float blackEyes[] = {0.0, 0.0, 0.0};
    float blueTears[] = {0.0, 0.5, 1.0};
    float pinkMouth[] = {1.0, 0.2, 0.5};

    // Yellow face
    DrawCircle(x, y, 25, yellowFace);

    // Black eyes
    DrawCircle(x - 9, y + 7, 5, blackEyes);
    DrawCircle(x + 9, y + 7, 5, blackEyes);

    // Blue tears
    DrawRectangle(x - 13, y - 23, 5, 25, blueTears);
    DrawRectangle(x + 8, y - 23, 5, 25, blueTears);

    // Pink mouth
    DrawCircle(x, y - 10, 5, pinkMouth);
}

// Traffic taxis drawing
void drawTrafficTaxis() {
   for(int i = 0; i < totalTraffic; i++) {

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

    // Start Menu
    if(showStartMenu) {

        DrawString(400, 600, "RUSH HOUR", colors[YELLOW]);
        DrawString(350, 500, "Press 1 - Red Taxi", colors[WHITE]);
        DrawString(350, 450, "Press 2 - Yellow Taxi", colors[WHITE]);
        DrawString(350, 400, "Press 3 - Random Taxi", colors[WHITE]);
        DrawString(350, 350, "Press ENTER to Continue", colors[WHITE]);

        glutSwapBuffers();
        return;
    }

    // Name Entry Screen
    if(showNameInput) {

        DrawString(350, 600, "ENTER YOUR NAME:", colors[WHITE]);
        DrawString(350, 550, playerName, colors[WHITE]);
        DrawString(350, 450, "Press ENTER to Start Game", colors[WHITE]);

        glutSwapBuffers();
        return;
    }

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

    // Trees
    DrawTree(225, 599);
    DrawTree(225, 389);
    DrawTree(225, 181);

    DrawTree(522, 599);
    DrawTree(522, 389);
    DrawTree(522, 181);

    DrawTree(775, 599);
    DrawTree(775, 389);
    DrawTree(775, 181);

    // Traffic cones
    DrawCone(290, 650);
    DrawCone(550, 400);
    DrawCone(950, 500);
    DrawCone(290, 200);

    // Passengers
    for(int i = 0; i < 5; i++) {
        if(passengerActive[i]) {
            drawPassenger(passengerX[i], passengerY[i]);
        }
    }

    // Traffic taxis
    drawTrafficTaxis();

    // Score, Player Name and Time
    DrawString(10, 800, "Score: " + to_string(score), colors[WHITE]);

    DrawString(5, 45, "Player: " + playerName, colors[WHITE]);

    DrawString(5,20,
        "Time: " + to_string(timeLeft / 60) +
        ":" + (timeLeft % 60 < 10 ? "0" : "") +
        to_string(timeLeft % 60),
        colors[WHITE]);

    if(!gameOver) {
        DrawString(750, 800, statusMessage, colors[WHITE]);
    }

    // Passenger destination
    if(destinationActive) {
        DrawCircle(destinationX, destinationY, 15, colors[GREEN]);
    }

    // Game Over
    if(gameOver) {

        if(score >= 100) {
            DrawString(450, 500, "YOU WIN!", colors[GREEN]);
        }
        else {
            DrawString(400, 500, "GAME OVER!", colors[RED]);
            drawSadEmoji(530, 510);
        }

        DrawString(430, 400,
                   "Final Score: " + to_string(score),
                   colors[WHITE]);

        DrawString(400, 350, "Press R to Restart", colors[RED]);
    }

    drawCar();

    glutSwapBuffers();
}

// Player arrow key controls
void PrintableKeys(unsigned char key, int x, int y) {

    if(key == 27) {
        exit(0);
    }

    // Start Menu
    if(showStartMenu) {

        if(key == '1') {
            playerColor = myRed;
        }
        else if(key == '2') {
            playerColor = myYellow;
        }
        else if(key == '3') {
            if(rand() % 2 == 0)
                playerColor = myRed;
            else
                playerColor = myYellow;
        }
        else if(key == 13) {
            showStartMenu = false;
            showNameInput = true;
        }

        glutPostRedisplay();
        return;
    }

    // Name Entry
    if(showNameInput) {

        if(key == 13 && playerName.length() > 0) {
            showNameInput = false;
            glutTimerFunc(1000, GameClock, 0);
        }
        else if(key == 8 && playerName.length() > 0) {
            playerName.pop_back();
        }
        else if(key >= 32 && key <= 126 &&
                playerName.length() < 15) {
            playerName += key;
        }

        glutPostRedisplay();
        return;
    }

    // Restart
    if(gameOver && (key == 'r' || key == 'R')) {

        gameOver = false;
        score = 0;
        carX = 10;
        carY = 750;
        collision = false;
        timeLeft = 180;
        statusMessage = "";
        passengerPicked = false;
        destinationActive = false;
        deliveredPassengers = 0;

        totalTraffic = 2;

        generatePassengers();
        generateRandomTraffic();

        for(int i = 0; i < 5; i++) {
            trafficOvertaken[i] = false;
            passengerHit[i] = false;
        }

        glutTimerFunc(1000, GameClock, 0);
        glutPostRedisplay();
        return;
    }

    if(gameOver)
        return;

    // Passenger pickup and delivery
    if(key == ' ') {

        for(int i = 0; i < 5; i++) {

            if(passengerActive[i] &&
               carX < passengerX[i] + 30 &&
               carX + 50 > passengerX[i] &&
               carY < passengerY[i] + 40 &&
               carY + 30 > passengerY[i]) {

                passengerActive[i] = false;
                spawnPassenger(i);

                statusMessage = "Passenger Picked!";
                passengerPicked = true;

                do {
                    destinationX = 20 + rand() % 950;
                    destinationY = 20 + rand() % 780;
                } while(isDestinationBlocked(destinationX, destinationY));

                destinationActive = true;

                cout << "Passenger picked up!" << endl;
                break;
            }
        }

        // Passenger delivery
        if(passengerPicked && destinationActive &&
           carX < destinationX + 15 &&
           carX + 50 > destinationX - 15 &&
           carY < destinationY + 15 &&
           carY + 30 > destinationY - 15) {

            destinationActive = false;
            passengerPicked = false;
            score += 10;
            statusMessage = "Passenger Delivered! +10";

            deliveredPassengers++;

            if(deliveredPassengers % 2 == 0) {

                addTrafficCar();

                for(int i = 0; i < totalTraffic; i++) {
                    if(trafficSpeed[i] < 10) {
                        trafficSpeed[i] += 1;
                    }
                }

                statusMessage = "Traffic Increased!";
            }

            cout << "Passenger delivered! Score: "
                 << score << endl;
        }
    }

    glutPostRedisplay();
}
// Arrow key controls
void NonPrintableKeys(int key, int x, int y) {
    if(gameOver)
    return;
    
    int newX = carX;
    int newY = carY;

    if(key == GLUT_KEY_LEFT) newX -= 10;
    else if(key == GLUT_KEY_RIGHT) newX += 10;
    else if(key == GLUT_KEY_UP) newY += 10;
    else if(key == GLUT_KEY_DOWN) newY -= 10;

    if(newX < 0 || newY < 0 ||
       newX + 50 > 1020 || newY + 30 > 840)
        return;

   // Traffic collision
for(int i = 0; i < totalTraffic; i++) {

    if(newX < trafficX[i] + 50 &&
       newX + 50 > trafficX[i] &&
       newY < trafficY[i] + 30 &&
       newY + 30 > trafficY[i]) {

        score -= 5;
        statusMessage = "Traffic Collision! -5";

        cout << "Traffic collision! Score: "
             << score << endl;

        glutPostRedisplay();
        return;
    }
}
// Obstacle collision
if(isBlocked(newX, newY, -1)) {
    score -= 4;
    statusMessage = "Obstacle Hit! -4";
    cout << "Obstacle collision! Score: " << score << endl;
    glutPostRedisplay();
    return;
}


// Overtaking detection
for(int i = 0; i < totalTraffic; i++) {

    int oldAhead =
        (carX - trafficX[i]) * trafficDX[i] +
        (carY - trafficY[i]) * trafficDY[i];

    int newAhead =
        (newX - trafficX[i]) * trafficDX[i] +
        (newY - trafficY[i]) * trafficDY[i];

    int sideDistance =
        abs((newX - trafficX[i]) * trafficDY[i] -
            (newY - trafficY[i]) * trafficDX[i]);

    int movingSameDirection =
        (newX - carX) * trafficDX[i] +
        (newY - carY) * trafficDY[i];

    if(!trafficOvertaken[i] &&
       oldAhead <= 0 &&
       newAhead > 0 &&
       sideDistance < 60 &&
       movingSameDirection > 0) {

        score += 1;
        trafficOvertaken[i] = true;

        statusMessage = "Overtake Bonus! +1";

        cout << "Overtake! Score: "
             << score << endl;
    }
}
// Passenger collision penalty
// Passenger collision penalty
if(passengerPicked) {

    for(int i = 0; i < 5; i++) {

        if(passengerActive[i] &&
           newX < passengerX[i] + 20 &&
           newX + 50 > passengerX[i] &&
           newY < passengerY[i] + 40 &&
           newY + 30 > passengerY[i]) {

            if(!passengerHit[i]) {
                score -= 5;
                passengerHit[i] = true;
                statusMessage = "Passenger Hit! -5";
            }
        }
        else {
            passengerHit[i] = false;
        }
    }
}
    carX = newX;
    carY = newY;

    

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
    for(int i = 0; i < totalTraffic; i++) {
    if(i == carIndex) continue;

    if(x < trafficX[i] + 50 && x + 50 > trafficX[i] &&
       y < trafficY[i] + 30 && y + 30 > trafficY[i])
        return true;
}

    return false;
}
bool isPassengerBlocked(int x, int y) {

    if(x < 0 || y < 0 || x + 20 > 1020 || y + 40 > 840)
        return true;

    // Yellow buildings
    int bx[] = {69,69,69,354,357,357,639,639,639,895,895,895};
    int by[] = {644,417,174,591,374,130,588,342,94,622,342,85};
    int bw[] = {27,27,27,30,30,30,36,36,36,29,29,29};
    int bh[] = {153,157,161,177,168,175,192,170,157,172,164,192};

    for(int i = 0; i < 12; i++) {
        if(x < bx[i]+bw[i] && x+20 > bx[i] &&
           y < by[i]+bh[i] && y+40 > by[i])
            return true;
    }

    // Trees
    int treeX[] = {225,522,775};
    int treeY[] = {599,389,181};

    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(x < treeX[i]+20 && x+20 > treeX[i]-20 &&
               y < treeY[j]+55 && y+40 > treeY[j])
                return true;
        }
    }

    // Cones
    int coneX[] = {290,550,950,290};
    int coneY[] = {650,400,500,200};

    for(int i = 0; i < 4; i++) {
        if(x < coneX[i]+45 && x+20 > coneX[i]-5 &&
           y < coneY[i]+50 && y+40 > coneY[i]-5)
            return true;
    }

    // Traffic cars
    for(int i = 0; i < totalTraffic; i++) {
        if(x < trafficX[i]+50 && x+20 > trafficX[i] &&
           y < trafficY[i]+30 && y+40 > trafficY[i])
            return true;
    }

    return false;
}
//avoiding spawning of sestination on obstacles

bool isDestinationBlocked(int x, int y) {

    // Trees
    int treeX[] = {225, 522, 775};
    int treeY[] = {599, 389, 181};

    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {

            if(x - 15 < treeX[i] + 20 &&
               x + 15 > treeX[i] - 20 &&
               y - 15 < treeY[j] + 55 &&
               y + 15 > treeY[j])
                return true;
        }
    }

    // Traffic cones
    int coneX[] = {290, 550, 950, 290};
    int coneY[] = {650, 400, 500, 200};

    for(int i = 0; i < 4; i++) {

        if(x - 15 < coneX[i] + 45 &&
           x + 15 > coneX[i] - 5 &&
           y - 15 < coneY[i] + 50 &&
           y + 15 > coneY[i] - 5)
            return true;
    }

    // Traffic cars
    for(int i = 0; i < totalTraffic; i++) {

        if(x - 15 < trafficX[i] + 50 &&
           x + 15 > trafficX[i] &&
           y - 15 < trafficY[i] + 30 &&
           y + 15 > trafficY[i])
            return true;
    }

    // Yellow buildings
    int bx[] = {69,69,69,354,357,357,
                639,639,639,895,895,895};

    int by[] = {644,417,174,591,374,130,
                588,342,94,622,342,85};

    int bw[] = {27,27,27,30,30,30,
                36,36,36,29,29,29};

    int bh[] = {153,157,161,177,168,175,
                192,170,157,172,164,192};

    for(int i = 0; i < 12; i++) {

        if(x - 15 < bx[i] + bw[i] &&
           x + 15 > bx[i] &&
           y - 15 < by[i] + bh[i] &&
           y + 15 > by[i])
            return true;
    }

    return false;
}

// genrate passenger
void generatePassengers() {
    int count = 0;

    for(int i = 0; i < 5; i++) {
        passengerActive[i] = false;
    }

    while(count < 3) {
        int x = 20 + rand() % 950;
        int y = 20 + rand() % 780;

        if(!isPassengerBlocked(x, y)) {
            bool overlap = false;

            for(int j = 0; j < 5; j++) {
                if(passengerActive[j] &&
                   x < passengerX[j] + 20 &&
                   x + 20 > passengerX[j] &&
                   y < passengerY[j] + 40 &&
                   y + 40 > passengerY[j]) {
                    overlap = true;
                }
            }

            if(!overlap) {
                passengerX[count] = x;
                passengerY[count] = y;
                passengerActive[count] = true;
                cout << "Passenger spawned at: " << x << ", " << y << endl;
                count++;
            }
        }
    }
}
// passenger spawning
void spawnPassenger(int slot) {

    int x, y;
    bool overlap;

    do {
        x = 20 + rand() % 950;
        y = 20 + rand() % 780;

        overlap = isPassengerBlocked(x, y);

        for(int j = 0; j < 5; j++) {
            if(passengerActive[j] &&
               x < passengerX[j] + 20 &&
               x + 20 > passengerX[j] &&
               y < passengerY[j] + 40 &&
               y + 40 > passengerY[j]) {
                overlap = true;
            }
        }

        if(x < carX + 50 && x + 20 > carX &&
           y < carY + 30 && y + 40 > carY)
            overlap = true;

    } while(overlap);

    passengerX[slot] = x;
    passengerY[slot] = y;
    passengerActive[slot] = true;

    cout << "New passenger spawned!" << endl;
}

// Timer: moves traffic taxis

void Timer(int value)
{
    for(int i = 0; i < totalTraffic; i++)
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

                if(!isBlocked(testX, testY, i) &&
   !(testX < carX + 50 && testX + 50 > carX &&
     testY < carY + 30 && testY + 30 > carY))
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

void GameClock(int value) {

    if(showStartMenu) {
        glutTimerFunc(1000, GameClock, 0);
        return;
    }

    if(gameOver)
        return;

    timeLeft--;

    if(timeLeft <= 0) {

        timeLeft = 0;
        gameOver = true;

        if(score >= 100)
            statusMessage = "You Win!";
        else
            statusMessage = "Game Over!";
    }

    glutPostRedisplay();

    if(!gameOver)
        glutTimerFunc(1000, GameClock, 0);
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
    cout << "Before passenger function" << endl;
generatePassengers();
cout << "After passenger function" << endl;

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
