# Haven City Rebellion — Jak 2

<p align="center">
  <img src="https://img.shields.io/badge/OpenGOAL-Mod-blue.svg" alt="OpenGOAL Mod">
  <img src="https://img.shields.io/badge/Game-Jak%202-orange.svg" alt="Target Game">
  <img src="https://img.shields.io/badge/Status-Work%20in%20Progress-yellow.svg" alt="Work in Progress">
  <img src="https://img.shields.io/badge/AI--assisted-Modding-purple.svg" alt="AI Assisted">
</p>

---

> [!WARNING]
> ### ⚠️ Work in Progress — Stability Notice
> This mod is currently under **active development**. While fully playable, players and testers may encounter **occasional unexpected game crashes** (e.g. `exit status 5` / process allocation limits) due to the high density of concurrent combatants, process slot exhaustion or heap memory fatigue under sustained heavy battle, or level streaming crossfades.
> Detailed health telemetry is periodically printed to the console terminal to help monitor heap memory and active process slots.

> [!NOTE]
> This mod moved from the `jak2/features/haven-city-rebellion` branch of [whozghiar/jak-project](https://github.com/whozghiar/jak-project) to this repository. Earlier releases stay installable from the launcher catalog.

## 📖 Overview
Adds the **Blue Crimson Guard** as its own standalone entity (`crimson-blue-guard`) with high-fidelity combat AI and custom textures, alongside the **City Insurrection** mode: a full-scale territorial civil war across Haven City between Baron Praxis's loyalist forces and the rebel blue guard insurgent faction.

- **Target Game:** Jak 2
- **Repository:** [`whozghiar/jak2-mod-haven-city-rebellion`](https://github.com/whozghiar/jak2-mod-haven-city-rebellion) — Standalone blue-guard traffic + City Insurrection territorial civil war.

### Mod Family
| Repository | Description |
|---|---|
| [`whozghiar/jak2-mod-blue-krimzon-guard`](https://github.com/whozghiar/jak2-mod-blue-krimzon-guard) | Blue guards replacing red guards, identical behaviour, optional grenade launcher |
| [`whozghiar/jak2-mod-peaceful-haven-city`](https://github.com/whozghiar/jak2-mod-peaceful-haven-city) | Neutral blue patrol **squads** — formation nav, mutual defense, friendly-fire immunity |
| **`whozghiar/jak2-mod-haven-city-rebellion`** *(this mod)* | Full **territorial civil war** — district zoning, autonomous inter-faction combat, 80-guard war zones, artillery grenade launchers, alert-free zones |

---

## ✨ Key Features

### 🔵 Standalone Custom Entity (`crimson-blue-guard`)
- **Native GOAL Type:** A standalone subclass of `crimson-guard` with its own mesh and textures, not a simple global texture swap. Standard red and yellow guards spawn alongside.
- **The red guard's animations:** Blue guards play the red guards' own animations (idle, walk, run, shooting, grenade throw, rolls, hits, knockdowns, getting up), at the same pace, with their footstep sounds.
- **The red guard's death:** Blue guards die exactly like red guards: the same collapse or knockdown, then the same burst of purple dark-eco sparks while the body vanishes.

  | Red guard | Blue guard |
  |---|---|
  | ![Red guard death](docs/img/mod/red-guard-death.gif) | ![Blue guard death](docs/img/mod/blue-guard-death.gif) |
- **Jak 3's Freedom League voices (optional):** In the war, the guards' lines alternate between a blue guard and a red guard, at the stock pace. If Jak 3 is installed in the OpenGOAL Launcher, blue guards speak the lines of Jak 3's blue Freedom League guards (battle cries, hits, chatter, victories: 109 lines), copied from **your own Jak 3 disc** at install (its English voice file, about 385 MB; English whatever the game's language). Without Jak 3 the mod installs all the same and blue guards speak Jak 2's guard lines.
- **Independent Faction Logic:** Passive towards Jak by default; does not join general police alerts against him. Defends itself without raising the city-wide alarm.

### ⚔️ City Insurrection Mode

**The mod ships OFF.** It is enabled in-game with **L3 + SELECT** under `Mods ▸ crimson-blueguard-insurrection ▸ Enable` (works in retail boot, no debug mode required).
With it **off, Haven City is byte-for-byte stock Jak 2** — no blue guards, retail guard density,
retail alerts and guard combat. The `War zones` submenu (district bitmask, default Industrial) and
`War music` picker sit in the same submenu. Toggling the mod re-rolls / purges the city traffic on
the spot; the choice persists across level reloads.

When enabled:
- **Territorial District Zoning:**
  - **Slums (`ctysluma/b/c`):** Insurgent stronghold. 100% blue rebel guards, no police gunships, alarm-free haven.
  - **Loyalist Districts:** Baron Praxis control. 100% red and yellow loyalist police with vanilla enforcement.
  - **War Zone (Industrial `ctyinda/b` by default, or any mix of districts toggled in the `War zones` submenu, up to All City):** An active battlefield where opposing factions hunt and engage each other on sight.
- **Autonomous Inter-Faction Warfare:** Blue and red/yellow guards engage at long range (~150m scan) with no police pursuit or wanted level triggered against Jak.
- **Civilian Evacuation:** Civilians, civilian hovercrafts, and ambient metalheads are automatically purged from the conflict zone to dedicate memory and process slots to the firefight.
- **Dynamic Faction Balancing (70% Loyalists / 30% Insurgents):** Street-level real-time balancing ensures loyalist forces maintain tactical superiority over the rebel forces.

### 💥 War-Zone Guard Density (80 Guards, about 40 Fighting at Once)
- **Two Guard Pools Mobilized:** Pool 6 (`crimson-guard-1`) at 40 guards and Pool 4 (`crimson-guard-0`) at 40, nearly four times the former 22. About 40 of them fight at once around Jak; the others wait in their pools and replace the dead. Pool 7 (`crimson-guard-2`) can never spawn in Haven City, so it stays off.

  ![The Industrial section at war](docs/img/mod/war-60-guards.jpg)
- **Dense Spacing (`inv-density-factor 1.25`):** The engine's own dense preset, spawning combatants 4x denser than vanilla (5.0) across sidewalks and streets.
- **Continuous Battlefield Reinforcement (`fast-spawn #t`):** War zone losses are replenished in real-time frame-by-frame.

### 🎯 Overhauled Ranged Arsenal & Melee Minimization
- **0% Tasers:** Melee taser/baton guards are completely disabled in Insurrection mode.
- **Grenade Launchers for Red & Yellow Guards:** Loyalists are equipped with high-explosive grenade launchers (`vehicle-grenade`) featuring parabolic ballistic trajectories alongside standard pulse rifles.
- **Minimized Melee Attempts:**
  - Guards no longer abandon shooting to perform awkward rifle-butt swings.
  - The vanilla 10-meter shooting lockout is eliminated; guards fire at any range, including point-blank.
  - Initial reaction delay reduced from 1.0–3.0s down to 0.4–1.0s for faster fire.
  - Standoff flanking positioning: guards maintain an arc of ~6.5m (rifle) to ~9m (grenade launcher).
  - Guard bumping collisions in dense streets no longer trigger melee states.

### 📊 Real-Time Terminal Telemetry Logs
- Health metrics logged to the terminal every 5 seconds:
  `[INS-METRICS] Heap: ... | Slots: ... | Combatants (act/tot): ... | P4(...) P6(...) P7(...) | Zone: conflict`

---

## 🎥 Demonstration Video

[![Demonstration Video](https://img.youtube.com/vi/9zsszh1OukM/maxresdefault.jpg)](https://youtu.be/9zsszh1OukM)

▶️ **[Watch the demonstration video on YouTube](https://youtu.be/9zsszh1OukM)**

---

## 🚀 Step-by-Step Guide to Run the Mod

### 1. Select the Active Game
```bash
task set-game-jak2
```

### 2. Binary Compilation
Required once if C++ engine tools have changed:
```bash
task build-release-game
```

### 3. Models and Voices from Your Discs
The mod ships no game file: the blue guard model is made from your own Jak 2 disc, and the Jak 3
voices are copied from your Jak 3 disc when you have it (Jak 3 is optional). The OpenGOAL Launcher
does this at install. In a development clone (games extracted in `iso_data/`), once, or after
`models.jsonc` changes or Jak 3's files come or go (then compile with
`(make-group "iso" :force #t)`):
```bash
task modding-models -- --game jak2
task extract
```

### 4. Launch the Game
```bash
task boot-game
```
*(Or launch via the OpenGOAL REPL using `task repl`, then compile and run with `(mi)` and `(boot-game)`).*

---

## 📖 Technical Documentation
For complete technical notes, engine modifications, and architecture:
- 📄 [`docs/modding/current_mod/blue_guard_reskin_readme.md`](docs/modding/current_mod/blue_guard_reskin_readme.md)

---
*(AI-assisted)*
