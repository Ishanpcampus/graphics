// ============================================================
// algorithms.cpp
// Manual implementation of raster graphics algorithms
//
// Syllabus Coverage:
//   Chapter 2.2 - DDA Line Algorithm
//   Chapter 2.2 - Bresenham's Line Algorithm
//   Chapter 2.3 - Midpoint Circle Algorithm
//   Chapter 2.6 - Boundary Fill Algorithm
//   Chapter 2.7 - Flood Fill Algorithm
// ============================================================

#include "../include/graphics_wrapper.h"
#include <math.h>
#include <stdlib.h>
#include "../include/algorithms.h"

#define SCR_W 800
#define SCR_H 600

// ============================================================
// Safe putpixel - NEVER draws outside screen bounds
// This is the root fix for "pixel request out of range"
// ============================================================
static inline void safePutPixel(int x, int y, int color) {
    if (x >= 0 && x < SCR_W && y >= 0 && y < SCR_H)
        putpixel(x, y, color);
}

// Safe getpixel - returns -1 if out of bounds
static inline int safeGetPixel(int x, int y) {
    if (x >= 0 && x < SCR_W && y >= 0 && y < SCR_H)
        return getpixel(x, y);
    return -1;
}

// ============================================================
// DDA Line Drawing Algorithm (Chapter 2.2)
// ============================================================
void ddaLine(int x1, int y1, int x2, int y2, int color) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
    if (steps == 0) {
        safePutPixel(x1, y1, color);
        return;
    }

    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= steps; i++) {
        safePutPixel((int)round(x), (int)round(y), color);
        x += xInc;
        y += yInc;
    }
}

// ============================================================
// Bresenham's Line Drawing Algorithm (Chapter 2.2)
// ============================================================
void bresenhamLine(int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    while (true) {
        safePutPixel(x1, y1, color);

        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
    }
}

// ============================================================
// Midpoint Circle Algorithm (Chapter 2.3)
// ============================================================
void midpointCircle(int cx, int cy, int r, int color) {
    int x = 0;
    int y = r;
    int p = 1 - r;

    auto plot = [&](int px, int py) {
        safePutPixel(px, py, color);
    };

    auto plotAll = [&](int x, int y) {
        plot(cx + x, cy + y); plot(cx - x, cy + y);
        plot(cx + x, cy - y); plot(cx - x, cy - y);
        plot(cx + y, cy + x); plot(cx - y, cy + x);
        plot(cx + y, cy - x); plot(cx - y, cy - x);
    };

    plotAll(x, y);
    while (x < y) {
        x++;
        if (p < 0) p += 2 * x + 1;
        else { y--; p += 2 * (x - y) + 1; }
        plotAll(x, y);
    }
}

// ============================================================
// Boundary Fill - 4 Connected (Chapter 2.6)
// Bounds check happens BEFORE getpixel to prevent crash
// ============================================================
void boundaryFill4(int x, int y, int fillColor, int boundaryColor) {
    struct Point { int x, y; };
    const int STACK_SIZE = 200000;
    static Point stack[200000];
    int top = -1;

    // Validate seed point first
    if (x < 0 || x >= SCR_W || y < 0 || y >= SCR_H) return;

    int seedColor = safeGetPixel(x, y);
    if (seedColor == fillColor || seedColor == boundaryColor) return;

    stack[++top] = {x, y};

    while (top >= 0) {
        Point p = stack[top--];
        int px = p.x, py = p.y;

        // BOUNDS CHECK FIRST before any getpixel call
        if (px < 0 || px >= SCR_W || py < 0 || py >= SCR_H) continue;

        int current = safeGetPixel(px, py);
        if (current == fillColor || current == boundaryColor) continue;

        putpixel(px, py, fillColor);

        if (top < STACK_SIZE - 5) {
            stack[++top] = {px + 1, py};
            stack[++top] = {px - 1, py};
            stack[++top] = {px, py + 1};
            stack[++top] = {px, py - 1};
        }
    }
}

// ============================================================
// Flood Fill - 4 Connected (Chapter 2.7)
// ============================================================
void floodFill4(int x, int y, int fillColor, int oldColor) {
    if (fillColor == oldColor) return;

    // Validate seed point first
    if (x < 0 || x >= SCR_W || y < 0 || y >= SCR_H) return;
    if (safeGetPixel(x, y) != oldColor) return;

    struct Point { int x, y; };
    const int STACK_SIZE = 200000;
    static Point stack[200000];
    int top = -1;

    stack[++top] = {x, y};

    while (top >= 0) {
        Point p = stack[top--];
        int px = p.x, py = p.y;

        // BOUNDS CHECK FIRST
        if (px < 0 || px >= SCR_W || py < 0 || py >= SCR_H) continue;
        if (safeGetPixel(px, py) != oldColor) continue;

        putpixel(px, py, fillColor);

        if (top < STACK_SIZE - 5) {
            stack[++top] = {px + 1, py};
            stack[++top] = {px - 1, py};
            stack[++top] = {px, py + 1};
            stack[++top] = {px, py - 1};
        }
    }
}

// ============================================================
// Flood Fill - 8 Connected (Chapter 2.7)
// ============================================================
void floodFill8(int x, int y, int fillColor, int oldColor) {
    if (fillColor == oldColor) return;

    if (x < 0 || x >= SCR_W || y < 0 || y >= SCR_H) return;
    if (safeGetPixel(x, y) != oldColor) return;

    struct Point { int x, y; };
    const int STACK_SIZE = 200000;
    static Point stack[200000];
    int top = -1;

    stack[++top] = {x, y};

    while (top >= 0) {
        Point p = stack[top--];
        int px = p.x, py = p.y;

        if (px < 0 || px >= SCR_W || py < 0 || py >= SCR_H) continue;
        if (safeGetPixel(px, py) != oldColor) continue;

        putpixel(px, py, fillColor);

        if (top < STACK_SIZE - 9) {
            stack[++top] = {px + 1, py};
            stack[++top] = {px - 1, py};
            stack[++top] = {px,     py + 1};
            stack[++top] = {px,     py - 1};
            stack[++top] = {px + 1, py + 1};
            stack[++top] = {px - 1, py + 1};
            stack[++top] = {px + 1, py - 1};
            stack[++top] = {px - 1, py - 1};
        }
    }
}
