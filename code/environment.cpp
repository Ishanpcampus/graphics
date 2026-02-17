// ============================================================
// environment.cpp - Scene environment
// ============================================================

#include "../include/graphics_wrapper.h"
#include <stdlib.h>
#include <math.h>
#include "../include/environment.h"
#include "../include/algorithms.h"

#define SCREEN_W 800
#define SCREEN_H 600

static int cloudX[4] = {80, 250, 480, 670};
static int cloudY[4] = {120, 180, 140, 200};

// ============================================================
// Draw background - use setbkcolor + cleardevice for speed
// Then use DDA for ground band only (demonstrates algorithm)
// ============================================================
void drawBackground(int altitude) {
    int color;
    if      (altitude < 200) color = LIGHTBLUE;
    else if (altitude < 400) color = BLUE;
    else                     color = BLACK;

    // Fill background using DDA lines (Chapter 2.2)
    // Draw every 2 rows for performance
    for (int y = 0; y < SCREEN_H; y += 2) {
        ddaLine(0, y,   SCREEN_W - 1, y,   color);
        ddaLine(0, y+1, SCREEN_W - 1, y+1, color);
    }
}

// ============================================================
// Draw ground
// ============================================================
void drawGround(int altitude) {
    if (altitude >= 250) return;

    int groundY = SCREEN_H - 60 + (altitude / 4);
    if (groundY >= SCREEN_H) return;

    // Fill ground using DDA horizontal lines (Chapter 2.2)
    for (int y = groundY; y < SCREEN_H; y++) {
        ddaLine(0, y, SCREEN_W - 1, y, GREEN);
    }
    // Darker top edge
    ddaLine(0, groundY, SCREEN_W - 1, groundY, DARKGRAY);
}

// ============================================================
// Initialize stars
// ============================================================
void initStars(Star stars[], int count) {
    for (int i = 0; i < count; i++) {
        stars[i].x = rand() % SCREEN_W;
        stars[i].y = rand() % (SCREEN_H - 50);
        stars[i].brightness = (rand() % 3 == 0) ? WHITE : LIGHTGRAY;
    }
}

// ============================================================
// Draw stars using putpixel (Chapter 2.1)
// ============================================================
void drawStars(const Star stars[], int count, int altitude) {
    if (altitude < 350) return;

    for (int i = 0; i < count; i++) {
        if (rand() % 4 != 0) {  // twinkle
            putpixel(stars[i].x, stars[i].y, stars[i].brightness);
            if (stars[i].brightness == WHITE) {
                // cross shape for bright stars
                putpixel(stars[i].x + 1, stars[i].y, LIGHTGRAY);
                putpixel(stars[i].x - 1, stars[i].y, LIGHTGRAY);
                putpixel(stars[i].x, stars[i].y + 1, LIGHTGRAY);
                putpixel(stars[i].x, stars[i].y - 1, LIGHTGRAY);
            }
        }
    }
}

// ============================================================
// Draw launch pad using Bresenham (Chapter 2.2)
// ============================================================
void drawLaunchPad(int rocketX, int rocketY, int altitude) {
    if (altitude > 60) return;

    int baseY = SCREEN_H - 60;

    // Platform
    for (int y = baseY; y < baseY + 12; y++)
        bresenhamLine(rocketX - 55, y, rocketX + 55, y, DARKGRAY);

    // Left pillar
    for (int x = rocketX - 50; x < rocketX - 42; x++)
        bresenhamLine(x, baseY + 12, x, SCREEN_H - 1, DARKGRAY);

    // Right pillar
    for (int x = rocketX + 42; x < rocketX + 50; x++)
        bresenhamLine(x, baseY + 12, x, SCREEN_H - 1, DARKGRAY);

    // Diagonal cross braces (Bresenham - Chapter 2.2)
    bresenhamLine(rocketX - 50, baseY + 12, rocketX - 30, SCREEN_H - 1, WHITE);
    bresenhamLine(rocketX - 30, baseY + 12, rocketX - 50, SCREEN_H - 1, WHITE);
    bresenhamLine(rocketX + 30, baseY + 12, rocketX + 50, SCREEN_H - 1, WHITE);
    bresenhamLine(rocketX + 50, baseY + 12, rocketX + 30, SCREEN_H - 1, WHITE);
}

// ============================================================
// Draw flame using DDA triangles (Chapter 2.2, 2.7)
// Using scanline fill - safer than flood fill for dynamic shapes
// ============================================================
void drawFlame(int x, int baseY, int width, int height) {
    int flicker = rand() % 12;
    int h1 = height + flicker;
    int h2 = h1 * 6 / 10;
    int h3 = h1 * 3 / 10;
    int hw = width / 2;

    // Outer flame (orange/red) - scanline triangle
    for (int y = baseY; y <= baseY + h1; y++) {
        float t = (float)(y - baseY) / h1;
        int w = (int)((1.0f - t) * hw);
        if (w > 0) ddaLine(x - w, y, x + w, y, LIGHTRED);
    }

    // Middle flame (yellow)
    for (int y = baseY; y <= baseY + h2; y++) {
        float t = (float)(y - baseY) / h2;
        int w = (int)((1.0f - t) * (hw - 2));
        if (w > 0) ddaLine(x - w, y, x + w, y, YELLOW);
    }

    // Core (white)
    for (int y = baseY; y <= baseY + h3; y++) {
        float t = (float)(y - baseY) / h3;
        int w = (int)((1.0f - t) * (hw / 2));
        if (w > 0) ddaLine(x - w, y, x + w, y, WHITE);
    }
}

// ============================================================
// Draw clouds using midpoint circle (Chapter 2.3)
// ============================================================
void drawClouds(int altitude) {
    if (altitude >= 200) return;

    int drift = altitude / 4;

    for (int i = 0; i < 4; i++) {
        int cx = cloudX[i] - drift;
        int cy = cloudY[i];
        if (cx < -60 || cx > SCREEN_W + 60) continue;

        // Cloud puffs using midpoint circle (Chapter 2.3)
        // Fill each circle manually with scanlines
        int radii[5]  = {18, 14, 12, 14, 10};
        int offX[5]   = { 0, 20,-20, 35,-35};
        int offY[5]   = { 0, -4, -4,  4,  4};

        for (int j = 0; j < 5; j++) {
            int ccx = cx + offX[j];
            int ccy = cy + offY[j];
            int r   = radii[j];
            // Filled circle via scanline
            for (int dy = -r; dy <= r; dy++) {
                int dx = (int)sqrt((float)(r*r - dy*dy));
                ddaLine(ccx - dx, ccy + dy, ccx + dx, ccy + dy, WHITE);
            }
        }
    }
}

// ============================================================
// Particles
// ============================================================
void initParticles(Particle p[], int count) {
    for (int i = 0; i < count; i++) {
        p[i].active = false;
        p[i].life   = 0;
    }
}

void spawnSmoke(Particle p[], int count, int x, int y) {
    for (int i = 0; i < count; i++) {
        if (!p[i].active) {
            p[i].x       = x + (rand() % 12 - 6);
            p[i].y       = y;
            p[i].vx      = (rand() % 5 - 2) * 0.4f;
            p[i].vy      = (rand() % 3 + 1) * 0.7f;
            p[i].life    = 15 + rand() % 15;
            p[i].maxLife = p[i].life;
            p[i].active  = true;
            break;
        }
    }
}

void updateDrawSmoke(Particle p[], int count) {
    for (int i = 0; i < count; i++) {
        if (!p[i].active) continue;

        p[i].x += (int)p[i].vx;
        p[i].y += (int)p[i].vy;
        p[i].life--;

        if (p[i].life <= 0 || p[i].x < 0 || p[i].x >= SCREEN_W ||
            p[i].y < 0 || p[i].y >= SCREEN_H) {
            p[i].active = false;
            continue;
        }

        int r = 2 + (int)((1.0f - (float)p[i].life / p[i].maxLife) * 5);
        float ratio = (float)p[i].life / p[i].maxLife;
        int color = (ratio > 0.6f) ? WHITE : (ratio > 0.3f) ? LIGHTGRAY : DARKGRAY;

        // Draw smoke puff using midpoint circle (Chapter 2.3)
        midpointCircle(p[i].x, p[i].y, r, color);
    }
}
