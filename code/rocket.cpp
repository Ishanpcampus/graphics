// ============================================================
// rocket.cpp - Rocket drawing using custom algorithms
// All fills done carefully with correct seed colors
// ============================================================

#include "../include/graphics_wrapper.h"
#include <stdlib.h>
#include <math.h>
#include "../include/rocket.h"
#include "../include/algorithms.h"

#define SCREEN_W 800
#define SCREEN_H 600

void initRocket(Rocket& r, Booster& b) {
    r.x        = SCREEN_W / 2;
    r.y        = SCREEN_H - 150;   // Start lower so rocket is fully visible
    r.width    = 36;
    r.height   = 100;
    r.scale    = 1.0f;
    r.speed    = 1.5f;
    r.altitude = 0;
    r.boosterOn = true;
    r.launched  = false;

    b.x        = r.x;
    b.y        = r.y;
    b.vy       = 0.0f;
    b.attached = true;
    b.visible  = true;
}

// ============================================================
// Draw filled rectangle using DDA horizontal lines
// Avoids boundary fill entirely for the body (faster + safer)
// ============================================================
static void fillRect(int x1, int y1, int x2, int y2, int color) {
    for (int y = y1; y <= y2; y++)
        ddaLine(x1, y, x2, y, color);
}

// ============================================================
// Draw rocket body - DDA outline + filled (Chapter 2.2, 2.6)
// ============================================================
void drawRocketBody(int cx, int baseY, int w, int h) {
    int left  = cx - w / 2;
    int right = cx + w / 2;
    int top   = baseY - h;

    // Fill body solid with scan-line DDA (safe fill)
    fillRect(left + 1, top + 1, right - 1, baseY - 1, LIGHTGRAY);

    // Outline using DDA (Chapter 2.2)
    ddaLine(left,  top,   right, top,   WHITE);
    ddaLine(right, top,   right, baseY, WHITE);
    ddaLine(right, baseY, left,  baseY, WHITE);
    ddaLine(left,  baseY, left,  top,   WHITE);

    // Red stripe details using DDA
    int s1 = top + h / 3;
    int s2 = top + 2 * h / 3;
    for (int y = s1; y <= s1 + 4; y++) ddaLine(left+1, y, right-1, y, RED);
    for (int y = s2; y <= s2 + 4; y++) ddaLine(left+1, y, right-1, y, RED);
}

// ============================================================
// Nose cone - Bresenham outline + scanline fill (Chapter 2.2)
// ============================================================
void drawNoseCone(int cx, int baseY, int w, int h) {
    int left  = cx - w / 2;
    int right = cx + w / 2;
    int top   = baseY - h;
    int tip   = top - h / 2;

    // Scanline fill nose cone (triangle) row by row
    int coneH = top - tip;
    for (int y = tip; y <= top; y++) {
        float t = (float)(y - tip) / coneH;
        int halfW = (int)(t * (w / 2));
        if (halfW > 0)
            ddaLine(cx - halfW + 1, y, cx + halfW - 1, y, RED);
    }

    // Outline using Bresenham (Chapter 2.2)
    bresenhamLine(left,  top, cx,    tip, WHITE);
    bresenhamLine(right, top, cx,    tip, WHITE);
    bresenhamLine(left,  top, right, top, WHITE);
}

// ============================================================
// Fins - Bresenham lines + scanline fill (Chapter 2.2, 2.6)
// ============================================================
void drawFins(int cx, int baseY, int w, int h) {
    int left  = cx - w / 2;
    int right = cx + w / 2;
    int finH  = 30;
    int finW  = 18;

    // Left fin - filled triangle
    for (int y = baseY - finH; y <= baseY; y++) {
        float t = (float)(y - (baseY - finH)) / finH;
        int fx = (int)(t * finW);
        ddaLine(left - fx, y, left, y, DARKGRAY);
    }
    // Left fin outline (Bresenham)
    bresenhamLine(left, baseY - finH, left - finW, baseY, WHITE);
    bresenhamLine(left - finW, baseY,  left,       baseY, WHITE);
    bresenhamLine(left, baseY,         left,       baseY - finH, WHITE);

    // Right fin - filled triangle
    for (int y = baseY - finH; y <= baseY; y++) {
        float t = (float)(y - (baseY - finH)) / finH;
        int fx = (int)(t * finW);
        ddaLine(right, y, right + fx, y, DARKGRAY);
    }
    // Right fin outline (Bresenham)
    bresenhamLine(right, baseY - finH, right + finW, baseY, WHITE);
    bresenhamLine(right + finW, baseY,  right,       baseY, WHITE);
    bresenhamLine(right, baseY,         right,       baseY - finH, WHITE);
}

// ============================================================
// Windows - Midpoint circle + flood fill (Chapter 2.3, 2.7)
// Fill with LIGHTGRAY first so flood fill has correct oldColor
// ============================================================
void drawWindows(int cx, int baseY, int w, int h) {
    int top  = baseY - h;
    int win1Y = top + h / 4;
    int win2Y = top + h / 2;
    int r = 5;

    // Fill windows cyan (flood fill from center - Chapter 2.7)
    // At this point interior is LIGHTGRAY so oldColor = LIGHTGRAY
    floodFill4(cx, win1Y, CYAN, LIGHTGRAY);
    floodFill4(cx, win2Y, CYAN, LIGHTGRAY);

    // Draw circle outline AFTER fill (Chapter 2.3)
    midpointCircle(cx, win1Y, r, WHITE);
    midpointCircle(cx, win2Y, r, WHITE);
}

// ============================================================
// Booster - DDA outline only (Chapter 2.2)
// ============================================================
void drawBooster(const Booster& b) {
    if (!b.visible) return;

    int x = b.x;
    int y = b.y;
    int lx = x - 28;
    int rx = x + 28;

    // Left tank filled
    fillRect(lx - 7, y, lx + 7, y + 35, YELLOW);
    ddaLine(lx - 7, y,      lx + 7, y,      WHITE);
    ddaLine(lx + 7, y,      lx + 7, y + 35, WHITE);
    ddaLine(lx + 7, y + 35, lx - 7, y + 35, WHITE);
    ddaLine(lx - 7, y + 35, lx - 7, y,      WHITE);

    // Right tank filled
    fillRect(rx - 7, y, rx + 7, y + 35, YELLOW);
    ddaLine(rx - 7, y,      rx + 7, y,      WHITE);
    ddaLine(rx + 7, y,      rx + 7, y + 35, WHITE);
    ddaLine(rx + 7, y + 35, rx - 7, y + 35, WHITE);
    ddaLine(rx - 7, y + 35, rx - 7, y,      WHITE);

    // Connecting bars (Bresenham - Chapter 2.2)
    bresenhamLine(lx + 7, y + 8,  x - 18, y + 8,  WHITE);
    bresenhamLine(rx - 7, y + 8,  x + 18, y + 8,  WHITE);
}

// ============================================================
// Draw complete rocket
// ============================================================
void drawRocket(const Rocket& r, const Booster& b) {
    int cx    = r.x;
    int baseY = r.y;
    int w     = (int)(r.width  * r.scale);
    int h     = (int)(r.height * r.scale);

    // Draw in order: booster behind, then body parts
    drawBooster(b);
    drawRocketBody(cx, baseY, w, h);
    drawNoseCone(cx, baseY, w, h);
    drawFins(cx, baseY, w, h);
    drawWindows(cx, baseY, w, h);
}

// ============================================================
// Update rocket (2D Translation + Scaling - Chapter 3.1)
// ============================================================
void updateRocket(Rocket& r, Booster& b) {
    if (!r.launched) return;

    r.y -= (int)r.speed;
    r.altitude++;

    if (r.speed < 4.0f && r.altitude < 100)
        r.speed += 0.02f;

    // 2D Scaling as rocket ascends (Chapter 3.1)
    if (r.altitude > 150) {
        r.scale = 1.0f - (r.altitude - 150) * 0.0008f;
        if (r.scale < 0.35f) r.scale = 0.35f;
    }

    // Update booster
    if (b.attached) {
        b.x = r.x;
        b.y = r.y;
    } else {
        b.vy += 0.3f;
        b.y  += (int)b.vy;
        b.x  += 1;
        if (b.y > SCREEN_H + 50) b.visible = false;
    }

    // Stage separation at altitude 150
    if (r.altitude == 150 && b.attached) {
        b.attached  = false;
        r.boosterOn = false;
        b.vy        = 2.0f;
    }
}
