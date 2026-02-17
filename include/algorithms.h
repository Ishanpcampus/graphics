#ifndef ALGORITHMS_H
#define ALGORITHMS_H

// ============================================================
// algorithms.h
// Custom raster graphics algorithm declarations
// Covers: Chapter 2.2 (DDA, Bresenham), 2.6 (Boundary Fill),
//         2.7 (Flood Fill)
// ============================================================

// --- Line Drawing ---
void ddaLine(int x1, int y1, int x2, int y2, int color);
void bresenhamLine(int x1, int y1, int x2, int y2, int color);

// --- Region Filling ---
void boundaryFill4(int x, int y, int fillColor, int boundaryColor);
void floodFill4(int x, int y, int fillColor, int oldColor);
void floodFill8(int x, int y, int fillColor, int oldColor);

// --- Circle (Midpoint) ---
void midpointCircle(int cx, int cy, int r, int color);

#endif
