# DroneSwarm_simulator

A console simulation of an autonomous drone swarm on a 2D grid, written in modern C++17.
Scout, Attacker and Defender drones move horizontally or vertically to a target cell, spend
battery, collide with walls and each other, and the whole world can be saved to and loaded
from a text file.

The project demonstrates object-oriented design in C++: abstract classes, interfaces, polymorphism,
composition, smart pointers, dependency injection, and unit testing.

## Project structure

## Prerequisites

- Linux, macOS or WSL (Windows Subsystem for Linux)
- `g++` 9 or newer (C++17)
- `cmake` 3.14 or newer
- `make`
- `git`
- Internet access on the first build (GoogleTest is downloaded automatically)

On Ubuntu / Debian:

```bash
sudo apt update && sudo apt install -y build-essential cmake git
```

## Build and run

```bash
make run
```

This configures the project, builds it into the `build/` folder and starts the simulator.

## Run the unit tests

```bash
make test
```

## Make commands

| Command      | What it does                                        |
|--------------|-----------------------------------------------------|
| `make build` | Configure with CMake and compile everything         |
| `make run`   | Build, then start the simulator                     |
| `make test`  | Build, then run all unit tests with CTest           |
| `make clean` | Delete the `build/` folder                          |

## How to use the simulator

The map is printed as a 10x10 grid:

| Symbol | Meaning                       |
|--------|-------------------------------|
| `S`    | Scout drone                   |
| `A`    | Attacker drone                |
| `D`    | Defender drone                |
| `#`    | Wall                          |
| `[H]`  | Armored entity (absorbs one hit) |
| `.`    | Empty cell                    |

Menu:

1. **Choose drone**: enter the drone's coordinates as `x y` (x = column, y = row, starting
   from 0), then the target coordinates as `x y`. A drone can move only horizontally or
   vertically, so the target must share its x or its y.
2. **Save**: write the current world to `info.txt`.
3. **Load**: clear the world and restore it from `info.txt`.

Example: choose the scout at `0 0`, target `0 3`. It moves down and hits the defender at
`0 1`. Both are destroyed.

Rules:

- Every step costs 25 battery. Start levels: Scout 300, Defender 500, Attacker 100.
  A drone with an empty battery cannot move.
- Moving into an occupied cell destroys both entities.
- Armor absorbs the first hit, then the entity underneath takes damage.
- Moving outside the map is blocked.

## Project structure

```
.
├── include/        Header files (.h): class declarations and interfaces
├── src/            Source files (.cpp) and main.cpp
├── tests/          Unit tests (GoogleTest)
├── third_party/    Vendored dependency: Boost.DI (di.hpp)
├── CMakeLists.txt  Build description
├── Makefile        Short commands that wrap CMake
└── README.md
```

## Architecture

```
IEntity (draw, update, toBreak, serialize, setTarget, ...)
 ├── Wall
 ├── ArmorDecorator       wraps any IEntity
 └── Drone                has IGPS, IBattery, IMediator
      ├── ScoutDrone
      ├── AttackerDrone
      └── DefenderDrone

IGPS     <- GPS
IBattery <- Battery
IMediator<- Map            grid of entities, decides whether a move is legal
Swarm_manager              owns all entities, runs one update frame
DroneSpawner               factory that builds drones with Boost.DI
FileManager                saves and loads the world
Render                     prints the map
```

Design patterns and techniques used:

- **Mediator**: `Map` validates every move, so drones never talk to each other directly.
- **Decorator**: `ArmorDecorator` adds armor to any entity at runtime.
- **Factory**: `DroneSpawner` creates fully wired drones.
- **Dependency Injection**: Boost.DI injects `GPS` and `Battery` using named parameters.
- **Composition over inheritance**: a drone has a GPS and a battery.

## Tests

Tests are written with GoogleTest (downloaded automatically by CMake). They cover Battery,
GPS, Map collisions and bounds, drone movement, ArmorDecorator, wall serialization and a
save/load round trip.

## Known limitations

- Drones move in straight lines only, with no pathfinding.
- The map stores raw non-owning pointers to entities.
- Console input is not validated.
