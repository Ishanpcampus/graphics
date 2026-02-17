#ifndef GRAPHICS_WRAPPER_H
#define GRAPHICS_WRAPPER_H

// ============================================================
// graphics_wrapper.h
// Safe way to use graphics.h across multiple .cpp files
//
// Problem: graphics.h defines global variables directly in the
// header (not just declarations). Including it in multiple .cpp
// files causes "multiple definition" linker errors.
//
// Solution: Declare the graphics functions we need using
// extern declarations so other .cpp files can call them
// without re-including the full graphics.h
// ============================================================

// --- Core colors (from graphics.h) ---
#define BLACK       0
#define BLUE        1
#define GREEN       2
#define CYAN        3
#define RED         4
#define MAGENTA     5
#define BROWN       6
#define LIGHTGRAY   7
#define DARKGRAY    8
#define LIGHTBLUE   9
#define LIGHTGREEN  10
#define LIGHTCYAN   11
#define LIGHTRED    12
#define LIGHTMAGENTA 13
#define YELLOW      14
#define WHITE       15

// --- Graphics function declarations ---
extern "C" {
    void putpixel(int x, int y, int color);
    int  getpixel(int x, int y);
    void setcolor(int color);
    void cleardevice(void);
    void outtextxy(int x, int y, char* text);
    int  textwidth(char* text);
    int  textheight(char* text);
    int  getmaxx(void);
    int  getmaxy(void);
}

#endif
