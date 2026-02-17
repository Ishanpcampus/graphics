# 🚀 2D Rocket Launch Simulation
### Using Custom Raster Graphics Algorithms
**Subject:** ENCT 201 - Computer Graphics and Visualization

---

## 📌 Project Overview

A 2D animated rocket launch simulation built in C++ using `graphics.h`. Every drawing operation uses **manually implemented** raster algorithms — no built-in `line()`, `floodfill()`, `bar()`, or `fillpoly()` functions.

---

## 🧠 Algorithms Implemented

| Algorithm | File | Used For | Chapter |
|-----------|------|----------|---------|
| DDA Line | `algorithms.cpp` | Rocket body edges, background | 2.2 |
| Bresenham's Line | `algorithms.cpp` | Fins, launch pad, HUD border | 2.2 |
| Midpoint Circle | `algorithms.cpp` | Windows, smoke particles | 2.3 |
| Boundary Fill (4-conn) | `algorithms.cpp` | Rocket body, nose cone, fins | 2.6 |
| Flood Fill (4-conn) | `algorithms.cpp` | Windows, flame regions | 2.7 |
| Flood Fill (8-conn) | `algorithms.cpp` | Aggressive region fills | 2.7 |

---

## 📁 Project Structure

```
rocket_project/
├── CMakeLists.txt          ← Build configuration
├── README.md               ← This file
├── include/
│   ├── algorithms.h        ← Line/fill algorithm declarations
│   ├── rocket.h            ← Rocket struct and function declarations
│   ├── environment.h       ← Scene/particle declarations
│   └── ui.h                ← HUD/UI declarations
└── src/
    ├── main.cpp            ← Main animation loop
    ├── algorithms.cpp      ← DDA, Bresenham, Fills, Circle
    ├── rocket.cpp          ← Rocket drawing and physics
    ├── environment.cpp     ← Background, stars, smoke, clouds
    └── ui.cpp              ← Countdown, HUD, messages
```

---

## 🎯 Features

- ✅ **DDA Line** for rocket body edges
- ✅ **Bresenham's Line** for fins, launch pad, HUD
- ✅ **Midpoint Circle** for windows and smoke
- ✅ **Boundary Fill (4-connected)** for rocket body and nose cone
- ✅ **Flood Fill (4-connected)** for windows and flames
- ✅ **Flood Fill (8-connected)** for aggressive fills
- ✅ **Countdown sequence** (5...4...3...2...1...LIFTOFF!)
- ✅ **Animated flames** with flickering effect
- ✅ **Smoke particle system**
- ✅ **Stage separation** at altitude 150km
- ✅ **Dynamic background** (blue → dark blue → black)
- ✅ **Stars via putpixel** in space
- ✅ **Moving clouds** in lower atmosphere
- ✅ **Shrinking rocket** with altitude (2D scaling)
- ✅ **HUD overlay** with altitude, stage, zone info
- ✅ **Mission success** screen

---

## 📚 Syllabus Coverage

| Chapter | Topic | Where Used |
|---------|-------|-----------|
| 1.2.2 | Graphics software/color | Background colors, HUD |
| 2.1 | Rasterizing points | Stars (`putpixel`) |
| 2.2 | Line algorithms | DDA (body), Bresenham (fins, pad) |
| 2.3 | Circle algorithm | Windows, smoke particles |
| 2.6 | Boundary fill | Rocket body, nose, fins |
| 2.7 | Flood fill | Windows, flame regions |
| 2.11 | Text display | HUD, countdown, messages |
| 3.1 | 2D Transformations | Translation (movement), Scaling (altitude) |
| 7.1 | Animation functions | Particle system |
| 7.2 | Raster animation | Main loop (clear→draw→delay) |

---

## 🛠️ Build Instructions

### Prerequisites

Install `graphics.h` for Linux:
```bash
# Clone and build libgraph (graphics.h for Linux)
sudo apt install libsdl1.2-dev
git clone https://github.com/cxong/SDL_bgi.git
cd SDL_bgi && make && sudo make install
```

Or use WinBGIm:
```bash
sudo apt install libsdl2-dev
# Download WinBGIm from: http://winbgim.codecutter.org/
```

### Build with CMake

```bash
# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
make

# Run
./rocket
# OR
make run
```

### Build without CMake (manual)

```bash
g++ src/main.cpp src/algorithms.cpp src/rocket.cpp src/environment.cpp src/ui.cpp \
    -o rocket \
    -Iinclude \
    -lgraph -lm -lX11 \
    -std=c++17
```

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| Any key | Skip countdown |
| ESC | Exit simulation |
| Any key (end) | Exit after mission success |

---

## 🔧 Customization

In `main.cpp`:
```cpp
#define FPS_DELAY 30    // Lower = faster animation
```

In `rocket.cpp`:
```cpp
r.speed = 1.5f;         // Initial rocket speed
```

In `environment.h`:
```cpp
#define MAX_SMOKE 80    // More smoke particles
#define MAX_STARS 200   // More stars in space
```

---

## 📸 Animation Sequence

```
1. Countdown (5...4...3...2...1...LIFTOFF!)
2. Engine ignition → flames appear
3. Smoke billows from launch pad
4. Rocket ascends through blue sky (0-200km)
5. Clouds drift by during ascent
6. Sky darkens (200-400km upper atmosphere)
7. Stage separation at 150km (booster falls away)
8. Space reached at 400km (stars appear)
9. Rocket shrinks into distance
10. Mission Success screen
```

---

## 👥 References

1. Hearn D., Baker M.P. - Computer Graphics C Version (2nd ed.)
2. Foley J.D. - Computer Graphics: Principles and Practice in C
3. Theoharis T. et al. - Graphics and Visualization: Principles & Algorithms
