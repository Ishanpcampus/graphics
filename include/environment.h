#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

// ============================================================
// environment.h
// Scene background, particles, launch pad declarations
// Covers: Chapter 2.1 (putpixel), Chapter 7 (animation)
// ============================================================

#define MAX_SMOKE    80
#define MAX_FLAMES   12
#define MAX_STARS   200

// Smoke particle
struct Particle {
    int x, y;
    float vx, vy;
    int life;
    int maxLife;
    bool active;
};

// Flame tip point (for dynamic flame shape)
struct FlamePoint {
    int x, y;
    int offset;
};

// Star in space
struct Star {
    int x, y;
    int brightness;
};

// ---- Background ----
void drawBackground(int altitude);
void drawGround(int altitude);

// ---- Stars ----
void initStars(Star stars[], int count);
void drawStars(const Star stars[], int count, int altitude);

// ---- Launch Pad ----
void drawLaunchPad(int rocketX, int rocketY, int altitude);

// ---- Particles ----
void initParticles(Particle p[], int count);
void spawnSmoke(Particle p[], int count, int x, int y);
void updateDrawSmoke(Particle p[], int count);

// ---- Flames ----
void drawFlame(int x, int baseY, int width, int height);

// ---- Clouds ----
void drawClouds(int altitude);

#endif
