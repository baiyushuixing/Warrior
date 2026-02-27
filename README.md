# Warrior — Unreal Engine 5 C++ Action RPG

A personal learning project following the Udemy course **"Unreal Engine 5 C++: Advanced Action RPG"**, extended with custom combat mechanics inspired by Nioh 3.

## Project Goals

- **Combo / Input-Based Moves** — chained attacks driven by key-input sequences
- **Decoupled Weapon System** — highly extensible weapon move derivations via Data Assets + GAS
- **Parry & Perfect Parry** — timing-window deflection mechanics
- **Dodge & Perfect Dodge / Foresight Slash** — i-frame and counter-attack opportunities
- **Insight / Resolve Mechanics** — resource systems that gate advanced techniques
- **Enemy AI (Behavior Trees)** — reactive enemies with sensing, patrol, and attack phases

## Engine & Tooling

| Item | Version |
|------|---------|
| Unreal Engine | 5.7 |
| Language | C++ 17 |
| Plugin | Gameplay Ability System (GAS) |
| IDE | Visual Studio 2022 / Rider |

## Project Structure

```
Warrior/
├── Config/                        # Engine / Game / Input ini files
├── Content/                       # Blueprints, Meshes, Animations, etc.
└── Source/
    └── Warrior/
        ├── AbilitySystem/
        │   ├── Abilities/         # Gameplay Abilities (attacks, parry, dodge …)
        │   ├── Attributes/        # Attribute Sets (health, stamina, resolve …)
        │   └── GameplayEffects/   # GE headers (damage, buff, debuff …)
        ├── Characters/            # Base, Hero, and Enemy character classes
        ├── Components/            # Combat Component and other actor components
        ├── Controllers/           # Player & AI controllers
        ├── DataAssets/            # Weapon data, move-set tables
        ├── GameModes/             # Game mode classes
        ├── Interfaces/            # Combat and interaction interfaces
        ├── Items/
        │   └── Weapons/           # Weapon actor base and derived classes
        └── WarriorTypes/          # Shared enums, structs, and type definitions
```

## Getting Started

1. Install **Unreal Engine 5.7** via the Epic Games Launcher.
2. Clone this repository.
3. Right-click `Warrior.uproject` → **Generate Visual Studio project files**.
4. Open `Warrior.sln` and build with **Development Editor | Win64**.
5. Launch the editor by running `Warrior.uproject`.

## Learning Roadmap

- [x] Project setup and module configuration
- [x] Base character class with movement and camera
- [x] Hero character — player input (Enhanced Input)
- [x] Enemy character — AI Controller skeleton
- [x] Weapon Actor base class
- [x] Combat Component (hit-detection, combo state machine)
- [x] GAS integration — Attribute Sets & Gameplay Abilities scaffolding
- [ ] Combo input system and move cancelling
- [ ] Parry / Perfect Parry window detection
- [ ] Dodge / Perfect Dodge with i-frames
- [ ] Foresight Slash counter mechanic
- [ ] Insight & Resolve resource bars
- [ ] Enemy AI Behavior Trees (patrol → alert → attack)
- [ ] Boss move design and phase transitions
