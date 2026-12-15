# Jak 2 — Haven City: Rising Resistance (`haven-city-rebellion`)

The developer guide of Haven City: Rising Resistance: how its blue guard is built, its three city
modes and their Mods menu page, the engine changes, and how to test them. The player's view is the
root `README.md`.

> - **Repository:** [`whozghiar/jak2-mod-haven-city-rebellion`](https://github.com/whozghiar/jak2-mod-haven-city-rebellion)
> - **Merges:** Blue Krimzon Guard, Peaceful Haven City and Haven City Rebellion, three former mods.
>   The first two stay available on their own (`jak2-mod-blue-krimzon-guard`,
>   `jak2-mod-peaceful-haven-city`); Haven City Rebellion's repository holds this mod, under its
>   catalog key `haven-city-rebellion` (its releases up to v1.1.1 are the former mod)
> - **Depends on:** the existing `build-actor` custom-actor pipeline
>   (`goal_src/jak2/lib/project-lib.gp`, `goalc/build_actor/`)
> - **Mod artifact (AGENTS.md rule 8):** [Haven City: Rising Resistance](https://claude.ai/artifact/RUkRbLFuDwK3iPQ6LQ3xW8),
>   the features with GIFs from the smoke tests; update it with every change to the mod
> - **Smoke tests:** [`haven-city-rebellion_tests.md`](haven-city-rebellion_tests.md)

---

## 1. What this is

A blue-recolored Crimson Guard, added as its **own standalone GOAL entity** (`crimson-blue-guard`)
rather than a global texture replacement — the stock red `crimson-guard` keeps spawning
unmodified. The blue variant plays the red guard's own clips (§3.3), dies through the red guard's
own death states with the same purple cloud (§3.4), and keeps its collision; its main
difference is that it is passive toward Jak by default, and only becomes
personally hostile toward him if he attacks it directly (no city-wide alarm either way) — see §5.
It also has 8 HP, rolls its own weapon and keeps a ranged standoff distance (§6, §8).
A separate, manually-triggered function makes it fight another guard on purpose (also §5).

The mod has three city modes, all off by default and exclusive (one on switches the two others
off), each from a former mod:

| Mode (Mods menu) | Flag | Former mod | Guards on foot |
|---|---|---|---|
| Blue guards | `*mod-city-blue-guards?*` | Blue Krimzon Guard | every ambient guard is a `crimson-blue-guard-reskin`, a red guard in blue (§9.1) |
| Peaceful city | `*mod-city-peaceful?*` | Peaceful Haven City | `crimson-blue-guard` patrol squads only, no red or yellow guard (§9.2) |
| Rebellion | `*mod-city-insurrection?*` | Haven City Rebellion | the three-front civil war of `crimson-blue-guard` and red guards (§9.3) |

The three flags are defined in `engine/ai/traffic-h.gc` (GAME, always loaded), so a mode switched
on outside the city stays on when the city loads.

The model is made from the player's own Jak 2 disc, never committed: `mod_models`
(`scripts/modding/mod_models.py`, `task modding-models` in a clone, the extractor at a launcher
install) reads `custom_assets/jak2/models/models.jsonc`, rips `FRA.DGO`'s `crimson-guard-lod0`
(the native skeleton of 38 joints, its 40 clips already in the stock order, its 37 primitives)
and writes `custom_assets/jak2/models/custom_levels/crimson-blue-guard.glb` (build-actor) and
`custom_assets/jak2/models/common/crimson-blue-guard-lod0.glb` (the renderer, §4.3), both
gitignored. The red armor images turn blue there (recolor rule: hues -15 to 15 degrees turned
216, saturation 0.3 or more, brightness x 0.88; renamed `<image>-crimson-blue-guard`), and the
dark guard's yellow armor pieces take the red guard's images first (the manifest's `images`), as
the hand-painted model committed before did. That model differed only there: its six blue images
were 128 x 128 copies (32 and 64 here), of the same colors.

## 2. The core problem: animation slot indices

`crimson-guard`'s ~3650 lines of AI/state-machine code (`guard.gc`,
`goal_src/jak2/levels/city/traffic/citizen/guard.gc`) reference its animations almost entirely by **numeric
slot index** into its art-group's element array — either through overridable fields
(`anim-walk`, `anim-run`, `anim-get-up-front`, ...) set once in `init-enemy!`, or, in a handful of
methods (`enemy-method-77`, `enemy-method-78`, `set-behavior!`), as **raw literals** baked
directly into the method body (`(-> this draw art-group data 42)` and friends).

The native `crimson-guard-ag` art-group has a fixed layout (see
`decompiler/config/jak2/ntsc_v1/art-group-info.min.json`, key `crimson-guard-ag`):

| Slot | Content |
|---|---|
| 0 | `crimson-guard-lod0-jg` (skinned mesh) |
| 1 | `crimson-guard-lod0-mg` |
| 2 | `crimson-guard-lod2-mg` |
| 3 | `crimson-guard-shadow-mg` |
| 4..43 | 40 animations, in a fixed order (`idle`@4, `walk`@5, `run`@6, ..., `get-up-front`@33, `get-up-back`@34, ...) |

The existing `build-actor` tool (`goalc/build_actor/jak2/build_actor.cpp`) does **not** reproduce
this layout for a standalone custom actor: it always emits a 2-slot header (`jgeo`, one dummy
null slot) before the animations, and it orders animations by their order in the source `.glb`'s
`animations` array — which a normal Blender/glTF export sorts alphabetically. Building the blue
guard "as-is" would have put `crimson-blue-guard-ag`'s `idle` at slot 2 instead of 4, `get-up-back`
at some alphabetically-derived slot instead of 34, etc. — silently playing the *wrong* animation
in every hardcoded-index code path, breaking the "identical behavior" requirement in subtle,
hard-to-notice ways (e.g. only the vehicle-knockout or yellow-eco-hit reactions, which use raw
literals, would be wrong).

## 3. The fix — two additive, opt-in pieces

### 3.1 `build-actor :native-header #t`

`goal_src/jak2/lib/project-lib.gp`'s `build-actor` macro gained a new `&key (native-header #f)`
parameter, threaded through to the `build-actor2` data-compiler tool
(`goalc/make/Tools.cpp::BuildActor2Tool`) and finally to
`jak2::BuildActorParams2::native_anim_header` (`goalc/build_actor/jak2/build_actor.h`). When set,
`run_build_actor` (`goalc/build_actor/jak2/build_actor.cpp`) emits **two extra null placeholder
slots** after the mesh, padding the header from 2 to 4 slots — matching the native layout exactly.
Default is `#f`, so every existing custom actor (`test-actor`, the jetboard, etc.) is completely
unaffected.

```lisp
(build-actor "crimson-blue-guard" :force-run #t :native-header #t)
```

### 3.2 The clip order

`crimson-blue-guard-ag`'s clip N must be `crimson-guard-ag`'s clip N. The rip's clips are already
in that order (the 40 names of `art-group-info.min.json`), and `mod_models` keeps it; together
with the 4-slot native header the slots line up. (A Blender export sorts clips by name: the model
is no longer exported from Blender, so the former reorder script is gone.)

With both pieces in place, `crimson-blue-guard` needs only to override
`init-enemy!` (`goal_src/jak2/levels/city/traffic/citizen/crimson-blue-guard.gc`) to point at its
own skeleton-group by name — every other inherited method/state from `crimson-guard` keeps
working with the exact same numeric indices, unmodified. Since §3.3 the indices point into the red
guard's own art group, so the `.glb`'s clips are only a fallback.

```lisp
(deftype crimson-blue-guard (crimson-guard)
  (...)) ;; the inert squad-* fields

(def-art-elt crimson-blue-guard-ag crimson-blue-guard-lod0-jg 0)
(def-art-elt crimson-blue-guard-ag crimson-blue-guard-lod0-mg 1)

(defskelgroup skel-crimson-blue-guard crimson-blue-guard crimson-blue-guard-lod0-jg -1
              ((crimson-blue-guard-lod0-mg (meters 999999)))
              :bounds (static-spherem 0 0 0 5)
              :origin-joint-index 3)

(defmethod init-enemy! ((this crimson-blue-guard))
  ;; identical to crimson-guard's init-enemy!, except the skeleton-group name
  ...)
```

### 3.3 The red guard's clips

The model's own clips did not play like the stock ones (pace, and no effect frames). `crimson-blue-guard-wear-red-clips`, called by `init-enemy!` right after
`initialize-skeleton`, makes the draw-control look its clips up in the stock `crimson-guard-ag`
instead: it finds that art group in the guard's own level directory (`string-array` /
`art-group-array`, never `load-to-heap-by-name`, which loads from disk in a debug boot), checks
that its joint geometry has the blue model's joint count (both are the stock 38 joints), and sets
`(-> draw art-group)`. The blue lods were already set up from the guard's own art group, so the
blue mesh stays. Every `(-> draw art-group data N)` of the inherited states now plays the red
guard's clip N: idle, walk, run, shoot, grenade, roll, hit, knocked, get-up and death all look like
the red guard's.

A build-actor model has no `effect-name` lump, so `initialize-skeleton` gives it no
effect-control and the clips' effect frames (footsteps, the death clip's `'event-death`) never
ran. The same function allocates one on the process heap (init time, before the heap is shrunk;
the heap walk relocates it like a stock one), with `effect-control-flag ecf0` set (§3.4).

### 3.4 The red guard's death

The blue guard runs the stock death states: `die` (standing collapse, clip 17), `knocked` with a
fatal hit (knocked-land) and `die-falling`, then `cleanup-for-death` back into its pool. The death
clips send `'event-death`, and `crimson-guard`'s handler answers with
`(do-effect (-> skel effect) 'death-default ...)`. That effect sets the draw's `death-timer`, which
sends the mesh to the generic renderer for 15 frames, and the generic renderer crashes on a
build-actor model's dummy `merc-ctrl` (`exit status 5`). So the guard's effect-control has `ecf0`:
`do-effect` first sends the guard `'effect-control`, as stock `citizen-enemy` does, and the blue
guard answers `'death-default` itself (`crimson-blue-guard-start-death`) and returns `#t`, which
skips the stock effect:

- what the stock death-info branch does, minus the timer: `"enemy-fizz"`, `'death-start`
  (the death-start flag, the pickup drop, the parent's `'child-die`), once, only for a guard
  already dying (`ecf1`, set by `dying`);
- a child process, `crimson-blue-guard-death-cloud`, makes the cloud for the effect's own length
  (`death-default`'s 75 ticks over the display's time factor: 15 frames): each frame
  `*crimson-blue-guard-death-sparks*` (152) purple sparks of `death-default`'s part 73 through
  `merc-death-spawn` (the death texture), at random joints scattered by up to 30 cm, the mesh
  hidden from the 4th frame (`death-default`'s overlap), then `'death-end`. The die states wait for
  their children before `cleanup-for-death`, so the cloud always finishes. It reads the guard
  from its parent pointer after each `suspend`: a pointer kept across a suspend goes stale when the
  dead-pool heap compacts.

The stock effect launches one spark per 10th to 19th mesh vertex each frame; 152 sparks a frame
matched a red guard's cloud in the side-by-side GIFs of smoke test T3.

### 3.5 Jak 3's voices

In City Insurrection's war, blue guards speak Jak 3's Freedom League guard lines (`grds###a`/`b`,
both voices, 109 lines) and the guard channel alternates between the factions.

- **The files, from the player's disc, when Jak 3 is there.** `custom_assets/jak2/models/models.jsonc`
  lists Jak 3's `VAG/VAGDIR.AYB` and its five wads (`VAG/VAGWAD.ENG`, `.FRE`, `.GER`, `.ITA`,
  `.SPA`, 385 MB each) under `files`, and Jak 3 under
  `optional_games` (not `games`): the extractor passes Jak 3's disc to `mod_models` only when it
  finds it (`run_mod_models`, `decompiler/extractor/main.cpp`), and `mod_models` skips a file of an
  optional game whose disc is missing. Without Jak 3 the install goes on (before, `games` stopped it
  with error 4060). The copies land in `custom_assets/jak2/voices/jak3/` (gitignored). Nothing of
  Jak 3 is committed.
- **The pack, at build.** `game.gp`'s `pack-jak3-vags` step (goalc, `goalc/make/Tools.cpp`) runs
  when those files exist (GOOS `file-exists?`, `common/goos/Interpreter.cpp`): it reads Jak 3's
  directory (64-bit entries: 42-bit name, stereo and international bits, rate index, 32 KB page)
  and writes the lines into a Jak 2 directory, `VAGDIRM.AYB` (count, then 8 characters, 2048-byte
  sector, flags), and wads `VAGWADM.<language>`, each with Jak 3's lines of its language: the output's extension
  picks the input wad, and Japanese and Korean, which Jak 3's disc lacks, take the English ones.
  A directory entry has one start sector for every language, so a line takes the room of its
  longest language in every wad (the overlord reads a line's size from its own header). A Jak 3 line
  ends with an end frame (ADPCM flag 1) and a closing frame (flag 7), Jak 2's lines with neither:
  Jak 2's overlord ends a stream by its size, and the end flag stopped the voice first, so the
  line never finished and held the guard voice channel (no guard spoke again in that run). The
  tool drops the closing frame and clears the end flags (`strip_jak3_vag_end`).
- **The overlord.** Jak 2's `VAGDIR.AYB` is full (2728 entries, `VAG_COUNT`), so the lines go in a
  second directory: `game/overlord/jak2/iso.cpp` loads `VAGDIRM.AYB` when it exists,
  `FindVAGFile` searches it after the stock one, and `iso_api.cpp` opens `VAGWADM` for its
  entries (`IsModVagEntry`); it looks the directory up only when the file is there (`FS_Exists`,
  `game/overlord/common/fake_iso.cpp`), since the lookup logs a missing name. Jak 3's lines are VAG
  files like Jak 2's (header with sample rate).
- **The speech.** `pc/features/crimson-blueguard-speech.gc` (GAME, since speech runs in every
  level) takes every guard request through a hook at the top of `speech-channel-method-9`
  (`speech.gc`): with `*mod-city-insurrection?*` `#t`, a blue guard asks for a blue copy of its
  Jak 2 speech type, kept in a speech table slot no Jak 2 code uses (15, 17, 18, 21, 23, 25, 26,
  29, 51): Jak 2's info for that type (channel, priority, spacing) with Jak 3's lines of the same
  meaning. A guard of the faction that spoke the channel's last line gets 1 less priority, so the
  lines alternate when both factions ask. The rest is stock (60 m range, priority by distance),
  so lines come as often as in stock. Guards are told by type name; other requests go stock.

| Jak 2 guard type | When | Jak 3 lines |
|---|---|---|
| 1 | patrol chatter | `guard-chatter` |
| 2, 5 | enemy out of sight, hunt given up | `guard-change-targets` |
| 3 | enemy found | `guard-go-hostile` |
| 4, 13 | searching, arrest | `guard-chatter-jak` |
| 6, 7, 8, 9 | battle, shooting | `guard-generic-battle` |
| 10 | enemy killed | `guard-battle-victory` |
| 11, 14 | hit, bumped | `guard-hit` |

Without Jak 3's files the step is skipped, and `BLUE_GUARD_JAK3_LINES` (the same test, made
when `crimson-blueguard-speech.gc` compiles) is `#f`: blue guards then ask for Jak 2's own guard
types, and the factions still alternate. An install compiles after `mod_models` ran; in a clone,
compile with `:force` after Jak 3's files come or go.

## 4. Getting it into the world

- **Code residency:** `crimson-blue-guard.gc` compiles to `crimson-blue-guard.o`, added next to
  `guard.o` in `goal_src/jak2/dgos/cwi.gd` (the always-resident common DGO that already carries
  `crimson-guard`'s own code).
- **Art residency:** `crimson-blue-guard-ag.go` was added next to every existing
  `crimson-guard-ag.go` entry (append-only, nothing removed) in the 10 level DGOs that carry it:
  `cas.gd`, `dg1.gd`, `fdb.gd`, `fea.gd`, `fob.gd`, `fra.gd`, `lwidea.gd`, `lwideb.gd`, `lwidec.gd`,
  `pae.gd`. This guarantees the blue variant's assets are loaded everywhere the stock guard's are,
  so it can never be picked for a spawn without its art being resident.
- **Ambient traffic spawning:** `traffic-manager.gc::traffic-object-spawn` is the single place
  where the traffic simulation turns a `(traffic-type crimson-guard-1)` / `crimson-guard-2` /
  `(traffic-type crimson-guard-0)` pick into a concrete process, via
  `(citizen-spawn arg0 crimson-guard arg1)` in stock. Both arms now ask
  `*mod-city-guard-spawn-blue-hook*` (declared in `traffic-h.gc`, wired in `mod-city-hooks.gc`)
  and spawn `crimson-blue-guard` instead of `crimson-guard` when it returns `#t`. The hook
  returns `#f` while `*mod-city-insurrection?*` is off, and otherwise picks the faction from
  Jak's district (§9.3). `*crimson-blue-guard-ratio*` (default `2`) is still defined, but nothing
  reads it any more. This is the **only** spawn-type touch point: the `traffic-type` enum and the
  `guard-type-info-array` weighting table are untouched — `crimson-blue-guard` is just an
  alternate concrete type for an existing spawn decision, so all traffic-engine bookkeeping (nav
  mesh, alert state, population counts) behaves identically whichever variant lands in that
  process slot. The other traffic-engine changes are City Insurrection hooks (§6, §9.3).
- `(declare-type crimson-blue-guard crimson-guard)` was added near the top of `traffic-manager.gc`
  so the reference above compiles independent of file ordering (same idiom as `crimson-guard`'s
  own forward declaration in `traffic-engine.gc`).

### 4.3 A second, easy-to-miss piece: the actual drawable geometry ("Circuit 2")

`build-actor` (Circuit 1, §3) only produces the skeleton/animations art-group. The actual triangles
+ textures the PC renderer draws (Circuit 2) come from a completely separate system: the
decompiler bakes them into `.fr3` files, looked up **by name** at runtime. See
`.agents/skills/custom-actors-levels/SKILL.md` (knowledge base) for the full mechanism.
`build-actor`'s own merc-ctrl output is a placeholder (`generate_dummy_merc_ctrl` in
`build_actor.cpp` literally reuses a hardcoded dummy mesh) — without Circuit 2, the guard spawns,
moves and makes sound normally, but is **invisible**.

The fix: a second copy of the same model, named after the placeholder merc-ctrl
(`<art-group-name>-lod0`, here `crimson-blue-guard-lod0.glb`), written by `mod_models` in
`custom_assets/jak2/models/common/`. The decompiler's `add_custom_model_to_level`
(`decompiler/level_extractor/extract_merc.cpp`) auto-scans that folder at `task extract` time — no
config needed — and bakes the model + all its textures into `GAME.fr3` (`common` → always
resident, regardless of level). This is a one-time step (or after any `.glb` model change); it
does **not** need to be repeated after ordinary `(mi)` GOAL-code iteration.

### 4.4 The armor's shine

`build-actor` gives every model the envmap tint of its dummy extra info, `0x8066a1ff`
(`gen_dummy_extra_info`, `goalc/build_actor/jak2/build_actor.cpp`): an orange (255, 161, 102) that
the renderer multiplies by the hour's light, so the blue guard's armor shone red.
`crimson-blue-guard-cool-envmap` sets the tint of each envmap effect of every level of detail to a
cool white (168, 180, 200) after `initialize-skeleton`: the guard's in
`crimson-blue-guard-wear-red-clips`, the pilot's in `vehicle-rider-method-32`. Smoke test V1's
`v1-blue-guard-armor` shot shows the white shine.

## 5. Faction behavior

`crimson-blue-guard` keeps `crimson-guard`'s collision, animations and movement, and differs from
it in one faction respect: it does not fight *for* the Crimson Guard side against Jak by default.
Its other differences — 8 HP, its own weapon roll and the ranged combat
states — are listed in §6 and §8. The faction overrides, in
`goal_src/jak2/levels/city/traffic/citizen/crimson-blue-guard.gc`, are:

- **`citizen-init!` override** — forces the "not targeting Jak" `focus collide-with` collide-spec
  unconditionally (crimson-guard's own version picks it based on the *shared*, city-wide
  `traffic-alert-flag target-jak` flag, which can't be used to keep just one variant passive). The
  guard keeps its `enemy` collide-as bit (so it's still a valid target for others), it just never
  opportunistically treats Jak as a target on its own.
- **`general-event-handler` override**:
  - `'hit`/`'hit-flinch`/`'hit-knocked`: differs from crimson-guard's own case in two ways — a
    hit from another blue guard or its projectile (`crimson-blue-guard-friendly-attacker?`) is
    ignored outright, and any other attacker, Jak included, is remembered as its target
    (`traffic-target-status handle` + focus) instead of calling `trigger-alert`, so
    the city-wide alarm never raises. It then falls through to
    `(method-of-type nav-enemy general-event-handler)`, the exact same call stock crimson-guard
    makes — so the actual flinch/knockback/get-up/hostile transition is stock.
  - `'panic`/`'clear-path`: identical to stock, except danger attributed to Jak (gunfire near the
    guard, not necessarily a direct hit — see `traffic-engine::update-danger-from-target`, which
    always stores Jak's handle as the source) never raises the alert either. Without this, firing a
    weapon near the guard would still sound the alarm even with the `'hit` fix above.
  - `'alert-begin` is turned into a deliberate no-op: stock crimson-guard's version targets whoever
    triggered the alert (almost always Jak) and goes hostile toward them — exactly the "attacks Jak
    during a general alert" behavior this variant must not have.
- **`crimson-blue-guard-attack-guards`** (plain `defun`, not a method, not called from anywhere
  automatically) — the one way to make this guard fight another guard on purpose. Finds the nearest
  other (non-blue) `crimson-guard` within ~60m via `find-nearest-enemy-guard` (`guard.gc`), which
  with `#f` only returns red guards (`type-type?` excludes `crimson-blue-guard`), so blue
  guards can't be made to target each other, then sets the target and calls `go-hostile` — same
  mechanism `'alert-begin`/`'hit` use. Call it from the REPL once you have a handle on the guard
  (e.g. `(define g (spawn-crimson-blue-guard-debug 0))`, then
  `(crimson-blue-guard-attack-guards (the-as crimson-blue-guard g))`).

None of these overrides modify `crimson-guard`/`guard.gc` itself (the City Insurrection changes to
`guard.gc` are listed in §6). **Caveat on the manual trigger:** it reuses
crimson-guard's own combat state machine (through this variant's `hostile`/`gun-shoot`/`close-attack`
overrides), which is generic about *what* the current
target is (it reads `(-> this focus handle)`/`traffic-target-status handle`, not a hardcoded
`*target*` check) — but stock `crimson-guard` never actually has occasion to point that machinery at
another guard, only at Jak, so this exact combination (guard vs. guard) has no native precedent to
verify against. Whether a red guard that gets shot back fights back is governed by `guard.gc`'s
`'hit` case, which this mod extends: a red guard hit by a blue guard targets it and goes hostile
without raising the alert ("Reciprocal retaliation", §9.3).

## 6. Engine Changes Made on This Branch

| File | Change | Why |
|---|---|---|
| `goalc/build_actor/jak2/build_actor.h` | `BuildActorParams2` gained `bool native_anim_header = false;` | carries the new opt-in flag |
| `goalc/build_actor/jak2/build_actor.cpp` | `run_build_actor` emits 2 extra null header slots when the flag is set | matches the native 4-slot art-group header so reskins can reuse original anim indices |
| `goalc/make/Tools.cpp` | `BuildActor2Tool::needs_run`/`::run` accept a 9th `:in` element, parsed into `native_anim_header`; max input count raised from 8 to 9 | plumbs the flag from the GOAL macro through to the tool |
| `goal_src/jak2/lib/project-lib.gp` | `build-actor` macro gained `&key (native-header #f)`, appended to the `:in` list | GOAL-side opt-in switch, defaults preserve all existing custom actors |
| `goal_src/jak2/levels/city/traffic/citizen/crimson-blue-guard.gc` (new) | `deftype`, `def-art-elt` x2, `defskelgroup`, `init-enemy!` override | the new entity itself |
| `goal_src/jak2/game.gp` | `(build-actor "crimson-blue-guard" ...)` + `(goal-src ...)` registration | builds the art-group, registers the new source file |
| `goal_src/jak2/dgos/cwi.gd` | `"crimson-blue-guard.o"` added next to `"guard.o"` | code residency |
| `goal_src/jak2/dgos/{cas,dg1,fdb,fea,fob,fra,lwidea,lwideb,lwidec,pae}.gd` | `"crimson-blue-guard-ag.go"` added next to each `"crimson-guard-ag.go"` | art residency, matching the stock guard's footprint exactly |
| `goal_src/jak2/levels/city/traffic/traffic-manager.gc` | `(declare-type crimson-blue-guard crimson-guard)`, `*crimson-blue-guard-ratio*` (default `2`, no longer read), `*mod-city-guard-spawn-blue-hook*` faction pick in the `crimson-guard-1`/`crimson-guard-2` and `crimson-guard-0` arms of `traffic-object-spawn`, `spawn-crimson-blue-guard-debug` REPL helper | mixes the blue variant into ambient city traffic, without touching the traffic-type enum or any weighting table; gives a one-liner to force-spawn one for testing |
| `custom_assets/jak2/models/models.jsonc` | the blue guard model made from the disc (rip of `FRA.DGO`, `images`, `recolor`); both `.glb` gitignored | no game file in the repository — see §1, §4.3 |
| `scripts/modding/mod_models.py` | a model's `images` (an image of the rip in place of another) and the recolor rule's `value` (brightness) | the blue guard's dark armor pieces and its blue's shade (master-dev candidate) |
| `goal_src/jak2/levels/city/traffic/citizen/crimson-blue-guard.gc` | `citizen-init!`, `general-event-handler` overrides + standalone `crimson-blue-guard-attack-guards` function | passivity toward Jak + manual guard-vs-guard trigger — see §5 |
| `goal_src/jak2/levels/city/traffic/citizen/crimson-blue-guard.gc` | no `crimson-guard-method-214`/`216`/`222` override (gun shot, line-of-sight probe, taser lightning) | both `.glb` copies keep the native 38-bone skeleton, so the inherited methods read the muzzle/beam origin from native joints 14/15 ("blast"/"dirblast") unchanged; the former method-214 override is gone (§9.4) |
| `goal_src/jak2/levels/city/traffic/citizen/crimson-blue-guard.gc` | `crimson-blue-guard-wear-red-clips`, `crimson-blue-guard-start-death`, `crimson-blue-guard-death-cloud`, `'effect-control` case of `general-event-handler` | the red guard's clips and stock death states; the `death-default` cloud made by hand, since its `death-timer` crashes the generic renderer on the dummy build-actor `merc-ctrl` (§3.3, §3.4) |
| `game/overlord/jak2/iso.cpp`, `iso.h`, `iso_api.cpp` | second VAG directory `VAGDIRM.AYB` / wads `VAGWADM.<language>`, loaded when present | Jak 3's voice lines (§3.5) |
| `goalc/make/Tools.cpp`, `Tools.h`, `MakeSystem.cpp`; `common/goos/Interpreter.cpp`, `.h` | `pack-jak3-vags` tool; GOOS `file-exists?` | packs Jak 3's lines at build, skipped without the copied files (§3.5) |
| `goal_src/jak2/engine/sound/speech.gc`, `pc/features/crimson-blueguard-speech.gc` (new, `game.gd`), `game.gp`, `custom_assets/jak2/models/models.jsonc` | speech request hook, blue copies of the guard speech types, the pack step, the disc copy | blue guards' Jak 3 lines, factions alternating (§3.5) |
| `custom_assets/jak2/models/models.jsonc`, `game.gp`, `dgos/{lwidea,lwideb,lwidec}.gd` | `hellcat-blue` and `crimson-bike-blue` made from the disc (rip of `LWIDEA.DGO`, recolor), built with `build-actor`, art next to the stock vehicles'; the `.glb` gitignored | the blue guard vehicles (§10) |
| `vehicle/car.gc`, `vehicle/bike.gc`, `vehicle/vehicle-guard.gc`, `engine/ai/traffic-h.gc` | `*mod-city-guard-vehicle-skeleton-hook*` in place of `initialize-skeleton`; the rider-type and icon hooks take the vehicle | a guard vehicle's color, pilot and minimap dot (§10); stock with the modes off |
| `traffic/traffic-engine.gc` | the guard activate hook also covers `guard-bike` and `hellcat` | Rebellion picks a vehicle by color (`mod-ins-vehicle-activate`, §9.3) |
| `citizen/crimson-blue-guard.gc` | `crimson-blue-guard-cool-envmap` | the blue guard's armor shine without the orange tint of build-actor's dummy envmap (§4.4) |
| `game/runtime.cpp` | a vectored exception handler printing a native crash's address, registers and GOAL return addresses (offsets to match against the log's `link finish` lines) | naming a crash's object files with no debugger (§9.4) |
| `goal_src/jak2/levels/city/traffic/traffic-engine-h.gc`, `traffic-engine.gc` | `TRAFFIC_INACTIVE_PER_TYPE` 40 (stock 20): `inactive-object-array` 840 handles, `add-reserved-process` cap, the per-type stride in `reset-and-init-from-manager` | room for the war's 40-guard pools (§9.4); no effect on stock traffic (want-counts of 15 at most) |
| `goal_src/jak2/engine/ai/traffic-h.gc` | `(define-extern *mod-city-peaceful?* symbol)` / `(define-extern *mod-city-insurrection?* symbol)` | forward declarations so engine code and the menu file can reference the flags regardless of compile order |
| `goal_src/jak2/levels/city/traffic/citizen/mod-city-hooks.gc` | `*mod-city-peaceful?*` / `*mod-city-insurrection?*` globals, both default `#f` | CWI-resident non-debug home for the flags. `*mod-city-insurrection?*` is the **master enable** for this branch. |
| `goal_src/jak2/pc/features/haven-city-rising-resistance-menu.gc` *(new)* | the mod's page of the Mods menu (§9): `mod-rising-resistance-set-mode` (the three exclusive modes), `mod-crimson-blueguard-insurrection-toggle-district`, `…-select-music`, the two flushes `mod-crimson-blueguard-insurrection-rebuild-guards` (`'kill-all` + `'spawn-all`) and `…-flush-guards` (light park, used by the war-zone picker), registered via `(mods-menu-register "Haven City: Rising Resistance" …)` | the mandatory Mods-menu toggle (L3 + SELECT, retail-safe popup menu) |
| `goal_src/jak2/dgos/game.gd` | `"haven-city-rising-resistance-menu.o"` after `"mods-menu.o"` | menu-file residency in GAME.CGO |
| `goal_src/jak2/engine/ai/traffic-h.gc` | the three mode flags (§1), `(declare-type crimson-blue-guard-reskin crimson-guard)` | flags that survive a city reload; the Blue guards mode's type for the pools |
| `goal_src/jak2/levels/city/traffic/traffic-manager.gc`, `vehicle/vehicle-rider.gc` | the guard pools build `crimson-blue-guard-reskin` while `*mod-city-blue-guards?*` is on; pilots take `skel-crimson-blue-guard-rider` | the Blue guards mode (§9.1) |
| `goal_src/jak2/levels/city/traffic/citizen/mod-city-peaceful.gc`, `mod-city-hooks.gc` | Peaceful city's hooks; the dispatcher that sends every `*mod-city-*-hook*` to the mode that is on, stock with all three off | Peaceful city (§9.2) next to Rebellion |
| `goal_src/jak2/levels/city/traffic/traffic-manager.gc` | `*mod-city-insurrection?*` gate added to: `traffic-want-counts` slots 18/19 (`(if *mod-city-insurrection?* 8 4)` / `… 8 3)`), and the `spawn-all` dark-guard roll's pool-0/2 extension | OFF ⇒ retail want-counts and retail dark-guard eligibility |
| `goal_src/jak2/levels/city/traffic/vehicle/vehicle-guard.gc` | `vehicle-method-134` and the `'alert-begin` case ask `mod-city-war-vehicle-spares?` before taking Jak as their foe | Rebellion's blue ships never hunt Jak (§9.3); `#f` with Rebellion off |
| `goal_src/jak2/levels/city/traffic/citizen/guard.gc` | `*mod-city-insurrection?*` gate added to every previously-ungated addition: the `'touched`/`'touch` melee case, the `'traffic-activate` intercept, `crimson-guard-method-214`'s grenade branch, the `dead` traffic-target drop, guard-type-2 ranged-fire eligibility, the 3→2/0 burst-count change, and both `event-self 'touched` cshape-init sets | OFF ⇒ every stock `crimson-guard` behaves byte-for-byte like retail |

**Native non-regression:** with `*mod-city-insurrection?*` `#f` (the shipped default) Haven City is
byte-for-byte stock Jak 2 — `mod-city-hooks.gc` installs `#f`-returning / stock-delegating hooks,
`mod-city-insurrection-update-traffic` no-ops until the flag is first set, no `crimson-blue-guard`
is ever constructed, and all the `guard.gc` war-zone tweaks above are gated. The only always-on
deltas are cosmetic/harmless: the `crimson-blue-guard` art-group logs in at city load (unused), a
`citizen` skips its look-at when the focus is `dead`/`inactive` (`citizen.gc`), a dormant
`blue-guard-frustum` entry is appended to `*minimap-class-list*` (`minimap.gc`, only
`crimson-blue-guard` references it), every `crimson-guard` carries a new `grenade-last-time` field
at the end of its type (reset in `citizen-init!`, read only by the gated grenade branch), and the
custom art-group link path in `joint.gc`/`level.gc` is inert. The C++
`build-actor`/`Tools.cpp` changes are opt-in (`native-header #f` default).

## 7. How to Test

1. `task build-release-game` (or `build-debug-game`) — only needed after a C++ change
   (`build_actor.cpp`/`Tools.cpp`); not needed for GOAL-only iteration.
2. `task modding-models -- --game jak2` (needs Jak 3's disc too, for the voices), then
   `task extract` — required once (or after `models.jsonc` changes) to make the model and bake
   Circuit 2, see §4.3.
   Check the log for `Adding custom model crimson-blue-guard-lod0 to common` and no
   `merc failed to find texture` for it.
3. `task repl`, then `(mi)` — must reach "Successfully built all N targets" with no
   `could not find a master slot to link` / `link-art` errors.
4. `task boot-game` (or `(r)` from the REPL), reach Haven City.
4b. **Enable the mod:** `L3 + SELECT ▸ Mods ▸ Haven City: Rising Resistance ▸ Rebellion`. OFF by default —
    verify first that with it OFF the city shows only red guards, retail traffic density, and
    normal guard combat (4-round rifle bursts, no grenade launchers). Then set the war zone in the
    `War zones` submenu (default: Industrial). Toggling re-rolls / purges the city traffic live
    — `Enable` destroys and rebuilds every pool, so blue guards must appear within a second or
    two **without reloading a save**. If they only show up after a reload, the rebuild is not
    running.
5. With the mod ON, walk into the Slums (every ambient guard spawns blue there), or at the REPL
   `(spawn-crimson-blue-guard-debug 0)` / `(...  1)` to force-spawn a baton/gun guard in front of you (it reuses an
   inactive blue guard from the traffic pools, so stand in the Slums or a war zone);
   confirm it's textured and plays the red guard's own clips (§3.3) with their footsteps.
6. **Passivity:** with no alert active, walk up to / bump a blue guard — it should not attack.
7. **No alarm on a general alert:** trigger a real city alert some other way (shoot a red guard,
   commit a crime). A nearby blue guard should stay passive toward Jak — it must not join the
   alert against him.
8. **Personal retaliation, no alarm:** hit/shoot a blue guard directly. It should react exactly
   like a red guard would (flinch/knockback/get-up animation, then fight back at normal range),
   but the city-wide alert (top-right alarm indicator) should **not** trigger from this.
9. **Death, collision, everything else:** kill a blue guard, get it hit by a vehicle, shocked
   (yellow hit), etc. It must look and behave like a red guard: same death clip, same purple cloud
   (§3.4). The smoke tests T2 and T3 check it (`haven-city-rebellion_tests.md`).
10. **Manual guard-vs-guard trigger:** `(define g (spawn-crimson-blue-guard-debug 0))` then
    `(crimson-blue-guard-attack-guards (the-as crimson-blue-guard g))` near a red guard — it should
    go hostile and fight. This combination has no native precedent (stock guards never fight each
    other), so pay attention to whether the approach/attack range looks normal.
11. Walk from the Slums into a loyalist district and confirm the blue guards are retired within a
    second or two, leaving only red and yellow guards.
12. Regression: boot a couple of other, untouched levels/cities and confirm no new spawn/link-art
    errors in `log/jak2.<ts>.log`.

## 8. Status

| Item | State |
|---|---|
| `build-actor :native-header #t` (C++ + GOAL macro) | ✅ done, compiled and boot-tested |
| Model made from the disc (`models.jsonc`) | ✅ done: joints, clips and primitives equal to the former committed model; smoke tests T2, T3 |
| `crimson-blue-guard` entity (`deftype`/`defskelgroup`/`init-enemy!`) | ✅ done, compiled and boot-tested |
| DGO residency (code + art, 11 files) | ✅ done |
| Ambient traffic mixing | ✅ done, boot-tested |
| Circuit 2 (`models/common` + `task extract`) | ✅ done — guard renders fully textured |
| Passivity toward Jak + personal retaliation, no alarm | ✅ done, verified in-game |
| `crimson-blue-guard-attack-guards` manual trigger | ✅ done, verified in-game |
| Red guard clips and death (§3.3, §3.4) | ✅ done, smoke tests T2 and T3 |
| Blue guards mode (every guard blue, red behavior, grenade launcher, blue pilots) | ✅ done, smoke test B1 |
| Peaceful city patrol squads (2-3 members, formation navigation, adaptive speed, leader promotion) | ✅ done, smoke test P1 |
| Peaceful city all blue, no alert; every mode change ends an alert | ✅ done, smoke test P3 |
| Rebellion's blue ships never hunt Jak; red ships take blue guards, blue ships red and yellow ones | ✅ done, smoke test W2 |
| Blue Hellcat: the stock model repainted, every red part blue | ✅ done, smoke test H2 |
| Squad mutual defense & Faction friendly-fire immunity | ✅ done: blue members and projectiles are immune to friendly fire; a squad defends a member (Peaceful city) |
| Squad weapon loadout diversity | ✅ done (Peaceful city) |
| Faithful Crimson Guard combat AI | ✅ done, verified in-game: standoff distance (~6.5m–9m), reactive laser bursts/parabolic grenades as soon as LOS is acquired (up to 50m), evasive sideways rolls, emergency-only close attack (< 2.5m) followed by evasive recovery roll |
| "Mods" menu entry (L3 + SELECT ▸ `Mods ▸ Haven City: Rising Resistance`: `Blue guards`, `Peaceful city`, `Rebellion` + `War zones` + `War music`) | ✅ done; each mode rebuilds the city traffic and each war-zone pick flushes the city guards, so the new rules apply immediately |
| City Insurrection — nickname-based district zoning (`city-level-name-at-pos` → `city-district-of-level`) | ✅ done: Slums (`ctysluma/b/c`) = blue unless toggled into the war zone, the selected war-zone districts = conflict, everything else = red — verified level names, no hardcoded coordinates; probes only the traffic-engine's linked `level-data-array` grids (never a raw `*level*` bsp pointer — that crashed on the `ctyport→ctyinda` transition) |
| City Insurrection — **configurable war zone** (`*mod-city-conflict-mask*`) | ✅ done: `L3 + SELECT ▸ Mods ▸ Haven City: Rising Resistance ▸ War zones` toggles any mix of Slums, Water Slums, Industrial (default), Port, Bazaars, Gardens, Main Town, Stadium and Palace, or All City; changing it re-zones and flushes the guards live |
| City Insurrection — strict per-zone spawning (single-faction pools, faction by district) | ✅ done: `traffic-object-spawn` picks blue in the Slums, red in Loyalist districts, half and half in the war zone (`*mod-city-war-blue-percent*` 50); a district change is reconciled incrementally (`mod-city-guard-pool-reconcile`, ≤2 wrong-faction retirements per pool per frame) so the pool is always the right faction — no filtering, no wasted slots |
| City Insurrection — war zone: dense guard battle, a few fleeing civilians, guard vehicles of both colors | ✅ done (smoke test V1): `want-count` for metalheads (8–10) and civilian vehicles (11–17) forced to 0 in the war zone, citizens 0–2 to `*mod-city-war-citizen-count*` 2 and fat citizens to 0, guard bikes and Hellcats to `*mod-city-war-vehicle-count*` 5, `want-count` and `target-count` both (drained by `kill-excess-once` + natural despawn); **two** guard pools — stock `crimson-guard-1` (`*mod-city-war-pool6-count*` 40) + the secondary `crimson-guard-0` (`*mod-city-war-pool4-count*` 40) — `inv-density-factor` 1.25 → 80 guards (about 40 fighting at once), half blue; a pool's pooled slots raised from 20 to 40 (`TRAFFIC_INACTIVE_PER_TYPE`, §9.4); all restored on zone/mode change |
| City Insurrection — Loyalist district police density | ✅ the stock `crimson-guard-1` pool is left **byte-for-byte vanilla** in Loyalist districts (base `want-count`, alert-scaled `target-count`) |
| City Insurrection — autonomous inter-faction combat (`crimson-guard-insurrection-scan`) | ✅ done: red hunts blue / blue hunts red within **~150 m** (was 40 m) from `active` **and** `search`, full weapon AI, zero effect on Jak's wanted level; `find-nearest-enemy-guard` scans both trackers (the decomp's `citizen`/`vehicle` tracker aliases are swapped — guards are in `vehicle-tracker-array`) |
| City Insurrection — alert-free zones (`increase-alert-level` choke + `set-alert-level 0`) | ✅ done: no alert can start or persist in the Slums **or** the war zone, from any source — hitting a red guard in the war zone raises nothing; only loyalist districts run the wanted system |

## 9. "Mods" Menu Entry & Features

The retail-safe "Mods" popup menu (**L3 + SELECT**, in a normal launcher boot too — see
[`mods_menu.md`](../guides/mods_menu.md)) has one entry for this mod, **Haven City: Rising
Resistance** (`goal_src/jak2/pc/features/haven-city-rising-resistance-menu.gc`):

| Entry | Does |
|---|---|
| Blue guards | Blue guards mode on or off (§9.1) |
| Peaceful city | Peaceful city mode on or off (§9.2) |
| Rebellion > Enabled | Rebellion (City Insurrection) on or off (§9.3) |
| Rebellion > War zones | Rebellion's war districts: All City, Slums, Water Slums, Industrial (default), Port, Bazaars, Gardens, Main Town, Stadium, Palace |
| Rebellion > War music | Rebellion's fight music: danger9 (default), danger1, battle, danger10, danger11, danger3, none |

War zones and War music are Rebellion's alone: they sit in its page, greyed while it is off.

`mod-rising-resistance-set-mode` switches a mode: the chosen flag on, the two others off (leaving
Rebellion stops its war music: `mod-city-war-music-stop` removes the `music` and `music-volume`
settings from `*traffic-manager*` by name, since `remove-setting!` removes only the calling
process's and the menu runs in its own), then `'kill-all` + `'spawn-all` on the traffic manager rebuilds every
pool, plus the war zone's purge when Jak stands in one. The guards change within a second or two,
without a reload. Every switch, all off included, also ends an alert raised before, so no mode
inherits another's hunt (`mod-pea-alert-reset`, `mod-city-peaceful.gc`: the alert level set to 0,
and the traffic engine's next `update-alert-state` runs the stock end of alert: alarm and wanted
flash off, `'alert-end` to the guards and guard vehicles). With the three modes off, Haven City is
stock Jak 2.

### 9.1 Blue guards
Every ambient guard on foot spawns as `crimson-blue-guard-reskin` (`crimson-blue-guard.gc`), a
`crimson-guard` with the blue guard's mesh and nothing else of the blue faction: it reacts to
crimes, joins the city alert, chases and arrests Jak and changes weapons with the alert, as a red
guard does. It plays the red guard's clips and dies with its cloud (§3.3, §3.4: the same two
functions as the blue guard). One in three rolls a grenade launcher (`grenade-launcher?`, its own
`crimson-guard-method-214`: a `vehicle-grenade` every 2 s at most instead of the rifle's bolts).
Guard bikes and Hellcats are blue (§10) with blue pilots (`vehicle-rider-method-32` picks
`skel-crimson-blue-guard-rider`), and guards and guard vehicles show blue on the minimap (the blue
view cone, `mod-city-guard-vehicle-icon`). `traffic-manager.gc`'s two guard pools build the
reskin first while the flag is on.

### 9.2 Peaceful city
In `mod-city-peaceful.gc`, through the `*mod-city-*-hook*` layer (`mod-city-hooks.gc`). Every
guard of the two guard pools is a `crimson-blue-guard` (`mod-city-guard-spawn-blue?`): no red or
yellow guard walks the city, so none can raise an alert that would turn the others on Jak. No
alert rises either: `mod-city-ins-alert-blocked?` (`*mod-city-alert-blocked-hook*`) blocks
`increase-alert-level`, the one path of crimes, Dark Jak and stolen cars; a mission's own
`set-alert-level` still works. Guard bike and Hellcat want-counts are 8 and 8 (stock 4 and 3). When
on:
- **Ambient Patrol Squads:** blue guards spawn in tight 2-to-3 member squads walking Haven City in
  formation (wingmen offset relative to the leader's rotation quaternion). Followers dynamically
  accelerate (up to 1.5×) or slow down (0.85×) to keep rank, and automatically promote follower 1
  to squad leader if the leader dies.
- **Weapon Diversity:** every 3-man squad features exactly one Taser guard (`guard-type 0`), one
  Rifle guard (`guard-type 1`), and one Grenade Launcher guard (`guard-type 2`). Every 2-man squad
  has two distinct weapons.
- **Mutual Defense:** if any squad member is attacked by Jak or another enemy, the entire squad
  retaliates together in self-defense, without triggering the city-wide alarm or calling red guards.
- **Friendly-Fire Immunity:** projectiles and attacks originating from blue guards are filtered out
  within the faction, preventing infighting or fratricidal aggro.
- **Faithful Combat AI:** ranged guards maintain standoff engagement distance, fire bursts or
  grenades upon acquiring LOS (up to 50m), and execute evasive sideways rolls (`roll-left` /
  `roll-right`). Melee rifle-butts are strictly an emergency counter (< 2.5m) immediately followed
  by an evasive roll to get back into a firing stance.

### 9.3 Rebellion (City Insurrection)
Haven City becomes a three-front territorial civil war. Districts are classified by the **loaded
city-level name** that owns a position — `city-level-name-at-pos` → `city-district-of-level` →
`city-zone-from-level-name` in
[`mod-city-insurrection.gc`](../../../goal_src/jak2/levels/city/traffic/citizen/mod-city-insurrection.gc) — using
only verified level names (`level-info.gc`), never hardcoded map coordinates:

> [!WARNING]
> ### ⚠️ Work in Progress — Stability Notice
> City Insurrection is currently under **active development**. While fully playable, players and testers may encounter **occasional unexpected game crashes** (e.g. `exit status 5` / process allocation limits) due to the high density of concurrent combatants, process slot exhaustion or heap memory fatigue under sustained heavy battle, or level streaming crossfades.
> Detailed health telemetry is periodically printed to the console terminal to help monitor heap memory and active process slots.

| Zone | City levels | Rule |
|---|---|---|
| **Blue — Slums (Rebel Stronghold)** | `ctysluma`, `ctyslumb`, `ctyslumc` | 100% lone blue guards, random weapons; alert-free safe haven |
| **Red — Loyalist (Baron's districts)** | every district that is *not* the Slums or the selected war zone | 100% stock red/yellow Crimson Guards, **fully vanilla** density & policing toward Jak |
| **Conflict — War Zone** | the districts toggled in `L3 + SELECT ▸ Mods ▸ Haven City: Rising Resistance ▸ War zones` — **Industrial (`ctyinda/b`) by default**, or any mix of Slums / Water Slums / Port / Bazaars / Gardens / Main Town / Stadium / Palace, or All City | **80 guards** (`*mod-city-war-pool6-count*` 40 + `*mod-city-war-pool4-count*` 40), half red, half blue (`*mod-city-war-blue-percent*` 50), a few civilians who run from the guards, guard bikes and Hellcats of both colors, no metalheads, no other vehicles; the two factions fight each other on sight; alert-free |

When toggled on in the Mods menu:
- **Configurable war zone** (`*mod-city-conflict-mask*`): the `War zones` sub-menu
  toggles districts in a bitmask — All City, Slums, Water Slums, Industrial (default), Port, Bazaars,
  Gardens, Main Town, Stadium and Palace — so several can be at war at once. Changing it
  re-zones the city and re-rolls the guards. The Slums are the blue haven unless they are toggled
  into the war zone.
- **Strict territorial spawning — single-faction pools, faction chosen by district**
  (`mod-ins-guard-spawn-blue?` + `mod-city-insurrection-shape-guard-pools`):
  `traffic-object-spawn` picks the concrete process type per spawn from the district Jak is in —
  `crimson-blue-guard` in the Slums, the stock red `crimson-guard` in Loyalist districts, half and half in the
  war zone. A district change is reconciled **incrementally** — `mod-city-guard-pool-reconcile`
  retires up to 2 wrong-faction guards per pool per frame while `spawn-all` refills with the new
  faction, so the street crossfades over ~1-2 s and a red guard never ends up patrolling the Slums
  (nor a blue guard a Loyalist district).
- **War-Zone Guard Density (80 guards)** (`mod-city-insurrection-shape-guard-pools`):
  Two guard pools are mobilized: Pool 6 (`crimson-guard-1`, `*mod-city-war-pool6-count*` 40) and
  Pool 4 (`crimson-guard-0`, `*mod-city-war-pool4-count*` 40). Pool 7 (`crimson-guard-2`) can never
  spawn and is left off (§9.4). With `inv-density-factor` set to `1.25` (`*mod-city-war-density*`,
  4x denser spacing than retail) and continuous `fast-spawn #t`, about 40 of the 80 fight at once
  (40 at most in smoke test T4).
- **Faction balance (half and half)** (`mod-city-war-blue-next?`): each war-zone guard spawn
  (`mod-ins-guard-activate`, `mod-ins-guard-spawn-blue?`) takes the side that is short of
  `*mod-city-war-blue-percent*` (50) among the live guards, and a coin weighted by it on a tie.
- **Arsenal Overhaul & Melee Minimization:**
  - **0% Tasers:** Taser/baton guards are completely disabled.
  - **Grenade Launchers for Red & Yellow Guards:** Red and yellow guards are equipped with high-explosive
    grenade launchers (`vehicle-grenade`) featuring parabolic ballistic trajectories alongside standard pulse rifles.
  - **Melee Minimization:** Rifle-butt melee swings are suppressed, the vanilla 10-meter shooting lockout
    is eliminated (point-blank fire allowed), and guards maintain tactical standoff distances in flanking arcs (~6.5m for rifle, ~9m for grenade launcher).
- **Periodic Health Telemetry Logs:**
  Console terminal prints heap memory, alive/free process slots, combatant counts, and pool states every 5 seconds:
  `[INS-METRICS] Heap: ... | Slots: ... | Combatants (act/tot): ... | P4(...) P6(...) P7(...) | Zone: conflict`
- **Crash fixed — district transitions are incremental** ([commit 1](../../../goal_src/jak2/levels/city/traffic/citizen/mod-city-insurrection.gc)):
  an earlier version force-deactivated every civilian + vehicle + hard-killed all three guard
  pools + fast-spawned on the frame Jak crossed a border — that coincides with the outgoing city
  level's teardown and hard-crashed the game (`exit status 5`, log ending at
  `kill #<level active ctysluma>`). Now a Slums ↔ loyalist crossover is spread over ~1-2 s at a
  few process ops per frame (`mod-city-guard-pool-reconcile`). Entering or leaving a war zone
  still runs a one-frame purge: `mod-city-flush-conflict-traffic` on the way in, pools 4 and 7
  killed on the way out.
- **Autonomous inter-faction warfare** (`crimson-guard-insurrection-scan` in `mod-city-insurrection.gc`): in the
  war zone every guard scans for the nearest **opposing-faction** guard within **~150 m** (the faction is derived
  from `this`, so one helper covers both red and blue). On acquisition it targets the foe directly
  and goes hostile — laser bursts, parabolic grenades — and **never touches Jak's
  wanted level**. A red guard takes Jak instead when he is nearer than any blue guard, within
  60 m (`*mod-city-war-jak-range*`) and in its line of sight (`mod-city-war-jak-foe`:
  `traffic-los-clear?` from 2 m above the guard); the stock hostile state then shoots him as soon
  as `traffic-engine-method-49` sees him, with the alert still at 0. A blue guard never does.
  Smoke test W4: in 60 s of war, red guards on Jak in 66 samples and firing in 51, on blue
  guards in 777, blue guards on Jak 0; a red guard 7 m from Jak, the nearest blue guard 54 m
  away, took him and hit him. The hook runs from both `active` and `search`, so a guard that loses a foe
  re-acquires the next nearest one or drops back to patrol instead of idling.
  `find-nearest-enemy-guard` scans **both** of the traffic engine's trackers — the decomp aliases
  `citizen-tracker-array` / `vehicle-tracker-array` onto the two `tracker-array` slots *backwards*
  (guards live in the one called `vehicle-tracker-array`).
- **Reciprocal retaliation:** a red guard hit (melee *or* projectile — `incoming attacker-handle`
  resolves a bolt/grenade back to the firing guard via the process parent chain) by a blue guard
  targets and returns fire on that blue guard directly, no city alarm, no siren. The blue guard
  side already had this.
- **Alert-free zones (Slums *and* war zone):**
  - `increase-alert-level` (`traffic-engine.gc`) is short-circuited whenever Jak is in the blue
    zone **or** the war zone — the **single choke point** for the alert rising, so it blocks the
    menu event, the direct `citizen::trigger-alert` path *and* kill-count escalation. Hitting a
    red guard in the war zone raises nothing. Only loyalist districts run the wanted system.
  - `mod-city-insurrection-update-traffic` additionally snaps `set-alert-level` to `0` on every
    frame Jak is in either zone, so any alert he *carried in* drops instantly.
  - Loyalist gunships (`guard-bike` 18, `hellcat` 19) are kept out of the Slums (`want-count` 0).
    Hitting a blue guard still triggers only that guard's personal self-defense.
- **Guard vehicles and fleeing civilians in the war zone** (`mod-city-war-scan`, every 0.5 s from
  `mod-city-insurrection-update-traffic`): guard bikes and Hellcats come blue and red in turn
  (`mod-ins-vehicle-activate`). A vehicle with no live foe, neither chasing nor driven by Jak,
  takes the nearest guard of the other side within 100 m (`*mod-city-war-vehicle-range*`) as its
  pursuit target and raises its alert flag, so the stock pursuit runs: in range (45 m) it stops
  and fires guard bolts. A red vehicle takes a blue guard, a blue one a red or yellow guard
  (`find-nearest-enemy-guard`: any `crimson-guard` that is not a `crimson-blue-guard`), and a red
  one takes Jak instead under the same rule as a red guard (`mod-city-war-jak-foe`); in W4's
  60 s of war no red ship did (`red-on-jak 0`): open point. A vehicle
  idling in `active` with a live guard as its foe starts its pursuit at the scan
  (`vehicle-method-108`): the stock `active` state begins one only on a frame its sight check
  runs (1 in 16) and clears the alert flag the next frame when Jak is over 100 m away, so most
  red Hellcats, far from Jak, kept a foe in range without ever going after it (smoke test W3:
  19 of 29 red Hellcat samples idle with a foe, before the fix). With its foe down and none in range it gets `'end-pursuit`. A citizen
  within 40 m of a guard (`*mod-city-war-panic-range*`) gets `'panic` with a sphere at that guard
  and runs away. A vehicle's side is its art group (`mod-city-faction-blue?`). Up to
  `*mod-city-war-vehicle-count*` (5) of each type fly at once: the war zone sets the guard bike's and
  the Hellcat's `target-count` as well as their `want-count`, because the stock alert-0 row of
  `*alert-level-settings*` caps both at 1 and `update-alert-state` rewrites them every frame before
  `*mod-city-traffic-update-hook*` runs. Smoke test W1: 5 blue and 5 red vehicles out, up to 4 of
  them shooting a guard of the other side on foot at once.
- **A stolen vehicle's pilot falls out in his color** (`*mod-city-knocked-off-faction*`,
  `traffic-h.gc`): Jak taking a guard vehicle sends its pilot `'knocked-off`
  (`target-pilot.gc`), whose handler (`vehicle-rider.gc` for a red pilot, `crimson-blue-guard.gc`
  for a blue one) sends `'activate-object` for a guard on foot (behavior 11:
  `knocked-off-vehicle`, then `throw-off-vehicle`). The handler sets the global to `'red` or
  `'blue` around that call, and `mod-ins-guard-activate` then takes an inactive guard of that
  color instead of the war's balance pick, which turned a blue pilot red in the war zone (smoke
  test V3). With no inactive guard of the pool left, nothing falls out, as in the stock game.
- **The war fills at once** (`mod-city-war-repopulate`): `mod-city-flush-conflict-traffic`
  parks every guard as Jak enters a war zone or a district is switched into the war, and the
  traffic engine fills a cell only as it comes into view (`handle-new-vis-cell`) or from the
  edge of the area in view, one object a frame. A district seen whole from where Jak stands, the
  palace above all, stayed nearly empty: 1 blue and 1 red guard out of 80 after 30 s (smoke test
  W6). The flush now asks the next update to run `handle-new-vis-cell` on every cell already in
  view, its previous flags cleared for the call and put back: 7 blue and 1 red guard around Jak
  8 s after the palace was switched on in place. The Gardens get 1 blue guard and no red one,
  the stock Gardens holding almost no guard.
- **Blue ships spare Jak** (`mod-city-war-vehicle-spares?`, called from `vehicle-guard.gc`): a
  guard vehicle takes Jak as its foe from two places, `vehicle-method-134` (Jak hits or rams it)
  and its `'alert-begin` event (the city alert at 2 or more, sent by `send-alert-events`). Under
  Rebellion a blue vehicle refuses both, in every district, and the war scan makes a blue vehicle
  that still chases Jak drop him. Red vehicles keep the stock behavior.
- **Red turrets against blue ships** (`mod-city-turret-foe`, `mod-city-turret-foe?`,
  `mod-city-turret-foe-down?`, hooked in `ctywide-obs.gc`): in Rebellion the city's anti-air turrets
  (`cty-guard-turret`) rise for the nearest blue guard bike or Hellcat within 100 m
  (`*mod-city-turret-range*`), not dead and not driven by Jak, whatever the alert or the story's
  state of the turrets, and keep firing until it dies or flies 120 m away. The power station mission
  keeps its own use of them. A turret is born only while the city's visibility from the camera
  includes it, and the Industrial section has one (`cty-guard-turret-3`, 134 m from
  `ctyinda-start`). Smoke test W1: with Jak 12 m from it, it rose for a blue vehicle in 14 of 24
  samples over 2 minutes.
- **Live mode / config switching** (`haven-city-rising-resistance-menu.gc`), in two strengths:
  - a mode switch runs `mod-crimson-blueguard-insurrection-rebuild-guards`: a full `'kill-all` + `'spawn-all` on the traffic
    manager. This is the only thing that works, because the traffic engine allocates each
    pool's processes once at city load and then parks and reuses them — a `crimson-guard` that
    already exists keeps its GOAL type forever, so merely parking the pools handed the same
    red guards back and the mod appeared to do nothing until you reloaded a save. Destroying
    and rebuilding is what re-runs `*mod-city-guard-spawn-blue-hook*`. Guard vehicles and
    their riders come along for free. Standing in a war zone, the rebuild is followed by
    `mod-city-flush-conflict-traffic` to purge the non-combatants `'spawn-all` just recreated.
  - The `War zones` picker keeps the lighter `mod-crimson-blueguard-insurrection-flush-guards`: it
    only parks the three crimson-guard pools (4, 6, 7) and the guard vehicles (18, 19), or runs
    `mod-city-flush-conflict-traffic` when Jak stands in a war zone. The pooled processes
    already have the right types there, and district changes are handled incrementally by
    `mod-city-insurrection-update-traffic` — a full rebuild has no business fighting that.
- **Crash fixed (`ctyport → ctyinda` transition):** `city-level-name-at-pos` used to probe
  `sphere-in-grid?` on every loaded level's raw `(-> lev bsp city-level-info)` pointer. During a
  level transition an outgoing city level's `-vis` heap is freed while the traffic manager keeps
  running, so that probe walked freed memory → hard crash with no GOAL error. It now only probes
  the ≤2 grids the traffic engine has linked in `level-data-array` (the same set `update-traffic`
  uses) and recovers the level name by pointer identity.

### 9.4 War-zone load budget (and the crash it used to cause)

Entering a war zone killed the runtime within a couple of seconds. The logs in `log/` pin it
precisely: across every session there, `Zone: conflict` was only ever reached in the two runs that
died, and both stop mid-frame right after `Load music danger9` with no GOAL-level error — one of
them having first printed `Turns = 1150917018!!!` from `sprite-distort.gc`, i.e. the distort-sprite
renderer reading a float where an integer turn count belongs. That is corrupted data reaching the
sprite DMA path, not a `#f` dereference. Memory was not the constraint either (`Heap: 733/6160 KB`,
`Slots: 319/3072`). What the zone asked for per frame was:

| Knob | Was | Now | Where |
|---|---|---|---|
| Guards mobilized | 20+20+20 (really 40 — see pool 7 below) | `*mod-city-war-pool6-count*` 40 + `*mod-city-war-pool4-count*` 40 | `mod-city-insurrection.gc` |
| `inv-density-factor` | 0.1 (50x retail) | `*mod-city-war-density*` 1.25 (the engine's own dense preset) | `mod-city-insurrection.gc` |
| Red-guard re-arm | 0.2-0.5 s | 0.4-1.0 s | `guard.gc` `hostile:trans` |
| Blue-guard re-arm | flat 0.2 s, same value for every guard | 0.4-1.0 s, randomized | `crimson-blue-guard.gc` |
| Grenade launchers | 1 guard in 2 | 1 in 3, via `mod-city-roll-war-weapon` | `mod-city-insurrection.gc` |
| Grenade cooldown | **none** | 2 s per guard | `guard.gc` `crimson-guard-method-214` |

Together that is roughly an order of magnitude fewer projectiles, explosions and distortion sprites
in flight. The three count/density knobs are plain `define`s, so they can be raised from the REPL
— `(set! *mod-city-war-pool6-count* 16)`, then leave the district and come back — to find this
machine's ceiling.

**The head count, measured.** A traffic type keeps at most 20 pooled (inactive) processes in
stock (`add-reserved-process`, `traffic-engine.gc`); a guard deactivated past that number stays
alive outside its pool, so a pool above 20 needs more slots: `TRAFFIC_INACTIVE_PER_TYPE` (40,
`traffic-engine-h.gc`) sizes `inactive-object-array` (21 types x 40) and the cap. Stock want-counts
are 15 at most, so stock traffic never reaches the new slots. The guard tracker also bounds a war:
126 active objects and an int8 count of pooled ones (127) shared with the citizens' pools (45 at
most), so 40 + 40 is the ceiling without widening that count. At 40 + 40 about 40 guards fight at
once around Jak: the spawn spacing, not the pools, sets that number.

**The war-start crash, found and fixed.** War zones used to crash the game, mostly as a war
started, sometimes a minute in, more often with more guards. A native crash report in `gk`
(`game/runtime.cpp`: on an access violation or illegal instruction it prints the faulting address
and the stack's GOAL return addresses as offsets, which the log's `link finish` lines map to object
files) showed the chain: a guard's `search` or `active` trans, the war scan
(`crimson-guard-insurrection-scan`), `go-hostile`, the `hostile` trans, back to `search`, the scan
again, all in one frame. `go` from a trans runs the new state's trans at once, and `hostile` sends
a guard whose foe is another guard back to `search` right away (its visibility flags are Jak's),
so the two states recursed until the GOAL stack overflowed (the stack pointer 28 KB below a
shallow crash's) and corrupted memory; the game then died in a guard's collide-hash query or in a
later `deactivate`. The scan now engages at most once per guard per frame (it skips a guard whose
state changed this frame: every state it reaches sets `state-time`), and counts the foe as seen
(`last-time-see-target`). The stress scenario that switches the war on and off 10 times (T6)
crashed at the 1st, 2nd, 1st and 7th start in 4 runs before the fix, and passed 10 of 10 starts
at 60 and at 80 guards after it; a 4-minute war at 80 ran clean. The earlier "80 guards crash"
runs were this recursion, not the head count.

**The grenade launcher is now one implementation.** `crimson-blue-guard` used to carry its own
`crimson-guard-method-214` override that was a verbatim copy of the parent's grenade branch minus
the `*mod-city-insurrection?*` gate and minus any cooldown, so every blue guard threw a grenade on
every shot. It reads native joint 14 (`"blast"`) exactly like the parent, so it bought nothing: it
is gone, and blue guards inherit `guard.gc`'s method-214. That one is rate-limited exactly like the
sibling branches' launcher (`jak2/features/crimson-blueguard/{peaceful,crimson-redguard-behavior}`,
where it lives on `crimson-blue-guard` behind a `grenade-launcher?` flag): same 8192 tilt, same
184320 gravity, same 4 s timeout, same lobbed-throw fallback when
`traj3d-calc-initial-velocity-using-tilt` finds no solution, and the same 2-second cooldown during
which the shoot animation still plays but nothing leaves the muzzle. The cooldown timestamp lives
in a new `grenade-last-time` field appended to the **end** of `crimson-guard`, so every retail
field keeps its offset.

**Pool 7 never worked.** `crimson-guard-2` (traffic-type 7) looks available — it has a tracker and
a `traffic-object-spawn` arm — but `lwide-activate` leaves its `level` `#f` for both `lwidea` and
`lwideb`, and `spawn-all` only arms `trtflags-3`, which spawning requires, for a type whose level is
currently active. The metrics confirmed it: `P7(0/0)` in a war zone asking for 20. It is no longer
mobilized, and the docstring no longer claims 60 combatants. Giving it a level in `lwide-activate`
is the way to actually use it, if the budget above ever allows a third pool.

> Not verified in-game yet: these are the fixes for every over-budget knob and every real defect
> found by inspection, but the crash itself has not been reproduced since. If a war zone still
> dies, halve `*mod-city-war-pool6-count*` / `*mod-city-war-pool4-count*` first — that isolates
> "too much of everything" from a specific bad actor in two runs.

## 10. Blue guard vehicles

The guard bike and the Hellcat have blue copies, made from the player's disc like the blue guard:
`models.jsonc` rips `LWIDEA.DGO` and recolors the red of `hellcat-lod0.glb` (10 textures: the
hull, wings, jets, stripes, dashboard, gauge and windshield frame) and `crimson-bike-lod0.glb`
(3 textures) to blue (hues -25 to 25 rotated 216 degrees, brightness 0.88), and keeps their intact
primitives only (`"prims"`): the Hellcat's 46-88 of 89, the bike's 11-21 of 22. A rip holds every
damage state of each section (intact, dented, broken) on top of each other; the stock art shows
one by its segment table (`setup-masks`, `damage-seg-array` in `car.gc` and `bike.gc`), and a
build-actor model has none, so the blue vehicles drew all three at once and looked like layered
textures. The blue Hellcat keeps the stock bind poses of its 6 joints, and none of its images
keeps a red pixel (hue within 25 degrees of red, saturation 0.35 or more). A damaged blue vehicle
keeps its intact look: it neither dents nor breaks. `game.gp` builds
them with `build-actor` (`hellcat-blue-ag.go`, `crimson-bike-blue-ag.go`), stored next to the stock
art in `lwidea`, `lwideb` and `lwidec`. The repository holds no vehicle file.

- **The color.** The traffic builds its vehicles at city load and at each mode switch (the menu's
  `'kill-all` + `'spawn-all`), and a pooled vehicle keeps the skeleton it was built with. `car.gc`
  and `bike.gc` ask `*mod-city-guard-vehicle-skeleton-hook*` (`mod-city-guard-vehicle-skeleton`):
  blue in Blue guards and Peaceful, blue and red in turn in Rebellion, stock with the modes off.
- **The model.** `mod-city-vehicle-skeleton` (`crimson-blue-guard.gc`) builds a blue one with
  `skel-hellcat-blue` or `skel-guard-bike-blue`. A build-actor model has one level of detail, so
  lods 1 and 2 point at lod 0's mesh (`vehicle-guard` swaps lod 2 when it flies), and the shadow
  is the stock art group's (slot 4).
- **Its collision.** Jak's attacks reach a Hellcat only through its collision mesh: the mesh prim
  (mesh 0) is the one prim that collides with Jak and his attacks, its spheres collide with other
  vehicles only. `initialize-skeleton` finds the meshes in the joint geometry's
  `'collide-mesh-group` lump, which a build-actor model lacks: the blue Hellcat's mesh prim had no
  mesh, the log printed `ERROR: Failed to find collision meshes`, and Jak's blows and Dark Jak's
  bomb went through it. `mod-city-vehicle-skeleton` runs `find-collision-meshes` again with the
  stock art group's joint geometry in place (its skeleton's `jgeo` slot), then puts the blue one
  back. The error line still prints once per blue Hellcat built, from the first lookup. The guard
  bike has no mesh prim.
- **Its side.** `mod-city-vehicle-blue?` reads the art group's name. The pilot
  (`mod-city-guard-rider-type`: a `crimson-blue-guard-rider`, or the stock rider in its blue model
  in Blue guards), the minimap dot (`mod-city-guard-vehicle-icon`) and Rebellion's faction tests
  (`mod-city-faction-blue?`) all follow it.

Smoke test V2: two blue vehicles and no red one in Blue guards and Peaceful, one red and no blue
with the modes off. Smoke test H1: the blue Hellcat's mesh prim has its mesh, and a probe
against vehicle meshes hits it, as it hits a red one. Smoke test H2: a stock and a blue Hellcat
parked side by side (`vehicle-spawn`, behavior 0, the Blue guards flag set for the blue one's
build alone) have equal joints, shadow and bounds, and the same outline in pictures taken from the
same place. Smoke test H3: the same for the Hellcat and the guard bike up close, after the
`"prims"` cut: one clean hull each, the red one's shape (the blue Hellcat's mesh 43 primitives
and 2172 triangles, the bike's 11 and 878).

![A stock red Hellcat and a blue one, each seen up close from the same place](../../img/mod/hellcats-red-blue.jpg)

![A stock red guard bike and a blue one, each seen up close from the same place](../../img/mod/bikes-red-blue.jpg)

---
*(AI-assisted)*

