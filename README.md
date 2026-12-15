# Haven City: Rising Resistance — Jak 2

<p align="center">
  <img src="https://img.shields.io/badge/OpenGOAL-Mod-blue.svg" alt="OpenGOAL Mod">
  <img src="https://img.shields.io/badge/Game-Jak%202-orange.svg" alt="Target Game">
  <img src="https://img.shields.io/badge/AI--assisted-Modding-purple.svg" alt="AI Assisted">
</p>

> **Contents:** [Overview](#overview) · [Key Features](#key-features) · [Download & Play](#download--play-via-opengoal-launcher-players) · [Developer Setup](#developer-setup--local-compilation) · [Demo Video](#demonstration-video) · [Technical Documentation](#technical-documentation)

---

## Overview
A blue guard faction in Jak 2's Haven City, in three modes that were mods of their own: Blue Krimzon Guard, Peaceful Haven City and Haven City Rebellion.

- **Target Game:** Jak 2
- **Repository:** [`whozghiar/jak2-mod-haven-city-rebellion`](https://github.com/whozghiar/jak2-mod-haven-city-rebellion), created from the modding base [`whozghiar/jak-project`](https://github.com/whozghiar/jak-project)

## Key Features
- **Blue guards:** every guard in the city is blue, guard bikes, Hellcats and their pilots included, and acts as the red guards do. The blue guard bikes and Hellcats are Jak 2's own, every red part repainted blue, and Jak's blows and Dark Jak's bomb hit them as they hit the red ones. A blue bike or Hellcat keeps its intact look when it takes damage: it does not dent or break apart as a red one does.
- **Peaceful city:** only blue guards patrol, in squads, and no alert rises against you: a squad you attack fights back alone. The guard bikes and Hellcats are blue.
- **Rebellion:** the Baron's red guards and the blue rebels, half and half, wage war in the districts you pick, on foot and in guard bikes and Hellcats of both colors (up to 5 of each), while a few citizens run for cover. The ships of each side shoot the other side's guards on foot: the red ships hunt the blue guards, the blue ships the red and yellow guards, and a blue ship never turns on you, even when you hit it or the red districts raise an alert. You fight on the blue side: a red guard attacks you when you are closer to it than any blue guard, within 60 m and in its sight, while the blue guards and ships never do. Take a guard bike or Hellcat and its pilot falls out next to it, in his own color. A district switched into the war fills with guards of both sides at once, wherever you stand. The city's red anti-air turrets fire on the blue ships. The war has its own music, which you pick; the city's music comes back when you leave Rebellion.
- **Blue guards' voices:** with Jak 3 installed in the OpenGOAL Launcher, the blue guards speak with the Freedom League's voices in your game's language, copied from your own Jak 3.

| Blue guards | Peaceful city |
|---|---|
| ![Blue guards in the Industrial section](docs/img/mod/blue-guards.jpg) | ![A blue squad in the Industrial section](docs/img/mod/peaceful-squad.jpg) |

![A blue Hellcat and its blue pilot](docs/img/mod/blue-hellcat.jpg)

![A stock red Hellcat and a blue one, each seen up close from the same place](docs/img/mod/hellcats-red-blue.jpg)

![A stock red guard bike and a blue one, each seen up close from the same place](docs/img/mod/bikes-red-blue.jpg)

![The Industrial section at war](docs/img/mod/war-60-guards.jpg)

![A red anti-air turret firing at a blue ship in Rebellion](docs/img/mod/war-turret.jpg)

Press <img src="docs/img/buttons/l3.svg" alt="L3" height="22"> + <img src="docs/img/buttons/select.svg" alt="SELECT" height="22"> to open the Mods menu, then choose **Haven City: Rising Resistance**. One mode runs at a time, and all are off at each boot. Switching modes ends an alert already raised. Rebellion is a page of its own: Enabled switches it, War zones picks its districts and War music its music.

![The Rebellion page of the Mods menu](docs/img/mod/menu-rebellion.jpg)

## Download & Play via OpenGOAL Launcher (Players)

> [!TIP]
> **No developer environment required!** Players can install and play this mod directly using the official OpenGOAL Launcher:

### Option A — Add Custom Mod Source (Recommended)
1. In the **OpenGOAL Launcher**, navigate to **Settings ▸ Mods ▸ Add Custom Mod Source**.
2. Paste this catalog URL:
   ```text
   https://raw.githubusercontent.com/whozghiar/jak2-mod-haven-city-rebellion/main/index.json
   ```
3. Go to the **Mods** tab, locate **Haven City Rising Resistance**, and click **Install**.
4. Select your clean PS2 game ISO when prompted. The launcher will automatically extract assets and launch the game!

### Option B — Manual Installation from GitHub Releases
1. Download the pre-built package for your operating system from the [Releases](https://github.com/whozghiar/jak2-mod-haven-city-rebellion/releases) tab (`windows-haven-city-rebellion-v*.zip` or `linux-haven-city-rebellion-v*.zip`).
2. Extract the archive into your OpenGOAL Launcher features directory:
   - **Windows:** `%APPDATA%\OpenGOAL-Launcher\features\jak2\mods\_local\haven-city-rebellion\`
   - **Linux:** `~/.config/OpenGOAL-Launcher/features/jak2/mods/_local/haven-city-rebellion/`
3. Launch the game from the OpenGOAL Launcher.

---

## Developer Setup & Local Compilation

If you want to modify or compile this mod locally from source:

### 0. Get the Source
Already working in a clone of [`whozghiar/jak-project`](https://github.com/whozghiar/jak-project)? Switch to this mod there, keeping your extracted game data:
```bash
task modding-switch -- jak2-mod-haven-city-rebellion
```
Otherwise clone it on its own; the knowledge base used by AI agents is a submodule, so clone with it:
```bash
git clone --recurse-submodules https://github.com/whozghiar/jak2-mod-haven-city-rebellion.git
```
To pull the latest modding base into this mod later, run `task modding-sync-branch`.

### 1. Select the Active Game
Make sure your environment is targeting Jak 2:
```bash
task set-game-jak2
```

### 2. Binary Compilation
- **Status:** `task build-release-game` (the compiler and the runtime changed: `build-actor`'s `:native-header`, the Jak 3 voice packing and a second voice directory).
```bash
task build-release-game
```

### 3. Asset Extraction
- **Status:** Required. The blue guard and the blue guard vehicles are made from your Jak 2 disc, and the Jak 3 voices of each language are copied from your Jak 3 disc when you have it (games extracted in `iso_data/`). Run it once, and again after `models.jsonc` changes, then compile with `(make-group "iso" :force #t)`.
```bash
task modding-models -- --game jak2
task extract
```

### 4. Launch the Game
Run the game natively:
```bash
task boot-game
```
*(Or launch via the OpenGOAL REPL using `task repl`, then compile and run with `(mi)` and `(r)`).*

## Demonstration Video

[![Demonstration Video](https://img.youtube.com/vi/9zsszh1OukM/maxresdefault.jpg)](https://youtu.be/9zsszh1OukM)

**[Watch the demonstration video on YouTube](https://youtu.be/9zsszh1OukM)**

## Technical Documentation
For the complete technical breakdown, architecture and developer notes, refer to:
- [`docs/modding/current_mod/haven-city-rebellion_readme.md`](docs/modding/current_mod/haven-city-rebellion_readme.md)

---
*(AI-assisted)*
