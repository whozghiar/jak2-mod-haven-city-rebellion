# Haven City: Rising Resistance — Jak 2

<p align="center">
  <img src="https://img.shields.io/badge/OpenGOAL-Mod-blue.svg" alt="OpenGOAL Mod">
  <img src="https://img.shields.io/badge/Game-Jak%202-orange.svg" alt="Target Game">
  <img src="https://img.shields.io/badge/AI--assisted-Modding-purple.svg" alt="AI Assisted">
</p>

> **Contents:** [Overview](#overview) · [Getting started](#getting-started) · [Blue guards](#blue-guards) · [Peaceful city](#peaceful-city) · [Rebellion](#rebellion) · [Blue guard vehicles](#blue-guard-vehicles) · [Blue guards' voices](#blue-guards-voices) · [Download & Play](#download--play-via-opengoal-launcher-players) · [Developer Setup](#developer-setup--local-compilation) · [Demo Video](#demonstration-video) · [Technical Documentation](#technical-documentation)

---

## Overview
Haven City: Rising Resistance adds a blue guard faction to Jak 2's Haven City, in three city modes: **Blue guards**, **Peaceful city** and **Rebellion**. Each mode was a mod of its own (Blue Krimzon Guard, Peaceful Haven City and Haven City Rebellion); they share the same idea, so they now live in one mod, with one page in the Mods menu.

- **Target Game:** Jak 2 (Jak 3 optional, for the blue guards' voices)
- **Repository:** [`whozghiar/jak2-mod-haven-city-rebellion`](https://github.com/whozghiar/jak2-mod-haven-city-rebellion), created from the modding base [`whozghiar/jak-project`](https://github.com/whozghiar/jak-project)

![The Industrial section at war](docs/img/mod/war-60-guards.jpg)

## Getting started

1. Install the mod from the OpenGOAL Launcher (see [Download & Play](#download--play-via-opengoal-launcher-players)) and start a game in Haven City.
2. Press <img src="docs/img/buttons/l3.svg" alt="L3" height="22"> + <img src="docs/img/buttons/select.svg" alt="SELECT" height="22">. The **Mods** menu opens and the game pauses. Move with the D-pad up and down, confirm with **X**, go back with **Circle**; **SELECT** closes the menu.

   ![The Mods menu with Haven City: Rising Resistance selected](docs/img/mod/menu-mods.jpg)

3. Choose **Haven City: Rising Resistance**. Its page lists the three modes.

   ![The mod's page: Blue guards, Peaceful city, Rebellion](docs/img/mod/menu-rising-resistance.jpg)

4. Switch one mode on with **X**: **Blue guards**, **Peaceful city**, or **Rebellion ▸ Enabled**. A green dot marks the mode that is on.
5. Close the menu. Within a second or two, the city's guards change.

Good to know:
- One mode runs at a time: switching one on switches the other two off.
- All three are off at each boot. With all three off, Haven City is stock Jak 2.
- Switching modes ends an alert already raised.

What to try first: switch **Rebellion** on and go to the Industrial section, the war zone by default, to watch the red and the blue guards fight.

## Blue guards
Every guard in the city is blue, on foot and in the air, pilots and minimap dots included. Blue in looks only: they act as the red guards do.

![Blue guards in the Industrial section](docs/img/mod/blue-guards.jpg)

- They react to your crimes, raise the alert, chase you, shoot and arrest you, with the red guards' animations and death.
- About one in three carries a grenade launcher and lobs grenades instead of firing bolts.
- The guard bikes and Hellcats are blue too (see [Blue guard vehicles](#blue-guard-vehicles)).

Try it:
1. Switch **Blue guards** on.
2. Look at the minimap: the guards are blue dots.
3. Hit a citizen: the blue guards raise the alert and chase you as red guards would.

## Peaceful city
Only blue squads patrol the city, and no alert rises against you.

![A blue squad in the Industrial section](docs/img/mod/peaceful-squad.jpg)

- The guards walk in squads of two or three, in formation. A squad of three has one taser, one rifle and one grenade launcher.
- Hit a guard and only its squad fights back; hurting a citizen raises no alert either.
- Up to 8 guard bikes and 8 Hellcats fly, all blue (the stock game has 4 and 3).

Try it:
1. Switch **Peaceful city** on.
2. Follow a squad: its guards keep their places around the leader.
3. Hit one of them: its squad turns on you, and the alert stays at zero.

## Rebellion
The Baron's red guards and the blue rebels wage war, district by district.

![The Rebellion page: Enabled, War zones, War music](docs/img/mod/menu-rebellion.jpg)

Rebellion has a page of its own: **Enabled** starts or ends the war, **War zones** picks where it is fought, **War music** what plays. War zones and War music stay greyed until Enabled is on.

The city's districts:
- **The Slums** belong to the rebels: blue guards only, and no alert.
- **The war zone** is a battlefield: 80 guards, about 40 fighting at once, half red and half blue; a few citizens run for cover; no Metal Heads; no alert against you.
- **Every other district** stays the Baron's: red and yellow guards, and the stock alert.

In the war zone:
- **You fight on the blue side.** A red guard attacks you when you are closer to it than any blue guard, within 60 m and in its sight. Blue guards never do.
- **Ships:** up to 5 guard bikes and 5 Hellcats of each color. The red ships hunt the blue guards on foot, the blue ships the red and yellow guards. A blue ship never turns on you, even when you hit it or a red district raises an alert.
- **Turrets:** the city's red anti-air turrets rise for a blue ship within 100 m and fire on it until it falls or flies off.
- **Arms:** no tasers; red and yellow guards carry grenade launchers too; guards shoot at any range and keep their distance.

![A red anti-air turret firing at a blue ship](docs/img/mod/war-turret.jpg)

### War zones

![The War zones page: All City and the nine districts, Industrial ticked](docs/img/mod/menu-war-zones.jpg)

Tick any mix of districts to make them battlefields, or **All City** for a war everywhere. **Industrial** is the default. A district switched on while you stand in it fills with guards of both sides at once.

### War music

![The War music page: seven choices, Danger 9 ticked](docs/img/mod/menu-war-music.jpg)

Pick the track that plays in the war zone: Danger 9 (the default), Danger 1, Battle, Danger 10, Danger 11, Danger 3, or None for no war music. Leaving Rebellion brings the city's own music back.

Try it:
1. Open **Rebellion** and switch **Enabled** on.
2. Go to the Industrial section: red and blue guards fight, and the ships of each side fire on the other side's guards.
3. Walk toward the red guards, away from the blue ones: the red guards turn on you.
4. Stand in another district, open **War zones** and tick it: the war starts around you.
5. Open **War music** and pick another track.

## Blue guard vehicles
The blue guard bikes and Hellcats are Jak 2's own, every red part repainted blue, made from your Jak 2 when the mod is installed.

![A stock red Hellcat and a blue one, each seen up close from the same place](docs/img/mod/hellcats-red-blue.jpg)

![A stock red guard bike and a blue one, each seen up close from the same place](docs/img/mod/bikes-red-blue.jpg)

- Jak's blows and Dark Jak's bomb hit them as they hit the red ones.
- A damaged blue bike or Hellcat keeps its intact look: it does not dent or break apart as a red one does.
- Take a guard bike or a Hellcat, blue or red, in any mode: its pilot falls out next to it, in his own color.

## Blue guards' voices
In Rebellion's war, with Jak 3 installed in the OpenGOAL Launcher, the blue guards speak the lines of Jak 3's Freedom League guards in your game's language (English for Japanese and Korean), copied from your own Jak 3 at install. Without Jak 3, they speak Jak 2's guard lines.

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
