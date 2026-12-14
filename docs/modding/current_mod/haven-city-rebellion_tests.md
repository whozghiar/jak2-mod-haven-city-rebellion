# Haven City: Rising Resistance: test notebook

The in-game smoke tests of Haven City: Rising Resistance: what each one checks and its last result.
The scenarios live in [`haven-city-rebellion_smoke.gc`](haven-city-rebellion_smoke.gc),
one numbered scenario per test; the `smoke-tests` skill explains how to run them. Every scenario
warps Jak to the Industrial section (`ctyinda-start`, Rebellion's default war zone) and waits 25 s
for the city; no save is loaded at boot.

The mod merges three former mods, one city mode each. Scenarios 1 to 7 test Rebellion (they were
Haven City Rebellion's own), 10 Blue guards, 11 Peaceful city, 12 the three modes together, 13 the
Mods menu, 14 and 15 the guard vehicles, 16 the Hellcat's collision, 17 Peaceful city's end of
alert, 18 Rebellion's war (sides, ships, turrets). Scenarios 10 and 11 name only what the standalone mods had too: a copy of the file with
the standalone mod's own toggle runs there, to compare.

## Run a test

```bash
task set-game-jak2
python scripts/modding/smoke_test.py install jak2 docs/modding/current_mod/haven-city-rebellion_smoke.gc --scenario <n>
task compile-check
python scripts/modding/smoke_test.py run jak2 <test-id> --timeout 420
python scripts/modding/smoke_test.py remove jak2
```

The GIFs are joined from the run's `smoke-rec-<clip>-<n>.png` frames (one every 3 game frames,
50 ms each).

## Rebellion

The results below were measured in the standalone Haven City Rebellion, whose scenarios these are
(its Mods menu entry was switched by `mod-crimson-blueguard-insurrection-toggle-enable`, now
`smoke-rebellion-toggle`, the same flag). They have not run in the merged mod yet.

| ID | Checks | Scenario | Boot | Pass when | Last result |
|---|---|---|---|---|---|
| T1 | Non-regression: with City Insurrection off (the default) the Industrial section is stock: no blue guard, and a red guard dies through the stock `death-default` effect (the generic renderer's `death-timer`) | 1 | debug | `SMOKE PASS` lines, `SMOKE death t1-red-death ... death-timer #t` | 2026-12-02 PASS: no blue guard, red guard 5 active of 10, death `dead #t death-start #t death-timer #t hidden #t pooled #t`, `smoke-t1-mod-off.png`, `t1-red-death.gif` |
| T2 | Blue guards play the red guard's clips: the blue guard's draw art group is the red guard's (`crimson-guard-ag`), its current clip one of it, an effect-control with `ecf0`, its own blue mesh; filmed moving next to a red guard | 2 | debug | the five `SMOKE PASS` lines | 2026-12-02 PASS (60-guard war, blue 13 / red 26 active): five PASS lines, `smoke-t2-war.png`, `t2-blue-moves.gif`, `t2-red-moves.gif` |
| T3 | Blue guards die like red guards: standing collapse (`'instant-death`) and knocked-down shot death of two blue and two red guards in the war; a blue death goes dead, `death-start`, mesh hidden, back to its pool, with no `death-timer` (the generic renderer's crash) | 3 | debug | `SMOKE death t3-blue-* ... death-start #t death-timer #f hidden #t`, `SMOKE PASS the game survived four guard deaths` | 2026-12-02 PASS: blue `dead #t death-start #t death-timer #f hidden #t`, red `death-timer #t`; `t3-blue-shot-death.gif`, `t3-red-death.gif`. Earlier runs the same day: one crash right after `Load music danger9` as the war started (see T4), one crash of the scenario's own `spawn-crimson-blue-guard-debug` ("citizen has no branch in active enter state"), no longer used |
| T4 | The war's head count holds 4 minutes: pools 40 + 40 (the mod's), both factions still fighting at the end | 4 (5 with other sizes, `SMOKE_POOL6` / `SMOKE_POOL4`) | debug | `SMOKE PASS the war ran four minutes`, no `CRASH` line | 2026-12-02 PASS at 40 + 40: 40 fighting at once, `smoke-t4-war.png`, no crash. Before the war-scan fix (T6): 30 + 30 and 12 + 10 passed, 40 + 40 crashed twice within 40 s |
| T5 | The guards' lines in 2 minutes of war: blue guards speak Jak 3's lines when the build has them (`BLUE_GUARD_JAK3_LINES`), Jak 2's otherwise, alternating with red guards | 6 | debug | with Jak 3: `SMOKE PASS blue guards spoke Jak 3 lines`, `every blue line is a Jak 3 line`; without: `blue guards spoke (Jak 2 lines)`, `no blue line is a Jak 3 line`; both: `red guards still spoke`, no `[FAKEISO] failed to find` | 2026-12-02 PASS both ways. Without Jak 3 (`mod_models --iso jak3=<missing>`: both voice files skipped, no `VAGDIRM`; run `v1-no-jak3`): 34 lines, blue 15 (kg398a, kg141, kg093a...), red 19, 23 switches. With Jak 3 (run `v5-with-jak3`): 31 lines, blue 14 all Jak 3 (grds137b, grds111a, grds133a...), red 17. Before the end-flag fix (runs `v2`, `v3`) a Jak 3 line never ended: 6 then 0 lines |
| T6 | War starts: City Insurrection switched on and off 10 times in a row, 12 s of war each time | 7 | debug | `SMOKE PASS the game survived 10 war starts`, no `CRASH` line | 2026-12-02 PASS twice (60 guards, then 80): 10 of 10 starts. Before the war-scan fix: crashes at the 1st, 2nd, 1st and 7th start (`CRASH` reports: collide-hash under a guard's line-of-sight probe, an illegal instruction in `deactivate`) |
| T7 | The blue guard model made from the disc (`models.jsonc`, no committed `.glb`): built from a fresh rip of `FRA.DGO` by `mod_models`, then T2 and T3 again | 2, 3 | debug | the model's joints, clips and primitives equal the former committed model's; T2's and T3's PASS lines | 2026-12-02 PASS: 38 joints, 40 clips (stock order), 37 primitives equal; only the six blue images differ (renamed `-crimson-blue-guard`, native 32/64 px instead of 128, means within 10 of the old blue); T2 five PASS lines and the blue guard drawn blue (run `m1-blue-model`); T3 blue deaths `death-start #t death-timer #f hidden #t`, PASS (run `m2-deaths`) |
| V1 | Rebellion's war zone: guard vehicles of both colors, one of them hostile and shooting, citizens out and fleeing, the war music; a blue guard's armor shine (no red tint); Peaceful after Rebellion brings the city music back | 14 | debug | the seven `SMOKE PASS` lines | 2026-12-11 PASS twice (runs `rr-v1-war-vehicles`, `rr-v1-war-vehicles-2`): `vehicles blue 1 red 1 hostile 1 shooting 1 citizens 6 fleeing 6`, `music danger9 (playing-war)`, then in Peaceful `music city1 (idle)`; `smoke-v1-war-vehicle.png`, `v1-war-vehicle` clip (200 frames), `smoke-v1-blue-guard-armor.png` (white shine). About one vehicle of each color at a time, at 5 wanted per type; the clip does not show a vehicle's shot hitting a guard |
| W1 | Rebellion's war: the Rebellion page of the Mods menu holds Enabled, War zones and War music (the mod's page 3 entries); in the war zone guards at least 40 % blue, more than one blue and more than one red guard vehicle at once, vehicles shooting a guard of the other side on foot, the Industrial turret (`cty-guard-turret-3`) risen for a blue vehicle | 18 | debug | the six `SMOKE PASS` lines | 2026-12-14 PASS (run `rr-w1-war-2`): `menu page entries 3`; guards blue 6 to 34 and red 4 to 31 over 2 minutes, 259 blue against 244 red in all 24 samples; `most blue ships 5 red ships 5 shooting-ground 3 turrets on ships 1` (the turret up for a blue ship in 14 of 24 samples); `smoke-w1-turret-up.png` (`docs/img/mod/war-turret.jpg`). The first run (`rr-w1-war`) passed all but the turret: from `ctyinda-start` the turret is 134 m away and out of the city's visibility, so it was never born; the scenario now stands Jak 12 m from it |

## Blue guards, Peaceful city, the three modes

| ID | Checks | Scenario | Boot | Pass when | Merged (2026-12-11) | Standalone |
|---|---|---|---|---|---|---|
| B1 | Blue guards: blue guards on foot and no red one, every guard vehicle pilot shown blue, a blue guard on Jak's street wears the blue mesh, dies knocked down by a shot (dead, `death-start`, mesh hidden, back to its pool); all off, red guards back | 10 | debug | the seven `SMOKE PASS` lines | PASS (run `rr-blue-10b`): `census red 0 blue 0 blue-mode 3`, `pilots 2 blue 2`, `death b1-blue-death dead #t death-start #t death-timer #f hidden #t pooled #t`, off: `red 5`; `docs/img/mod/blue-guards.jpg`. The first run (`rr-blue-10`) found no blue guard on Jak's street: the scenario now waits 40 s at most for one | not run yet |
| P1 | Peaceful city: blue guards out, red guards still out, blue guards in squads (another blue guard within 6 m), no guard hunting Jak; Jak hits a blue guard and no red guard turns on him; all off, no blue guard | 11 | debug | the seven `SMOKE PASS` lines | 6 PASS, 1 FAIL (run `rr-peaceful-11`): `census red 0 blue 5 grouped 5`, `SMOKE FAIL Peaceful: red guards still out`; after the hit `hunting-jak red 0 blue 2` (the squad fights back, no red guard); off: `red 5 blue 0`; `docs/img/mod/peaceful-squad.jpg`. Peaceful city sends a blue guard out first whenever one is free (`mod-pea-guard-activate`), so 5 guards wanted can all be blue: the standalone run tells whether the FAIL is the mode's own behavior | not run yet |
| X1 | The three modes exclude each other: each switched on switches the two others off and replaces the guards; all off, red guards only | 12 | debug | the eight `SMOKE PASS` lines | PASS (run `rr-exclusive-12`): Blue guards `blue-mode 5`, Peaceful `blue 2 grouped 2`, Rebellion `red 18 blue 8`, all off `red 3` | (merged only) |
| V2 | Guard vehicle colors: in Blue guards every guard vehicle blue with a blue pilot, in Peaceful every one blue, all off every one red | 15 | debug | the seven `SMOKE PASS` lines | 2026-12-11 PASS (run `rr-v2-vehicle-colors`): Blue guards `vehicles blue 2 red 0`, `pilots 2 blue 2`; Peaceful `blue 2 red 0`; off `blue 0 red 1`; `smoke-v2-blue-guards.png` (`docs/img/mod/blue-hellcat.jpg`), `smoke-v2-peaceful.png`, `smoke-v2-off.png` | (merged only) |
| H1 | Jak's attacks hit the blue Hellcat: in Blue guards a blue Hellcat's mesh prim has its collision mesh and a line-sphere probe against vehicle meshes (`vehicle-mesh hit-by-player-list hit-by-others-list`) hits it; the same for a red Hellcat with the modes off | 16 | debug | the six `SMOKE PASS` lines | 2026-12-14 PASS (run `rr-h1-hellcat-2`): blue and red `mesh prims 1 with a mesh 1`, `probe hellcat t 0.3049 hit hellcat` for both; `smoke-h1-blue-hellcat.png`. The first run (`rr-h1-hellcat`) found both meshes but its probe missed both (`t -100000000`): it lacked the list bits, without which a foreground probe walks no actor | (merged only) |
| P2 | Peaceful city ends an alert raised before: alert 2 with the modes off, then Peaceful city switched on | 17 | debug | the three `SMOKE PASS` lines | 2026-12-14 PASS (run `rr-p2-alert`): `alert before 2 wanted-flash #t`, `alert after 0 wanted-flash #f` | (merged only) |
| M1 | The mod's page of the Mods menu, no entry left for the three former mods; pictures of the page, the Rebellion page, War zones and War music (Rebellion switched on first: both are greyed while it is off) | 13 | debug | `SMOKE PASS the mod's page is in the Mods menu`, `no entry of their own for the three former mods` | 2026-12-14 PASS (run `rr-menu-13b`, debug boot): both PASS lines; `smoke-mods-menu.png` (Blue guards, Peaceful city, Rebellion), `smoke-menu-rebellion.png` (Enabled, War zones, War music; `docs/img/mod/menu-rebellion.jpg`), `smoke-menu-war-zones.png`, `smoke-menu-war-music.png`. The retail run (`rr-menu-13`) crashed 14 s after boot, before the menu opened, while the scenario warped Jak during the title screen's scene | (merged only) |

Add a row for each new feature; update **Last result** after each run, a failure included.
