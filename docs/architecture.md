# Architecture Notes

This document captures the initial class boundaries for the project before large amounts of gameplay code are added.

## Design Goals

- Keep simulation code independent from console rendering
- Make ownership explicit and easy to audit
- Allow new producers, upgrades, modifiers, and recipes without rewriting existing systems
- Support very large numbers and long-running sessions
- Keep the game debuggable under stress

## Core Modules

### Value Types

- `BigNumber`
  Handles very large values without heap ownership.
- `ResourceStack`
  Represents `resource_id + amount`.
- `Recipe`
  Pure data definition for alchemy transformations.
- `GameSnapshot`
  Immutable state projection for the UI layer.

These should be plain value types with deterministic copy and move behavior.

### Gameplay Systems

- `Producer`
  Abstract base for anything that generates resources over time.
- `Upgrade`
  Abstract base for one-time or persistent progression changes.
- `IModifier`
  Strategy-style interface for buffs and debuffs applied to values or systems.
- `RecipeBook`
  Stores externally loaded recipes.
- `Inventory`
  Owns the player's resources and validates spend/add operations.

### Application Layer

- `GameState`
  Central simulation coordinator and owner of gameplay systems.
- `GameSession`
  Owns the runtime loop, input processing, and shutdown behavior.
- `CommandQueue`
  Thread-safe bridge between blocking console input and the simulation thread.
- `TickClock`
  Wraps `<chrono>` timing and delta accumulation.

### Presentation Layer

- `IGameObserver`
  Observer interface for state change notifications.
- `ConsoleView`
  Renders snapshots only, never mutates simulation state.
- `InputHandler`
  Translates console text into domain commands.

### Infrastructure

- `Logger`
  Writes structured technical events to a `.log` file.
- `RecipeLoader`
  Parses external recipe definitions into `RecipeBook`.

## Ownership Model

The project follows a conservative ownership policy:

- `GameSession` owns `GameState` with `std::unique_ptr`
- `GameState` owns `Producer`, `Upgrade`, and core systems with `std::unique_ptr`
- `ConsoleView` can be shared between the runtime and observer registration using `std::shared_ptr`
- `GameState` stores observers as `std::weak_ptr<IGameObserver>` to avoid cycles
- Value types are passed by value or `const&`
- Non-owning collaborators are passed by reference when lifetime is guaranteed externally

If you cannot answer "who destroys this object?", the ownership model is not done yet.

## Modifier System

The modifier system should stay decoupled from the resource classes themselves.

Suggested direction:

- `IModifier` defines how a base value is transformed
- producers, upgrades, or status effects can contribute modifiers
- a target system gathers active modifiers and evaluates them in order

That keeps the base domain clean while still allowing:

- additive bonuses
- multiplicative bonuses
- timed curses
- recipe-specific efficiency effects
- source-tagged debug output

## Data-Driven Recipes

Recipes should not be hardcoded in constructors.

Suggested schema:

```text
Recipe
- id
- inputs: [ResourceStack]
- outputs: [ResourceStack]
- craft_time_seconds
- tags
```

The runtime only needs to know how to validate inputs and apply outputs. This means balancing can evolve independently from the engine code.

## Game Loop Sketch

```cpp
while (running_) {
    frameDelta = clock.consumeFrameDelta();
    accumulator += frameDelta;

    processPendingCommands();

    while (accumulator >= fixedTick_) {
        state_->advanceTick(fixedTick_);
        accumulator -= fixedTick_;
    }

    if (state_->isDirty()) {
        notifyObservers(state_->createSnapshot());
    }

    throttleCpuUsage();
}
```

Key idea:

- time is measured from the real clock
- simulation advances in fixed steps
- rendering reacts to state changes rather than owning the state

## GitHub Presentation Strategy

The repository should clearly show not just features, but engineering intent:

- architecture notes before feature sprawl
- evidence of memory tooling
- explicit roadmap and milestones
- future stress-test results with measured RAM behavior

The README must stay honest. Measured results should only be published after they are actually verified.
