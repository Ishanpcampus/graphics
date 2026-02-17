// ============================================================
// ui.cpp
// Countdown, HUD display, status messages
//
// Syllabus Coverage:
//   Chapter 2.11 - Text Display
//   Chapter 1.2.2 - Graphics software functions
// ============================================================

#include "../include/graphics_wrapper.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../include/ui.h"
#include "../include/algorithms.h"

#define SCREEN_W 800
#define SCREEN_H 600

// Helper: avoids -Wwrite-strings by casting const char* to char*
static void drawText(int x, int y, const char* s) {
    outtextxy(x, y, (char*)s);
}

// ============================================================
// Countdown sequence: 5...4...3...2...1...LIFTOFF!
// ============================================================
void runCountdown() {
    const char* nums[6] = {"5", "4", "3", "2", "1", "LIFTOFF!"};
    int colors[6] = {WHITE, WHITE, WHITE, YELLOW, LIGHTRED, GREEN};

    for (int i = 0; i < 6; i++) {
        cleardevice();

        // Dark blue background
        for (int y = 0; y < SCREEN_H; y++) {
            ddaLine(0, y, SCREEN_W, y, BLUE);
        }

        setcolor(colors[i]);

        if (i < 5) {
            drawText(SCREEN_W / 2 - 10, SCREEN_H / 2 - 20, nums[i]);

            char label[30];
            sprintf(label, "T - %d seconds", 5 - i);
            setcolor(LIGHTGRAY);
            outtextxy(SCREEN_W / 2 - 60, SCREEN_H / 2 + 40, label);
        } else {
            setcolor(GREEN);
            drawText(SCREEN_W / 2 - 30, SCREEN_H / 2 - 10, "LIFTOFF!");
        }

        // Rocket silhouette using Bresenham (Chapter 2.2)
        int rx = SCREEN_W / 2;
        int ry = SCREEN_H - 100;
        bresenhamLine(rx - 20, ry,      rx + 20, ry,       DARKGRAY);
        bresenhamLine(rx - 20, ry,      rx - 20, ry - 80,  DARKGRAY);
        bresenhamLine(rx + 20, ry,      rx + 20, ry - 80,  DARKGRAY);
        bresenhamLine(rx - 20, ry - 80, rx,      ry - 110, DARKGRAY);
        bresenhamLine(rx + 20, ry - 80, rx,      ry - 110, DARKGRAY);

        usleep(1000000);
    }
}

// ============================================================
// Draw HUD overlay
// ============================================================
void drawHUD(int altitude, int stage, bool boosterAttached) {
    char buf[60];

    // HUD background
    for (int y = 5; y < 90; y++) {
        ddaLine(5, y, 200, y, BLACK);
    }

    // HUD border (Bresenham - Chapter 2.2)
    bresenhamLine(5,   5,  200, 5,  LIGHTGREEN);
    bresenhamLine(200, 5,  200, 90, LIGHTGREEN);
    bresenhamLine(200, 90, 5,   90, LIGHTGREEN);
    bresenhamLine(5,   90, 5,   5,  LIGHTGREEN);

    setcolor(LIGHTGREEN);

    sprintf(buf, "ALT: %d km", altitude);
    outtextxy(12, 12, buf);

    if (!boosterAttached)  sprintf(buf, "STAGE: 2");
    else if (altitude > 0) sprintf(buf, "STAGE: 1");
    else                   sprintf(buf, "STAGE: PRE");
    outtextxy(12, 30, buf);

    if (altitude < 200)      sprintf(buf, "ZONE: LOWER ATMO");
    else if (altitude < 400) sprintf(buf, "ZONE: UPPER ATMO");
    else                     sprintf(buf, "ZONE: SPACE");
    outtextxy(12, 48, buf);

    sprintf(buf, "MET: %d s", altitude / 3);
    outtextxy(12, 66, buf);
}

// ============================================================
// Stage separation message
// ============================================================
void showSeparationMessage() {
    setcolor(YELLOW);
    drawText(SCREEN_W / 2 - 80, SCREEN_H / 2 - 20, "STAGE SEPARATION!");
    usleep(1500000);
}

// ============================================================
// Mission success screen
// ============================================================
void showMissionSuccess() {
    usleep(500000);
    cleardevice();

    for (int y = 0; y < SCREEN_H; y++) {
        ddaLine(0, y, SCREEN_W, y, BLACK);
    }

    // Stars (Chapter 2.1 - putpixel)
    for (int i = 0; i < 300; i++) {
        putpixel(rand() % SCREEN_W, rand() % SCREEN_H, WHITE);
    }

    setcolor(GREEN);
    drawText(SCREEN_W / 2 - 70, SCREEN_H / 2 - 80, "MISSION SUCCESS!");

    setcolor(YELLOW);
    drawText(SCREEN_W / 2 - 100, SCREEN_H / 2 - 40, "Rocket has reached SPACE!");

    setcolor(LIGHTGRAY);
    drawText(SCREEN_W / 2 - 120, SCREEN_H / 2 + 20, "2D Rocket Simulation - ENCT 201");
    drawText(SCREEN_W / 2 - 90,  SCREEN_H / 2 + 40, "Computer Graphics Project");

    // Orbit decoration (Chapter 2.3 - midpoint circle)
    midpointCircle(SCREEN_W / 2, SCREEN_H / 2 + 120, 40, LIGHTBLUE);
    midpointCircle(SCREEN_W / 2, SCREEN_H / 2 + 120, 41, LIGHTBLUE);

    // Rocket at orbit (Bresenham - Chapter 2.2)
    int rx = SCREEN_W / 2 + 40;
    int ry = SCREEN_H / 2 + 120;
    bresenhamLine(rx - 4, ry,      rx + 4, ry,      WHITE);
    bresenhamLine(rx - 4, ry,      rx - 4, ry - 12, WHITE);
    bresenhamLine(rx + 4, ry,      rx + 4, ry - 12, WHITE);
    bresenhamLine(rx - 4, ry - 12, rx,     ry - 18, WHITE);
    bresenhamLine(rx + 4, ry - 12, rx,     ry - 18, WHITE);

    setcolor(WHITE);
    drawText(SCREEN_W / 2 - 70, SCREEN_H - 40, "Press any key to exit");
}
