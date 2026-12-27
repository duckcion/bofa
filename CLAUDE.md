# BOFA — Pokémon Emerald difficulty hack

BOFA is a pokeemerald-expansion ROM hack. The difficulty target is **Platinum Kaizo (PK)**.
Use Run & Bun only as a fallback reference when PK doesn't answer a question.
Branch `garett2` on https://github.com/duckcion/bofa.

## Design rules (hard rules: don't break these without asking)

**Pokémon, moves, items**
- **Gen 1–6 only.** Species up to national dex 721 with no regional forms. Moves up to Gen 6. No Gen 7+ items, and no Z-crystals.
- **No mechanics past Gen 6.** That means no terrain: no Surge or Seed Sower abilities, no terrain moves, and `B_THUNDERSTORM_TERRAIN FALSE`.
- **Allowed:** weather, hazards, screens and stall.
- **No weather-setting abilities:** BOFA has no Gen 1–6 species with Drizzle, Drought, Sand Stream or Snow Warning. Weather teams use the move plus the matching rock.
- **Themed places have their own weather** (map.json `weather`; it carries into battle and never runs out). Teams there shouldn't waste a slot setting it.
  - Sun: Mt Chimney, Fiery Path, Lavaridge Gym, Route 109, Magma Hideout.
  - Rain: Seafloor Cavern, Weather Institute, Sootopolis Gym.
  - Hail: Shoal Cave ice room. Sandstorm: the desert, and falling ash (Route 113, Jagged Pass).
- **No Hidden Power.** All trainers have 31 IVs, so Hidden Power is always Dark-type.
- **Changed abilities:** BOFA changes many abilities, e.g. Pelipper is Unburden/Rain Dish. Always check the species' BOFA abilities in `src/data/pokemon/species_info/`, not vanilla.

**Megas**
- Megas only appear after gym 3 (Brawly), and teams are balanced around them.
- At most 1–2 regular trainers per split have a Mega. Bosses can have one.
- The player gets the Mega Ring from Brawly, right after the tag battle.

**Trainers**
- **Every trainer on the map has a hand-built team.**
  - Remove vanilla trainers that won't be custom-built from their maps, and add them to `REMOVED_FROM_MAP` in `tools/docgen/split1_plan.py` so the docs skip them.
  - **No rematches:** `BOFA_NO_REMATCHES` in `src/battle_setup.c`.
- **Count:** about as many trainers as PK.
- **Team Aqua and Magma** replace Team Galactic, with more Magma sections.
- **Boss fights:**
  - 1–2 Wally fights.
  - Elite Four preview fights continue (Sidney and Phoebe already exist).
- **Levels (PK style):**
  - A regular trainer's top Pokémon sits about 1–5 under the next cap.
  - The first trainers after a cap sit near the old cap.
  - A boss's ace is 1–3 above the rest of its team.
- **Team size:** mostly 5–6 Pokémon, in **every** split (average ~4.8 or more; never shrink teams in later splits). PK's 4th split averages 4.8.
  - Only tag/multi battles (3 each) and a real gimmick (1–3) go smaller.
- **Type variety (PK style):**
  - Regular trainers carry 3–4 types. PK has about 3% single-type teams, and a team's main type is about 43% of it.
  - **No team where every Pokémon shares a type**, gym trainers included. Leaders after the 1st gym carry 1–3 off-type Pokémon, like PK's.
  - Exceptions: 1–2 very early bug catchers, Ansel the fossil collector (Granite Cave, all Rock, with Lileep), and tag partners (Brawly, Phoebe).
- **Movesets (PK style, measured 2026-12-24):** about 3 attacks and 1 utility move, covering ~3 types with ~1.5 off-type attacks per Pokémon.
  - Average attack power by split, PK's numbers: 61 / 80 / 88 / 90 / 91 / 93 / 94 / 94 (Splits 1–8). Levels 8–13 stay at 60–75 power moves.
  - Copy what PK gives that species near that level, then fill the gaps with learnable coverage. PK runs fewer setup and recovery moves than you'd expect (~10–20% each).
  - BOFA's moves are PK's (many are rewritten: Vise Grip is Water 90, Dizzy Punch 100, Stomp is Ground 90), so check power and type in `src/data/moves_info.h`, not from memory.
  - Deliberate differences from PK: Rock Smash 60, Magnet Bomb physical, Solar Beam 15 PP, and 90 accuracy on Sleep Powder, Power Whip, Megahorn and Mega Punch.
- **Class variety:** don't stack one class on a route.
- **Items:** most Pokémon hold items, unless a team is too strong for its split.
- **No repeated Pokémon:**
  - Within a split: at most twice. Avoid it against earlier splits where you can.
  - A few repeats are fine, and a repeat fight with the same trainer can reuse its Pokémon.
- **Rival:** one team copied to all 6 variants (Brendan/May × starter), using the Kalos starters. The docs show one card.

## Level caps

- **Hard caps.** `EXP_CAP_HARD` and `LEVEL_CAP_FLAG_LIST` are set in `include/config/caps.h`.
  - At the cap, Pokémon get no EXP and the Endless Candy stops. Only the 17 Rare Candies go past it.
  - There's no bonus EXP under the cap (`B_LEVEL_CAP_EXP_UP FALSE`).
- **At most 2 caps per split, plus the leader's** (3 only in long splits with 2 distinct bosses). Other bosses sit under the next cap.
- **The docs show the caps:** each split sheet lists them on top, on every location header and on the cap boss's card. They're read from `src/caps.c` and the `cap` lines in the specs.
- **The cap is the next boss's ace level.** The table is in `src/caps.c` (`struct LevelCapStep`). Each step clears when its boss's trainer flag is set.

| Split | Bosses → cap |
|---|---|
| 1 Norman | Rival (south end of Petalburg Coast, right after the Everstone) 14, Badge 1 17 |
| 2 Roxanne | Sidney (Rt 116) 24, Badge 2 26 |
| 3 Brawly | Archie (Route 106 beach, right outside Granite Cave) 32, Badge 3 35 |
| 4 Wattson | Rival (Rt 110) 41, Wally (Mauville) 44, Badge 4 47 |
| 5 Flannery | Maxie (Mt Chimney, end of the Magma gauntlet) 54, Glacia (Frostveil Cavern) 56, Badge 5 58 |
| 6 Winona | Rival (Rt 119) 66, Badge 6 70 |
| 7 Tate & Liza | Rival (Lilycove) 73, Maxie (Magma Hideout) 80, Badge 7 86 |
| 8 Juan | Drake (Dragontide Isle) 90, Badge 8 92, Archie (Seafloor) 96 |
| League | Wally (Victory Road) 97, Elite Four and Champion Garett 100 |

- **Not in the table yet:** Archie at Mt Pyre (77). Add it when that trainer is built.
- **Rare Candy goes past the cap** (2026-12-26): 17 in the game, refused below the cap, and they stack to Lv 100 (user's choice). See "Candies, Heart Scales and optional bosses".

## Status

- **Splits 1–4 are redesigned.**
  - Split 4 teams are in `tools/trainers/split4.txt`.
  - That includes 8 new lower Route 110 trainers, IDs 900–907 (`TRAINER_R110_*`).
  - Split 4 is 40 fights (PK's 4th split is ~31 real fights once its repeated rival, tag-partner and tag-battle entries are folded). 12 trainers were taken off their maps and listed in `REMOVED_FROM_MAP` (`tools/docgen/split1_plan.py`); Celeste and Fiona (900, 901) are among them.

## Strength tiers (match PK's steps)

- **Measure against PK, using BOFA's buffed base stats.** Regular trainers: median BST ~490, about a quarter under 450, ~20–30% middle stages on Eviolite. Nothing on a regular trainer above ~545 BST.
- **Each tier steps up** (Split 4 average BST): early route / Tubers ~320–420 (Tubers make up for it with higher levels and stat items) → mid route ~450–480 → end of route ~480–500 → gym trainers ~470–510 → story fights ~510–530 (Aqua grunts in the Museum, rival, Wally: all fully evolved) → leader (top levels, 6 Pokémon, mega, Smart AI).
- **A leader's edge is levels, team size, mega and AI**, as in PK (Maylene's average BST is no higher than her gym's).
- **Gimmicks, like PK's:** stat items (Light Ball, Thick Club, Deep Sea Tooth, Leek), weather sections (Route 109 is sun), and combos such as Glare + Hex, Mean Look + Perish Song, Stealth Rock leads with phazing, Baton Pass and Trick Room. Not every team needs one.
- **Split 5 is done** (`tools/trainers/split5.txt`, 45 fights).
  - Mt Chimney is a back-to-back Magma gauntlet in one script (`MtChimney_EventScript_Gauntlet`): 3 grunts, Tabitha, Maxie. Tabitha has no cap.
  - New trainers 908–911: `TRAINER_MATT_MUSEUM` (Split 4 Museum, one fight replacing the two grunts; first mega in the game, Audino, plus Phione), `TRAINER_GRUNT_FIERY_PATH_1/2`, `TRAINER_GRUNT_MT_CHIMNEY_3`.
  - Route 113's ash is a sandstorm section; Lavaridge Gym and Flannery are sun. Lavaridge gym trainers can't be removed (gym scripts use their positions).
- **BOFA's base stats match PK's** (482 of 483 shared species; only Fearow differs), so PK comparisons are like for like. Gen 5–6 species use BOFA's own stats.
- **Split 1 re-levelled for hard caps** (2026-12-22): 25 fights (7 new: Route 102 Twins, Route 104 Rich Boy Chester, Trainer Grove Hex Maniac Anya (no Ghosts before Split 2), four on Petalburg Coast; IDs 912–916 and 925–926, specs in `tools/trainers/split1_new.txt`).
  - Levels sit under the next cap, Run & Bun style: Route 102 9–10, Route 104 11–12, Trainer Grove 12–13, Coast 13, rival 14 | Viridian Forest (optional, after the rival) 15–16, gym 15–16, Norman 17.
  - The rival fight moved from the gym door to Petalburg Coast: the Everstone is now at the coast's south end (24,47) and picking it up starts the fight; after a loss the rival waits there (talk to him). The gym blocker stays until he's beaten.
  - Splits 2 and 3 re-levelled the same way: Woods 20–21, Route 104 N 21–22, Route 116 tags 23, Sidney 24, Rustboro gym 25, Roxanne 26 | Rusturf 27, Wraithwood 28, Granite Cave 30–31, Archie 32, Route 106 beach 33, Dewford gym 33–34, Brawly & Phoebe 35.
  - Archie moved out of Wraithwood to the Route 106 beach: a trigger on the tile below the cave door (48,17); he keeps `TRAINER_ARCHIE_WRAITHWOOD` and `FLAG_HIDE_WRAITHWOOD_ARCHIE`. The last Wraithwood grunt now asks where he is.
  - Split 3 gained 8 regular trainers (IDs 917–924, `tools/trainers/split3_new.txt`): 2 per Granite Cave floor and 2 on the beach. No new Aqua grunts. The beach pair is Kindler Ellis (fire) and Swimmer Nerissa (rain).
  - Split 2 gained 3 regular trainers (IDs 927–929, `tools/trainers/split2_new.txt`): Bug Maniac Duncan (Petalburg Woods, Larvesta lead), Battle Girl Kira (Route 104 North bridge), Cooltrainer Aurora (Route 116, Fairy/Dragon). It's a short split, so that's enough.
- **AI matches PK (Gen 4).** Every custom trainer gets `Basic Trainer / Omniscient` (= PK's Basic + Evaluate Attack + Expert; no smart switching). `tools/trainers/pk_ai.py` adds PK's extras from the team's moves: Force Setup First Turn (stat-boosting setup), Prefer Baton Pass, Powerful Status (weather moves). apply_teams uses it too; run `pk_ai.py` after editing trainers.party by hand. Risky is sparse and hand-picked (`AI: Risky` in a spec): 4 evil grunts (Rusturf, Wraithwood 4, Fiery Path 2, Mt Chimney 2) and 3 others (Vesna, Lung, Bryant); Split 6 adds Magma grunt R119_1, Weather Institute grunt 4 and Ninja Boy Hideo.
  - Type check (full teams, 2026-12-22): Splits 1–3 have no repeated species inside a split except a few pre-existing Split 1–2 ones; Split 3 leans Water (Aqua) and Fighting (Brawly) by theme.
- **Poryscript:** `tools/poryscript/poryscript` is a Linux binary, so make can't regenerate a `scripts.inc` on Windows. After editing a `.pory`, run `tools/poryscript/poryscript.exe -i <map>/scripts.pory -o <map>/scripts.inc -fc tools/poryscript/font_config.json -cc tools/poryscript/command_config.json` before building. Maps with a `.pory` must be edited there, not in the `.inc`.
- **Split 6 is done** (`tools/trainers/split6.txt`, 45 fights). Caps: 66 up to the rival (Shelly's ace is 65), then 70 Winona (mega Altaria).
  - New trainers 930–935: Route 111 desert Ruin Maniac Dustin and Hiker Torres (with Beau; the docs file all three under Split 6 via `TRAINER_SPLIT_OVERRIDE`), two hostile Magma grunts on Route 119, Young Couple Lex & Mae (Trick Room double), Cooltrainer Selene. Kent, Taylor, Donald, Takashi and Chester stay off their maps.
  - Deandre, Rose and Wade are on Route 118's west side, reachable in Split 4 without Surf: optional, but at Split 6 levels.
  - Story: after Shelly loses, Tabitha comes down the Weather Institute stairs, lets slip that Aqua waking the sea would end Magma's dream too, and leaves (no fight; `FLAG_HIDE_WEATHER_INSTITUTE_TABITHA`). This starts the Magma enemies-to-allies arc.
- **Splits 7–8 are built, awaiting the user's review** (2026-12-22): `tools/trainers/split7.txt` (68 fights) and `split8.txt` (42). The Magma enemies-to-allies arc:
  - Split 7: Route 120/121, rival in Lilycove 73, Mt Pyre (Valerie mega Banette; Aqua at the summit), Route 123, Magma Hideout gauntlet → Tabitha → Maxie 80 (mega Camerupt). Maxie's post-battle text is now a truce: Archie has the Red Orb, and Magma's people are inside Aqua's hideout. A Magma grunt heals you on Aqua Hideout 1F (`FLAG_HIDE_AQUA_HIDEOUT_MAGMA_ALLY`, cleared in the Magma Hideout). Matt's ace is 84 (no own cap), Tate & Liza 86 (mega Alakazam; an all-Levitate + Earthquake double). Kayley, Frederick, Preston, Virgil, Hannah and Macey were taken off their maps.
  - Split 8: the Space Center raid is now Team Aqua (graphics, texts and trainer headers on MossdeepCity, Space Center 1F and 2F). `TRAINER_MAXIE_MOSSDEEP` is renamed Admin Shelly and `TRAINER_TABITHA_MOSSDEEP` an Aqua grunt; the multi battle keeps Steven as partner, because the only back pics are Brendan/May/Red/Leaf/RS Brendan/RS May/Wally/Steven. Tabitha stands by as an NPC (object 10 on 2F).
  - Juan's gym opens before the crisis: SootopolisCity OnLoad locks the gym door only while the legendaries are in town. Juan 92 (rain, mega Swampert). Beating him shows Maxie by the gym door (new `TRAINER_MAXIE_SOOTOPOLIS` 936, 94, mega Camerupt; `FLAG_HIDE_SOOTOPOLIS_MAXIE_TEST`). Winning opens Shoal Cave (`FLAG_HIDE_ROUTE_125_MAGMA_GUARD`); beating Courtney in the old base below it sets `FLAG_HIDE_SEAFLOOR_MAGMA_BLOCKER`, which removes the Magma grunt blocking the Seafloor Cavern entrance.
  - Seafloor Room 3: crossing row 4 starts a double against Shelly and new `TRAINER_MATT_SEAFLOOR` (937) via `trainerbattle_two_trainers`, with Maxie in the room saying he'll hold the tunnel (`FLAG_HIDE_SEAFLOOR_ROOM3_TAG`). Then Archie 96 (mega Sharpedo), and the vanilla Kyogre crisis. If Juan is already beaten, Wallace's Waterfall script redoes Juan's clean-up (hides Steven, Wallace and the crowd, state 6) and reloads the map.
  - Restored to maps for Split 8: Seafloor grunts 1–3, Barry (Rt 126), Alexa (Rt 128), Auron (Rt 125). New flags 0x27F–0x282. `TRAINERS_COUNT` was 981 after this (now 1035, see the optional bosses). 56 vanilla Split 7–8 trainers with no custom team are listed in `REMOVED_FROM_MAP`.
  - **BOFA has no weather-setting abilities** (no Drizzle, Drought, Sand Stream or Snow Warning), so weather teams use Rain Dance / Sunny Day / Hail.
  - Rebuilt 2026-12-24 to PK team sizes (averages 5.2 / 5.0 / 4.9 for Splits 6 / 7 / 8). Splits 6 and 8 have no repeats inside them, and Split 8 takes ~30 species that Split 7 doesn't use; Split 7 uses about 30 species twice.
- **Added required areas** (2026-12-24, 43 trainers, IDs 938–980; specs `areas4.txt`, `areas6.txt`, `areas8.txt`; flags 0x283–0x28A). Admin Courtney is the recurring boss (Magma Grunt F graphics and pic).
  - Split 4, Rusturf Tunnel (Verdanturf half): 5 fights, then Courtney 46. A guard blocks Mauville Gym from Wally's defeat until she's beaten; two grunts close the Rustboro side so Rock Smash can't skip it.
  - Split 6, New Mauville: 9 fights, then Tabitha 62 (Zapdos), who stands on the red switch. Then the Abandoned Ship: 9 fights, then Courtney 63 (Victini) in the storage hold behind the captain's key. Two guards close Route 118 until she's beaten.
  - Split 8, Shoal Cave (7 fights; the tide stays low until Courtney is beaten) → a ladder at the bottom of the Ice Room → the old Magma base (`AquaHideout_UnusedRubyMap1-3`): 9 fights under permanent Trick Room (`Starting Status: Trick Room` in trainers.party), then Courtney 95 (Diancie, Victini; no Trick Room). A loyal grunt near the entrance heals.
  - Every trainer there is placed so it can't be walked around and can't end up blocking a corridor.
- **Legendaries go on strong trainers only** (admins, leaders, Maxie, Archie, rival, one or two top regulars), Gen 1–6, weaker ones first.
- **HM Surf comes from Flannery** after Overheat (`FLAG_RECEIVED_HM_SURF`); Wally's house never gave it in this story order.
- **Wattson's location** is set in `MauvilleCity_OnTransition`: in his gym until badge 5, then in the city with the New Mauville job, then back in the gym.
- **`tools/docgen/remove_objects.py MapName Label...`** removes objects by script label and renumbers that map's LOCALIDs.
- **Object numbers:** `python -I tools/docgen/check_localids.py` (with `GIT` set) checks every map's `LOCALID_*` still points at its object. Earlier trainer removals had broken 20 of them (Route 110 rival/Birch, Route 119 rival/Scott, Route 120 Steven/Kecleon, Route 128, Victory Road Wally, Petalburg Gym Wally); all are fixed (2026-12-22). Run it after any map edit.
- **Victory Road and the League are done** (2026-12-26): `tools/trainers/league.txt`, 23 fights, 6 Pokemon each, no species more than twice.
  - Victory Road: 16 regulars + Wally (97, mega Gardevoir). Only Albert comes before Wally (94-95); the rest climb from 95 to 99. Vito (Winstrate; mega Pinsir, Terrakion) is the strongest, Edgar has mega Charizard Y. Albert and Halle were put back on the map; most of the Cooltrainers got other classes.
  - Katelynn/Quincy and Dianne/Felix have sight 1 on purpose: with 2 they both spot you, and the engine then cuts each to 3 Pokemon.
  - **Every Elite Four and Champion Pokemon is level 100** (user's rule). Megas: Sidney Absol, Phoebe Gengar, Glacia Glalie, Drake Salamence.
  - **The Champion is Garett, not Wallace** (user's choice): name GARETT, battle and map sprites of Palace Maven Spenser, `TRAINER_CHAMPION_GARETT` (335, was `TRAINER_WALLACE`). Team picked by the user: Gyarados lead, Meganium, Entei, Garchomp, Xerneas, mega Tyranitar as the ace. Wallace keeps his Sootopolis story role.
  - Wally waits at the Victory Road exit after the Hall of Fame (99-100, mega Gallade).
  - Victory Road isn't dark any more (no Flash needed).
- **Next:** the user reviews Splits 7–8 and the League; then the postgame (Steven in Meteor Falls is still vanilla).
- **The plan and open questions** are in `development_reports/Trainer_Redesign_Plan.md`.

## Workflow

- **Trainer teams:** write a spec file in `tools/trainers/` (see `split4.txt` for the format), then:
  - `python -I tools/trainers/apply_teams.py tools/trainers/splitN.txt --check` validates the spec. Learnability only produces warnings.
  - Run it again without `--check` to write `src/data/trainers.party`.
- **Adding a new trainer** needs four things:
  - A `#define` below `TRAINERS_COUNT` in `include/constants/opponents.h`, then bump `TRAINERS_COUNT`. **Never use 1022, 1023 or 1024:** the game reserves them (`TRAINER_SECRET_BASE` is 1024), and a win against 1024 is never recorded.
  - A header in `trainers.party`.
  - A script and its text in the map's `scripts.inc`.
  - An object event in `map.json`, placed on a free, walkable tile at the right elevation.
- **Map edits:** don't delete objects that scripts refer to by position number.
- **Build:** run `make -j14` from MSYS2. From PowerShell:
  ```
  C:\msys64\usr\bin\bash.exe -l -c "cd /c/Users/garet/bofa && make -j14"
  ```
  Inline bash quoting through PowerShell is fragile, so prefer a small `.sh` script.
- **Docs:** run `tools/docgen/generate_workbook.py`, then `tools/docgen/build_pk_format.py`.
  - Set `GIT` to `git.exe` first.
  - The output goes to `development_reports/BOFA_Docs_PK_Format.xlsx`, laid out like the PK docs, with embedded sprites. It fails if the file is open in Excel.
- **Python:** `%LOCALAPPDATA%\Programs\Python\Python313\python.exe`, with openpyxl, pandas and pillow installed.
- **`trainers.party`:** uses CRLF line endings. In item names with punctuation, use the `ITEM_` constant (e.g. `ITEM_KINGS_ROCK`).

## Items, TMs and Mega Stones

- **Placed for Splits 4-8 and Victory Road** (2026-12-25), spread after PK and Run & Bun. Splits 1-3 follow the user's own plan.
- **Heart Scales (34) and Rare Candies (17) are counted:** see the next section before adding or moving any.
- **Power items come late:** no Choice item, Life Orb, Assault Vest or Leftovers for the player before Split 7. Focus Sash, Expert Belt and Scope Lens are Split 8 (plus Wally's Focus Sash in Split 1).
- **Mega Ring** comes from Brawly. 25 player stones: Split 4 2, Split 5 3, Split 6 3, Split 7 7, Split 8 6, Victory Road 4. Weakest first by BOFA's own base stats. Only stones whose Pokemon can be obtained are placed. No Metagrossite or Salamencite (700 BST).
- **35 trainer megas:** Split 4 3, Split 5 4, Split 6 5, Split 7 6, Split 8 8, League 9 (2 regulars, Wally twice, the Elite Four and Garett). Every mega is +100 over its BOFA base stats except Audino (+20).
- **Tabitha's mega is Manectric** in both fights, not Absol (630 BST is too much for Split 5).
- **Safari Zone counts as Split 7.** Bulk Up and the early weather TMs were removed by the user; don't bring them back.
- **Item docs:** the Item Locations sheet is built by `tools/docgen/item_sheet.py`, straight from the map files. Things handed out by scripts go in its `GIFTS` list.

## Candies, Heart Scales and optional bosses (2026-12-26)

- **Endless Candy** (item 829, key item, can go on SELECT): free levels up to the cap. Given in Littleroot. Old saves get it in place of their free Rare Candies (`src/overworld.c`). No shop sells Rare Candies.
- **Rare Candy:** 17 = 7 bosses + 10 on maps. Per split: 1, 2, 2, 1, 3, 3, 3, 2.
- **Heart Scale:** 34 = 7 bosses + 27 on maps. Per split: 2, 3, 3, 4, 4, 5, 5, 8. No hidden-item flags are left, so the ones on Routes 113 and 114 are visible item balls.
- **Scale trader** in all 16 Pokémon Centers, at (13, 3): 1 scale maxes one IV, 3 change the nature. Script `data/scripts/bofa_scales.inc`, code `src/script_pokemon_util.c`. The Fallarbor move reminder costs 1 scale per move.
- **Reminder-only moves:** `tools/trainers/reminder_moves.txt` lists 133 level-1 moves for Gen 5-6 lines, so they have as many as PK gives older ones.
- **Seven optional bosses,** one each for Splits 2-8, in a single room beside the gym. Each opens after the split's last story fight and closes for good with the badge (`GetOptionalBossState`). Each gives 1 Rare Candy, 1 Heart Scale and an extra.
  - Dorian, Vesper, Royce, Suki, Thorne, Celeste, Red: IDs 1028-1034, teams in `tools/trainers/optional_bosses.txt`, sheet data in `tools/docgen/optional_bosses.py`. Red is `TRAINER_RED_SHRINE`; `TRAINER_RED` (851) is an old unused entry.
  - Rooms are drawn by `tools/maps/boss_rooms.py`; rerunning it overwrites them.
  - Their difficulty hasn't been playtested.

## Custom locations

- **Six areas built from Split 4 on** (2026-12-26), 11 maps, 39 regular trainers + 5 bosses (IDs 981-1021 and 1025-1027). Teams: `tools/trainers/areas_custom.txt`. Descriptions: `tools/docgen/custom_locations.py` (the "Custom Locations" sheet).

| Area | Split | Reached from | Opens / gives |
|---|---|---|---|
| Honeywind Meadow | 4, required | south edge of Route 117 | Melissa clears the gatekeeper on Route 117's west exit |
| Frostveil Cavern | 5, required | Jagged Pass (18, 33) | Glacia opens Lavaridge Gym, gives Abomasite |
| Galecrest Cliffs | 6, optional | Surf up the far left edge of Route 115 | Master Ishiro: Medichamite or Lopunnite |
| Moonfen Mire | 7, required | between Routes 120 and 121 | the road itself; Slowbronite on the ground |
| Hollowbrook Cemetery | 7, optional | north of Hollowbrook, key from the woman on Mt Pyre 1F | Spiritomb Lv 78 |
| Dragontide Isle | 8, required | Surf east from Route 127, rows 18-21 | Drake opens Sootopolis Gym, gives Axew, Deino or Gible |

- **Map drawings are code:** `tools/maps/areas.py` with `tools/maps/paint.py`. Running it overwrites those maps' `map.bin`, so hand edits in Porymap are lost if it's run again.
- **The user's own early areas were redrawn too** (2026-12-26): Petalburg Coast, Lost Cave (the Petalburg Woods cave, now 28x30), Trainer Grove, Hollowbrook, Granite Shore, Wraithwood, Viridian Forest, mining tunnel. Code: `tools/maps/remakes.py` (same overwrite warning). Every trainer on them stands where you must pass them; keep it that way.
- **Petalburg Coast's palms, dock and grass lighthouse top** are metatiles 918-928 added to the Slateport tileset by `tools/maps/tiles.py`. Slateport and Route 109 share that tileset; their own tiles are untouched.
- **Not connected yet:** Wraithwood's north path (12-13, 1) to Hollowbrook and the mining tunnel don't warp. Opening Wraithwood's would let the player reach Dewford through Granite Cave without the boat, so it needs a gate.
- **Mt Chimney's crater and the Magma Hideout** (all but the 3F_2R armory) are drawn by `tools/maps/volcano.py` (same overwrite warning; `tools/maps/base/` holds the original maps it copies from). Plank bridges over lava are metatiles 933-934 in the Lavaridge tileset.
  - The Mt Chimney gauntlet starts from a trigger on the causeway (18-19, 14), not by sight. The script walks everyone to fixed spots, so moving Maxie, Tabitha or the grunts means editing the movements too.
  - Hideout route: 1F > 2F_2R > 2F_1R > 3F_1R > 4F, every grunt forced. **Never let a trainer see along a one-tile bridge:** they walk onto it and block it for good. Put them beside the landing with sight 1.
- **Bosses can be talked to again** if the bag was full or the gift was declined: their scripts skip the fight once the trainer flag is set.
- **`HollowbrookCemetery` has a `scripts.pory`** that wraps the `.inc` in `raw`. Edit the `.pory` and regenerate.
- **Wild encounters are designed for the whole game.** The Split 1-3 grass and rod tables and the land tables of the six custom areas are the user's own: don't change them without asking.
  - Every other table comes from `tools/encounters/tables.py`. Edit that, then run `tools/encounters/design.py` (writes `src/data/wild_encounters.json`) and `encounter_validation.py` (must show 0 errors).
  - Reports: `sim.py 10000 sim.json`, then `reports.py sim.json`; they land in `development_reports/encounters/`.
  - Surf tables are all Split 6 or later. `^` marks the Repel slots; never put an S-tier family there. No wild legendaries, nothing past #721.
  - **Happiny, Chansey and Blissey are not available to the player** (user's rule, 2026-12-26); trainers can still use them. **No fossil Pokemon is ever wild.** Tyrunt, Amaura and Skorupi are gift or fossil only; the other nine fossil lines aren't available at all. Piloswine learns Ancient Power at 57 and Lickitung Rollout at 47 because their evolutions need them; keep those moves.

## Gift Pokemon, trades and friendship (2026-12-26)

- **Kept near PK (23) and Run & Bun (16) in number:** 12 before the Champion, 2 after. The only trade is Dustin's (user's choice, 2026-12-26). The list lives in `GIFT_POKEMON` in `tools/docgen/split1_plan.py`; update it with any script change.
- **IV rule (user):** every gift and in-game trade has at least 2 perfect IVs in random stats, the rest random. `RollGiftMonIVs` does it for any `givemon` without IV arguments and for all trades. The Route 101 starters get no guarantee (they use `ScriptGiveMon`).
- **New gift script:** `givemon`, then `call Common_EventScript_ReceiveGiftMon` (species in `VAR_TEMP_TRANSFERRED_SPECIES`), then set the flag.
- **Gift eggs** (`giveegg`) follow the same IV rule and hatch in about 5 egg cycles. Rancher Annie on Route 117 gives one egg, which hatches on the spot (user's choice): the player picks the pasture or barn pool (`sRanchEggSpecies` in `src/script_pokemon_util.c`). The user wants the pools equally strong and rarely wild before Split 5 (dupes clause); keep the lists the same in `GIFT_POKEMON` and `GIFT` in `tools/encounters/sim.py`.
- **Eevee comes only from the Split 4 optional boss** (user's rule, 2026-12-26): no wild Eevee, no gift from Wally. Royce gives it at Lv 40, once.
- **Petalburg pet** (Split 2, Lv 20): a random Lillipup, Glameow or Buneary runs into the player at the west exit after Norman's badge (`PetalburgCity_EventScript_StrayPet`). Glameow is also wild on Route 102; the user picked it anyway.
- **Friendship is always 255** for every Pokemon: set in `CreateBoxMon`, and `AdjustFriendship` only restores it. So `B_AFFECTION_MECHANICS` must stay FALSE, or the player gets free crits, dodges and survived KOs.
- **All Pokemon always obey**, at any level (`GetAttackerObedienceForAction`).
- **Fossils:** Mirage Tower has the Jaw and Sail Fossil (pick one; the other is in the Desert Underpass, postgame). The scientist in the Slateport Oceanic Museum revives them as a Lv 62 Tyrantrum or Aurorus. The museum has its own map section, `MAPSEC_OCEANIC_MUSEUM`, so that is their met location. There is no Devon fossil gift anymore.
- **Zorua and Zoroark have Infiltrator, not Illusion** (user's rule): Illusion fools the trainer AI, Omniscient included. Trainers still get Illusion through `Ability: Illusion` (the enemy ability override). Don't give the player Illusion.
