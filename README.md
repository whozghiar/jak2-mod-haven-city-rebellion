# Haven City: Rising Resistance — Jak 2

<p align="center">
  <img src="https://img.shields.io/badge/OpenGOAL-Mod-blue.svg" alt="OpenGOAL Mod">
  <img src="https://img.shields.io/badge/Game-Jak%202-orange.svg" alt="Target Game">
  <img src="https://img.shields.io/badge/AI--assisted-Modding-purple.svg" alt="AI Assisted">
</p>

> **Contents:** [Overview](#overview) · [Key Features](#key-features) · [Download & Play](#download--play-via-opengoal-launcher-players) · [Developer Setup](#developer-setup--local-compilation) · [Demo Video](#demonstration-video) · [Technical Documentation](#technical-documentation)

---

## Overview
Haven City's guards turn blue: blue guards in place of the red ones, a peaceful city patrolled by blue squads, or a civil war between the Baron's red guards and the blue rebels, each switched from the Mods menu. You need your own Jak 2; Jak 3 is optional (the blue guards' voices).

- **Target Game:** Jak 2
- **Repository:** [`whozghiar/jak2-mod-haven-city-rising-resistance`](https://github.com/whozghiar/jak2-mod-haven-city-rising-resistance), created from the modding base [`whozghiar/jak-project`](https://github.com/whozghiar/jak-project)

## Key Features

Three city modes, each switched from the Mods menu (L3 + SELECT, then Mods ▸ Haven City: Rising
Resistance). All three are off at each boot, and only one is on at a time: switching one on switches
the other two off. With all three off, Haven City is stock Jak 2. A mode changes the city's guards
within a second or two, no reload needed.

### Blue guards
Every guard on foot in Haven City is blue, and the guard bikes and Hellcats get blue pilots and blue
dots on the minimap. Blue in looks only: they react to your crimes, raise the alert, chase you,
shoot and arrest you like red guards, with the red guards' animations and death. About one in
three carries a grenade launcher and lobs grenades on an arc instead of firing bolts.

![Blue guards in the Industrial section](docs/img/mod/blue-guards.jpg)

### Peaceful city
Blue guards patrol beside the red ones in squads of two or three, in formation: one taser, one
rifle, one grenade launcher in a squad of three. They never join an alert against you; hit one and
its squad fights back, without raising the alarm or calling red guards. Blue guards fly some of the
guard bikes and Hellcats, and the streets get 8 guard bikes and 8 Hellcats at most (stock 4 and 3).
Hurting a citizen raises no alert either.

![A blue squad in the Industrial section](docs/img/mod/peaceful-squad.jpg)

### Rebellion
A civil war between the Baron's red and yellow guards and the blue rebels:

- **Districts:** the Slums are the rebels' (blue guards only, no alert); the war zone is a
  battlefield; every other district stays the Baron's (red and yellow guards, the stock alert).
- **War zone:** the Industrial section by default, or any mix of districts in **War zones** (up to
  the whole city). 80 guards, about 40 fighting at once, 70 % red and 30 % blue; no citizens, no
  vehicles, no Metal Heads; no alert against you.
- **Arms:** no tasers; red and yellow guards carry grenade launchers too; guards shoot at any range
  and keep their distance instead of swinging their rifles.
- **Music:** the war plays Jak 2's danger9 by default, or another track from **War music** (or none).

| Red guard | Blue guard |
|---|---|
| ![Red guard death](docs/img/mod/red-guard-death.gif) | ![Blue guard death](docs/img/mod/blue-guard-death.gif) |

![The Industrial section at war](docs/img/mod/war-60-guards.jpg)

### Blue guards' voices
With Jak 3 installed in the OpenGOAL Launcher, the blue guards speak the lines of Jak 3's
Freedom League guards (109 lines), copied from your own Jak 3 disc at install (its English voice
file, about 385 MB). Without Jak 3 the mod installs all the same and blue guards speak Jak 2's guard
lines.

### Mods menu

| Entry | Does |
|---|---|
| Blue guards | Blue guards mode on or off |
| Peaceful city | Peaceful city mode on or off |
| Rebellion | Rebellion mode on or off |
| War zones | Rebellion's war districts: All City, Slums, Water Slums, Industrial (default), Port, Bazaars, Gardens, Main Town, Stadium, Palace |
| War music | Rebellion's music: danger9 (default), danger1, battle, danger10, danger11, danger3, none |

> [!NOTE]
> The mod merges three earlier mods, which stay available on their own:
> [Blue Krimzon Guard](https://github.com/whozghiar/jak2-mod-blue-krimzon-guard),
> [Peaceful Haven City](https://github.com/whozghiar/jak2-mod-peaceful-haven-city) and
> [Haven City Rebellion](https://github.com/whozghiar/jak2-mod-haven-city-rebellion).
> An optional texture pack paints the guard bikes and Hellcats blue whatever the mode.

## Download & Play via OpenGOAL Launcher (Players)

> [!TIP]
> **No developer environment required!** Players can install and play this mod directly using the official OpenGOAL Launcher:

### Option A — Add Custom Mod Source (Recommended)
1. In the **OpenGOAL Launcher**, navigate to **Settings ▸ Mods ▸ Add Custom Mod Source**.
2. Paste this catalog URL:
   ```text
   https://raw.githubusercontent.com/whozghiar/jak2-mod-haven-city-rising-resistance/main/index.json
   ```
3. Go to the **Mods** tab, locate **Haven City Rising Resistance**, and click **Install**.
4. Select your clean PS2 game ISO when prompted. The install makes the blue guard's model from your Jak 2 disc, and copies Jak 3's voice lines when Jak 3 is installed in the launcher.

### Option B — Manual Installation from GitHub Releases
1. Download the pre-built package for your operating system from the [Releases](https://github.com/whozghiar/jak2-mod-haven-city-rising-resistance/releases) tab (`windows-v*.zip` or `linux-v*.zip`).
2. Extract the archive into your OpenGOAL Launcher features directory:
   - **Windows:** `%APPDATA%\OpenGOAL-Launcher\features\jak2\mods\_local\haven-city-rising-resistance\`
   - **Linux:** `~/.config/OpenGOAL-Launcher/features/jak2/mods/_local/haven-city-rising-resistance/`
3. Launch the game from the OpenGOAL Launcher.

---

## Developer Setup & Local Compilation

If you want to modify or compile this mod locally from source:

### 0. Get the Source
Already working in a clone of [`whozghiar/jak-project`](https://github.com/whozghiar/jak-project)? Switch to this mod there, keeping your extracted game data:
```bash
task modding-switch -- jak2-mod-haven-city-rising-resistance
```
Otherwise clone it on its own; the knowledge base used by AI agents is a submodule, so clone with it:
```bash
git clone --recurse-submodules https://github.com/whozghiar/jak2-mod-haven-city-rising-resistance.git
```
To pull the latest modding base into this mod later, run `task modding-sync-branch`.

### 1. Select the Active Game
Make sure your environment is targeting Jak 2:
```bash
task set-game-jak2
```

### 2. Binary Compilation
The mod changes the compiler (`build-actor`'s `:native-header`, the Jak 3 voice packing) and the
runtime (a second voice directory):
```bash
task build-release-game
```

### 3. Models and Voices from Your Discs
The mod ships no game file: the blue guard model is made from your own Jak 2 disc, and the Jak 3
voices are copied from your Jak 3 disc when you have it. In a development clone (games extracted in
`iso_data/`), once, or after `models.jsonc` changes (then compile with `(make-group "iso" :force #t)`):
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

The Rebellion mode, when it was a mod of its own:

[![Demonstration Video](https://img.youtube.com/vi/9zsszh1OukM/maxresdefault.jpg)](https://youtu.be/9zsszh1OukM)

**[Watch the demonstration video on YouTube](https://youtu.be/9zsszh1OukM)**

## Technical Documentation
For the complete technical breakdown, architecture and developer notes, refer to:
- [`docs/modding/current_mod/haven-city-rising-resistance_readme.md`](docs/modding/current_mod/haven-city-rising-resistance_readme.md)

---
*(AI-assisted)*
