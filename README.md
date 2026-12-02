# ZINO-KinoZhan-Realis

Modular C++ simulation engine prototype covering the **1984–1994** era under the `ZinoKino` namespace, with automated CI builds via **GitHub Actions**.

## Core Architecture
* `core/WorldTypes.hpp` — Core enums, simulation object structures, and `WorldContext` state (`year`, `city`, `district`, `crimeLevel`, `policeActive`).
* `core/GameLoreRegistry.hpp` — Era constraints (`1984–1994`), vehicle profiles, and story beats.
* `core/AudioAndDialogueSystem.hpp` — Audio channels, voice emotions, dialogue lines, ambient cues, and effective volume calculation.
* `core/PhysicsWorld.hpp` / `core/PhysicsWorld.cpp` — Kinematic step simulation for characters and vehicles.
* `main.cpp` — Simulation loop integrating world context, story beat progression, audio cues, physics steps, and end-of-run summary.

## Status
* Core simulation loop and `GitHub Actions` (`Build PC Core Engine`) building cleanly on `main`.
