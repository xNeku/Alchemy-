# Alchemist Incremental

A console incremental game built in modern C++20 with an intentionally engine-minded architecture: delta-time simulation, strict RAII, data-driven content, and clean separation between game logic and console rendering.

This project is being developed as a portfolio piece aimed at gameplay, systems, and engine-facing roles such as those at Larian Studios.

## Why This Project Exists

Most junior portfolio projects stop at "it works". This one is intentionally designed to show engineering discipline:

- Abstract producer and upgrade hierarchies to avoid hardcoded gameplay branches
- Strict ownership rules with `std::unique_ptr` by default and `std::shared_ptr` only when ownership is genuinely shared
- Real-time passive production using delta time via `<chrono>`
- Observer-style separation between simulation and console presentation
- A decoupled modifier system for buffs, debuffs, and late-game scaling
- Data-driven alchemy recipes instead of hardcoded crafting logic
- Memory instrumentation and long-run soak testing from the start

## Technical Pillars

### 1. Architecture First

The codebase is split into independent layers:

- Core simulation: resources, producers, upgrades, modifiers, recipes
- Application layer: game session, command processing, time progression
- Presentation layer: console view and input adapters
- Infrastructure: logging, serialization, external data loading

The goal is to keep the game loop stable while allowing systems to grow without spaghetti dependencies.

### 2. Memory Discipline

The project follows a strict ownership policy:

- No manual `new` / `delete`
- RAII for every owned resource
- `std::unique_ptr` for exclusive ownership
- `std::shared_ptr` only where lifetime is genuinely shared
- `std::weak_ptr` to break observer cycles
- Non-owning access through references or raw pointers when ownership must not change

For debug builds on Clang/GCC, AddressSanitizer and UndefinedBehaviorSanitizer can be enabled directly from CMake.

### 3. Modifier System

Resources and production values are not hardcoded with endless booleans or ad-hoc multipliers. Instead, modifiers are modeled as separate objects that can be attached, evaluated, and removed dynamically.

This keeps progression systems open for expansion:

- temporary buffs
- permanent upgrades
- cursed debuffs
- recipe efficiency changes
- event-driven multipliers

### 4. Data-Driven Alchemy

Alchemy recipes are planned as external data rather than C++ branches.

Target format:

`Input { id, quantity } -> Output { id, quantity }`

That means the simulation should be able to process any recipe matching the schema, making balancing and iteration safer and faster.

### 5. Instrumentation and Debuggability

The long-term goal is not just correctness, but traceability:

- technical log file for important game events
- validation checks around resource subtraction and invalid actions
- exceptions for invalid state transitions
- soak tests to detect leaks or runaway allocations

## Current Status

This repository is in the architecture phase. The next milestones are:

1. Implement `BigNumber` as a value type for massive resource counts
2. Build the abstract `Producer` and `Upgrade` foundations
3. Add a delta-time game loop with fixed-step simulation
4. Introduce observer-based console rendering
5. Load alchemy recipes from external data
6. Add structured logging and memory validation workflows

## Tooling

### Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

### Runtime Sanitizers

Debug builds on Clang/GCC enable:

- AddressSanitizer
- UndefinedBehaviorSanitizer

These are the first line of defense against memory issues during development.

On Visual Studio builds, the plan is to complement this with the native debugger/leak diagnostics or an external tool such as Dr. Memory depending on platform constraints.

## Repository Roadmap

- `docs/architecture.md`: class roles, ownership model, and system boundaries
- `src/`: application entry point and implementation files
- `include/`: public headers as the project grows
- `data/`: external recipe and balancing content
- `tests/`: unit, integration, and soak-test harnesses

## Portfolio Notes

Once the simulation is stable, this README should include measured technical evidence, not claims:

- peak and steady RAM usage after long stress sessions
- sanitizer runs with zero reported leaks
- gameplay throughput benchmarks
- architecture notes explaining why ownership is explicit and safe

That kind of evidence is far more persuasive than flashy wording.
