cmake_minimum_required(VERSION 3.10)
project(RocketSimulation CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------------------------------
# Find graphics.h library (libgraph on Linux)
# Install: sudo apt install libgraphics-dev
#          or build from source (see README)
# -----------------------------------------------
find_library(GRAPHICS_LIB
    NAMES graph bgi
    PATHS /usr/lib /usr/local/lib
)

# -----------------------------------------------
# Source files
# -----------------------------------------------
set(SOURCES
    src/main.cpp
    src/algorithms.cpp
    src/rocket.cpp
    src/environment.cpp
    src/ui.cpp
)

# -----------------------------------------------
# Include directories
# -----------------------------------------------
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    /usr/include
    /usr/local/include
)

# -----------------------------------------------
# Build executable
# -----------------------------------------------
add_executable(rocket ${SOURCES})

# -----------------------------------------------
# Link libraries
# -----------------------------------------------
target_link_libraries(rocket
    ${GRAPHICS_LIB}
    m       # math library
    X11     # X11 for display on Linux
)

# -----------------------------------------------
# Build type default to Release if not set
# -----------------------------------------------
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# -----------------------------------------------
# Compiler warnings
# -----------------------------------------------
target_compile_options(rocket PRIVATE
    -Wall
    -Wextra
    -O2
)

# -----------------------------------------------
# Custom targets for convenience
# -----------------------------------------------
add_custom_target(run
    COMMAND rocket
    DEPENDS rocket
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running Rocket Simulation..."
)

add_custom_target(clean-build
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
    COMMENT "Cleaning build directory..."
)
