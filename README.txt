# 🌊 UnderwaterWorld – Phase 2
### 3D Underwater World | C++ | OpenGL

An interactive 3D underwater world developed using **C++ and Legacy OpenGL**, featuring custom environments, interactive buildings, characters, vehicles, lighting, reflections, and sound effects.

The project is designed with a modular architecture, allowing each world section to be developed and integrated independently.

---

## 📸 Screenshots

### 🌊 Underwater World
<p align="center">
  <img src="docs/screenshots/16_coral_reef.png" width="49%">
  <img src="docs/screenshots/17_deep_trench.png" width="49%">
  <img src="docs/screenshots/18_water_surface.png" width="49%">
  <img src="docs/screenshots/01_village_road_spawn.png" width="49%">
</p>

### 🏠 Buildings & Locations
<p align="center">
  <img src="docs/screenshots/05_pineapple_house.png" width="49%">
  <img src="docs/screenshots/06_pineapple_interior.png" width="49%">
  <img src="docs/screenshots/07_patrick_rock_closed.png" width="49%">
  <img src="docs/screenshots/08_patrick_rock_lifted.png" width="49%">
  <img src="docs/screenshots/09_patrick_rock_interior.png" width="49%">
  <img src="docs/screenshots/19_squidward_moai.png" width="49%">
  <img src="docs/screenshots/20_sandy_treedome.png" width="49%">
  <img src="docs/screenshots/21_chum_bucket.png" width="49%">
  <img src="docs/screenshots/22_krabs_anchor.png" width="49%">
  <img src="docs/screenshots/23_puff_buoy.png" width="49%">
</p>

### 🍔 Restaurants & Amusement Park
<p align="center">
  <img src="docs/screenshots/03_krusty_krab_front.png" width="49%">
  <img src="docs/screenshots/04_krusty_krab_interior.png" width="49%">
  <img src="docs/screenshots/14_amusement_park.png" width="49%">
  <img src="docs/screenshots/15_arcade_interior.png" width="49%">
  <img src="docs/screenshots/02_conch_street.png" width="49%">
</p>

### ⚓ Harbor & Vehicles
<p align="center">
  <img src="docs/screenshots/10_harbor.png" width="49%">
  <img src="docs/screenshots/11_harbor_kiosk_interior.png" width="49%">
  <img src="docs/screenshots/12_rocket_sine_wave.png" width="49%">
  <img src="docs/screenshots/13_harbor_boats_lighthouse.png" width="49%">
  <img src="docs/screenshots/25_drivers_seat.png" width="49%">
  <img src="docs/screenshots/26_boatmobile.png" width="49%">
  <img src="docs/screenshots/27_driving_tugboat.png" width="49%">
</p>

### 🎮 Gameplay & Characters
<p align="center">
  <img src="docs/screenshots/28_residents.png" width="49%">
  <img src="docs/screenshots/29_player_diver.png" width="49%">
  <img src="docs/screenshots/30_house_keys_zxc.png" width="49%">
  <img src="docs/screenshots/24_mirror_reflection.png" width="49%">
</p>
---

## ✨ Features

- Fully designed underwater environment.
- Custom terrain, roads, lake, and water surface.
- Coral reefs, underwater plants, bubbles, and fish.
- Multiple interactive buildings and locations.
- Character movement and interaction.
- Drivable vehicles and watercraft.
- Dynamic lighting and underwater fog.
- Mirror reflections using OpenGL Stencil Buffer.
- Interactive doors and house elements.
- Custom textures and sound effects.
- Multiple camera perspectives.
- Modular architecture for independent world sections.

---

## 🧩 Project Versions

The project consists of six cumulative versions. Each version extends the previous one by adding a new section.

| Version | Section | Main Additions |
|:---:|---|---|
| V1 | Core World | World foundation, terrain, lake, roads, lighting, coral, bubbles, fish, and skybox |
| V2 | WestHomes | Pineapple House, Patrick's Rock, Squidward's Moai House |
| V3 | EastHomes | Sandy's Treedome, Krabs Anchor, Puff Buoy |
| V4 | Restaurants | Restaurants, surrounding area, and blue car |
| V5 | AmusementPark | Amusement Park, fence, and arcade |
| V6 | Harbor | Harbor dock, harbor office, lighthouse, rocket, and watercraft |

Each version is cumulative and identified through `VERSION.txt`.

---

## 🛠️ Technologies

- **Language:** C++
- **Graphics API:** Legacy OpenGL
- **Development Environment:** Visual Studio
- **Asset Generation:** Python
- **Version Control:** Git & GitHub

No external 3D models or third-party graphics libraries are used.

---

## 🏗️ Project Architecture

```text
UnderwaterWorld/
│
├── src/
│   ├── main.cpp
│   ├── Game
│   ├── Scene
│   ├── Camera
│   ├── Collision
│   ├── Sound
│   ├── Texture
│   ├── Light
│   └── Graphics
│
├── src/Core/
│   ├── HomeUnitBase
│   ├── HouseUnitBase
│   ├── HouseItems
│   ├── UnitDoor
│   ├── WorldUnitsManager
│   ├── Hud
│   └── DrawUtils
│
├── src/Characters/
│   ├── Player
│   ├── Diver
│   ├── CharacterBase
│   └── Resident
│
├── src/Vehicles/
│   └── DrivableUnit
│
├── src/World/
│   ├── Terrain
│   ├── Lake
│   ├── Reflector
│   ├── Mirror
│   ├── Roads
│   ├── Skybox
│   ├── WaterSurface
│   ├── Bubbles
│   └── FishSchool
│
├── src/Sections/
│   ├── Sections.cpp
│   ├── WestHomes/
│   ├── EastHomes/
│   ├── Restaurants/
│   ├── AmusementPark/
│   └── Harbor/
│
├── textures/
├── sounds/
├── tools/
└── docs/
    ├── screenshots/
    ├── sections/
    └── WORK_SPLIT.md
```

---

## 🧱 Modular Section System

Each section is designed as an independent module.

To add a new section:

1. Create a folder inside `src/Sections/<SectionName>/`.
2. Add the section's buildings, characters, and vehicles.
3. Create a `<SectionName>.cpp` file containing an `Add<SectionName>(Scene& scene)` function.
4. Register the section in `src/Sections/Sections.cpp`.
5. Add the required source files to the Visual Studio project (`vcxproj`).

Sections depend on the core classes from V1 and do not directly depend on other sections.

Removing a section registration removes it from the world without affecting the remaining sections.

### Available Scene Functions

```cpp
AddUnit()
AddVehicle()
AddResident()
AddMirror()
AddPlace()
KeepClear()
OpenLakeGate()
```

Building, dock, and resident positions can be customized by modifying their coordinates in the corresponding section registration function.

---

## 🎮 Controls

### Character Movement

| Key | Action |
|---|---|
| W / S | Move Forward / Backward |
| A / D | Rotate |
| Shift | Run |
| Space | Jump |
| Mouse + Drag | Look Around |
| F | Interact / Enter or Exit Vehicles |
| Tab | Switch Camera Mode |

### House Interactions

Available inside the six houses:

| Key | Action |
|---|---|
| Z | Toggle Light |
| X | Toggle Curtains |
| C | Toggle Radio |

### Quick Navigation

| Key | Destination |
|---|---|
| 1 | Houses |
| 2 | Krusty Krab |
| 3 | Amusement Park |
| 4 | Harbor |
| 5 | Squidward's House |
| 6 | Sandy's Treedome |
| 7 | Chum Bucket |
| 8 | Krabs Anchor |
| 9 | Puff Buoy |

Some destinations become available only after their corresponding section is added.

### Vehicle Controls

| Key | Action |
|---|---|
| F | Enter / Exit Vehicle |
| W / S | Accelerate / Reverse |
| A / D | Steering |
| Tab | Change Driving Camera |

### General Controls

| Key | Action |
|---|---|
| F1 | Controls Help |
| F2 | Wireframe Mode |
| F3 | Toggle Fog |
| F4 | Collision Boxes |
| M | Mute / Unmute Sound |
| Esc | Exit |

---

## 🚀 Installation & Running

### Requirements

- Windows
- Visual Studio 2012 or a compatible newer version
- C++ development tools
- Legacy OpenGL support

### Running the Project

1. Download or clone the repository.
2. Open `UnderwaterWorld.sln`.
3. Select **Build → Rebuild Solution**.
4. Run using **Ctrl + F5**.

For newer Visual Studio versions:

1. Right-click the Solution.
2. Select **Retarget Solution**.
3. Rebuild the project.

---

## 🔊 Asset Generation

The `tools/` directory contains Python scripts used to generate project assets.

- `make_*.py` — Shared textures and sounds.
- `textures_<section>.py` — Section-specific textures.
- `sounds_<section>.py` — Section-specific sound effects.

Generated assets are stored in the `textures/` and `sounds/` directories.

---

## 📚 Documentation

Additional documentation is available inside `docs/`:

- `docs/sections/` — Version-specific file lists and explanations.
- `docs/WORK_SPLIT.md` — Project work distribution.
- `docs/screenshots/` — Project screenshots.

---

## 👨‍💻 Development Notes

This project was developed as a modular C++ and OpenGL application, with a focus on object-oriented design, reusable components, interactive environments, and independent world sections.

**AI Assistance Disclosure:** AI assistance (Claude by Anthropic) was used in developing significant parts of the project, including shared classes, buildings, characters, vehicles, asset generators, and version organization. The project does not use ready-made 3D models or external libraries. All project components should be reviewed, understood, and tested before academic discussion, in accordance with course requirements.
