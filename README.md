# Ho Chi Minh Campaign Simulation

A C++ object-oriented simulation of the Ho Chi Minh Campaign, developed as a Programming Fundamentals assignment. The project models military units, armies, terrain effects, battlefield interactions, and combat rules while applying core **OOP, data structures, dynamic programming, and memory management** concepts.

## Key Concepts

### Object-Oriented Programming

* **Inheritance:** `Vehicle` and `Infantry` derive from `Unit`; different terrain types derive from `TerrainElement`.
* **Abstraction:** abstract base classes define common interfaces for units, armies, and terrain.
* **Polymorphism:** virtual functions such as `fight()`, `getAttackScore()`, and `getEffect()` provide type-specific behavior.
* **Encapsulation:** state and behavior are organized into domain-specific classes.
* **Method overriding** for specialized army, unit, and terrain behavior.

### Data Structures & Algorithms

* Implemented a custom **singly linked list** for managing army units.
* Supported insertion, deletion, searching, traversal, and merging units of the same type.
* Applied **0/1 Knapsack-style Dynamic Programming** to find the minimum unit combination whose total attack score exceeds a target.
* Used vectors and dynamic 2D arrays to represent configurations and battlefield terrain.
* Applied Euclidean distance calculations for location-based terrain effects.

### C++ Fundamentals

* Pointers and dynamic memory allocation
* Abstract classes and virtual functions
* Runtime polymorphism
* Enums and type-specific behavior
* File I/O and configuration parsing
* String parsing with `stringstream`
* Dynamic arrays and linked structures
* Constructors and destructors
* Object composition

## System Design

The simulation is organized around several core components:

```text
HCMCampaign
│
├── Configuration
│   └── Parses battlefield, units, and event settings
│
├── BattleField
│   └── TerrainElement
│       ├── Road
│       ├── Mountain
│       ├── River
│       ├── Urban
│       ├── Fortification
│       └── SpecialZone
│
└── Army
    ├── LiberationArmy
    └── ARVN
        │
        └── UnitList
            └── Unit
                ├── Vehicle
                └── Infantry
```

Each terrain type implements its own effect on nearby military units, while each army implements different combat rules through polymorphic interfaces.

## Project Structure

```text
.
├── inital/
│   ├── hcmcampaign.h
│   ├── hcmcampaign.cpp
│   ├── main.h
│   ├── main.cpp
│   ├── config.txt
│   └── run.sh
│
├── 242_CO1027_Assignment-2_v1.3_EN.pdf
└── 242_CO1027_Assignment-2_v1.3-VI.pdf
```

## Build & Run

Requires a C++ compiler with C++11 support.

```bash
cd inital
bash run.sh
```

Or compile manually:

```bash
g++ -std=c++11 main.cpp hcmcampaign.cpp -I . -o main
./main
```

## Tech Stack

`C++` · `OOP` · `Polymorphism` · `Inheritance` · `Linked List` · `Dynamic Programming` · `Pointers` · `Dynamic Memory` · `File I/O`
