#ifndef UI_H
#define UI_H

// ============================================================
// ui.h
// HUD, countdown, status text declarations
// Covers: Chapter 2.11 (Text Clipping), Chapter 1.2.2 (software)
// ============================================================

// Countdown before launch
void runCountdown();

// Draw HUD overlay (altitude, stage info)
void drawHUD(int altitude, int stage, bool boosterAttached);

// Show stage separation message
void showSeparationMessage();

// Show mission success screen
void showMissionSuccess();

#endif
