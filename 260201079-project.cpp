#include "Starter-Code/util.h"
void Display()
{
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    // Grey vertical grid lines
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_LINES);

    for (int x = 0; x <= 800; x += 40)
    {
        glVertex2i(x, 0);
        glVertex2i(x, 600);
    }

    glEnd();

    // Black buildings
    DrawRectangle(60, 480, 100, 25, colors[BLACK]);
    DrawRectangle(260, 480, 300, 25, colors[BLACK]);
    DrawRectangle(260, 310, 80, 25, colors[BLACK]);
    DrawRectangle(60, 300, 60, 25, colors[BLACK]);

    glutSwapBuffers();
}