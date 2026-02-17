#ifndef ROCKET_H
#define ROCKET_H

// ============================================================
// rocket.h
// Rocket design, structure, and drawing declarations
// Covers: Chapter 2 (primitives), Chapter 3 (transformations),
//         Chapter 7 (animation)
// ============================================================

// Rocket state structure
struct Rocket {
    int x;              // Center X position
    int y;              // Base Y position
    int width;          // Body width
    int height;         // Body height
    float scale;        // Scale factor (shrinks as it goes up)
    float speed;        // Upward speed
    int altitude;       // Current altitude (km simulated)
    bool boosterOn;     // Is booster still attached?
    bool launched;      // Has launch started?
};

// Booster structure
struct Booster {
    int x, y;           // Position
    float vy;           // Fall velocity
    bool attached;      // Is it still on rocket?
    bool visible;       // Is it on screen?
};

// Initialize rocket at launch pad
void initRocket(Rocket& r, Booster& b);

// Draw complete rocket with all components
void drawRocket(const Rocket& r, const Booster& b);

// Draw only the rocket body components
void drawRocketBody(int cx, int baseY, int w, int h);
void drawNoseCone(int cx, int baseY, int w, int h);
void drawFins(int cx, int baseY, int w, int h);
void drawWindows(int cx, int baseY, int w, int h);
void drawBooster(const Booster& b);

// Update rocket position and state
void updateRocket(Rocket& r, Booster& b);

#endif
