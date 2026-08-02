# AABB Collision Simulator

A simple simulator built using **C++** and **SFML 3** to demonstrate **Axis-Aligned Bounding Box (AABB)** collision detection and collision resolution.

## Demo



## Features

- Real-time AABB collision detection
- Collision resolution based on the side of impact
- Detects the direction of collision (Left, Right, Top, Bottom)
- Plays direction-specific audio feedback
- Randomly generated rectangular obstacles

## Tech Stack

- C++
- SFML 3
- CMake

## Build & Run

```bash
git clone https://github.com/bharatSati/AABB.git

cd AABB

mkdir build
cd build

cmake ..
cmake --build .

./aabb
```