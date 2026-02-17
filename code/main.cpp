// ============================================================
// main.cpp
// 2D Rocket Launch Simulation - Main entry point
//
// Project: 2D Rocket Launch Simulation Using Custom
//          Raster Graphics Algorithms
// Subject: ENCT 201 - Computer Graphics and Visualization
//
// Algorithms Implemented:
//   - DDA Line Drawing (Chapter 2.2)
//   - Bresenham's Line Drawing (Chapter 2.2)
//   - Midpoint Circle Algorithm (Chapter 2.3)
//   - Boundary Fill - 4 connected (Chapter 2.6)
//   - Flood Fill - 4 & 8 connected (Chapter 2.7)
//
// Animation & Transformation:
//   - 2D Translation (Chapter 3.1)
//   - 2D Scaling (Chapter 3.1)
//   - Raster Animation (Chapter 7.2)
//   - Particle System (Chapter 7.1)
//
// Environment:
//   - Dynamic background (Chapter 1.2.2)
//   - putpixel stars (Chapter 2.1)
//   - Text display (Chapter 2.11)
// ============================================================

#include <graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include "../include/algorithms.h"
#include "../include/rocket.h"
#include "../include/environment.h"
#include "../include/ui.h"

#define SCREEN_W  800
#define SCREEN_H  600
#define FPS_DELAY 30000

// ---- Linux keyboard helpers ----
void setRawMode(bool enable) {
    static struct termios oldt;
    struct termios newt;
    if (enable) {
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
    } else {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, 0);
    }
}

bool keyPressed() {
    char c;
    return read(STDIN_FILENO, &c, 1) > 0;
}

void waitKey() {
    setRawMode(false);
    getchar();
    setRawMode(true);
}

int main() {
    // ---- Initialize graphics ----
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    
    srand((unsigned int)time(NULL));

    // ---- Initialize scene objects ----
    Rocket  rocket;
    Booster booster;
    Star    stars[MAX_STARS];
    Particle smoke[MAX_SMOKE];

    initRocket(rocket, booster);
    initStars(stars, MAX_STARS);
    initParticles(smoke, MAX_SMOKE);

    // ---- Countdown ----
    runCountdown();

    // Mark rocket as launched
    rocket.launched = true;

    // Track if separation message was shown
    bool separationShown = false;

    // Enable raw non-blocking keyboard input
    setRawMode(true);

    // ---- Main animation loop ----
    // Chapter 7.2 - Raster animation: clear → draw → delay
    while (true) {
        // Step 1: Draw background (altitude-based) - also clears screen
        drawBackground(rocket.altitude);

        // Step 3: Draw stars in space (putpixel - Chapter 2.1)
        drawStars(stars, MAX_STARS, rocket.altitude);

        // Step 4: Draw ground
        drawGround(rocket.altitude);

        // Step 5: Draw clouds (lower atmosphere only)
        drawClouds(rocket.altitude);

        // Step 6: Draw launch pad (disappears as rocket rises)
        drawLaunchPad(rocket.x, rocket.y, rocket.altitude);

        // Step 7: Draw engine flames (if rocket is in launch phase)
        if (rocket.launched && rocket.altitude < 450) {
            // Main engine flame
            drawFlame(rocket.x, rocket.y + 5, rocket.width, 40);

            // Booster flames (if attached)
            if (booster.attached) {
                drawFlame(booster.x - 30, booster.y + 45, 16, 25);
                drawFlame(booster.x + 30, booster.y + 45, 16, 25);
            }

            // Spawn smoke particles at engine
            if (rocket.altitude < 200) {
                spawnSmoke(smoke, MAX_SMOKE, rocket.x - 10, rocket.y + 10);
                spawnSmoke(smoke, MAX_SMOKE, rocket.x + 10, rocket.y + 10);
            }
        }

        // Step 8: Update and draw smoke particles
        updateDrawSmoke(smoke, MAX_SMOKE);

        // Step 9: Draw rocket and booster
        drawRocket(rocket, booster);

        // Step 10: Show stage separation message (once)
        if (rocket.altitude == 150 && !separationShown) {
            separationShown = true;
            showSeparationMessage();
        }

        // Step 11: Draw HUD overlay
        drawHUD(rocket.altitude, 1, booster.attached);

        // Step 12: Update rocket physics
        updateRocket(rocket, booster);

        // Step 13: Frame delay (controls animation speed)
        usleep(FPS_DELAY);

        // Step 14: End condition - reached space
        if (rocket.altitude >= 500) break;

        // ESC key exits
        if (keyPressed()) {
            setRawMode(false);
            closegraph();
            return 0;
        }
    }

    // ---- Mission Success screen ----
    showMissionSuccess();
    setRawMode(false);
    waitKey();

    closegraph();
    return 0;
}
