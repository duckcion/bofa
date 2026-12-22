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
- **No Hidden Power.** All trainers have 31 IVs, so Hidden Power is always Dark-type.
- **Changed abilities:** BOFA changes many abilities, e.g. Pelipper is Unburden/Rain Dish. Always check the species' BOFA abilities in `src/data/pokemon/species_info/`, not vanilla.

**Megas**
- Megas only appear after gym 3 (Brawly), and teams are balanced around them.
- At most 1–2 regular trainers per split have a Mega. Bosses can have one.
- The player gets the Mega Ring after Brawly. This is **not implemented yet**.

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
- **Team size:** mostly 5–6 Pokémon. PK's 4th split averages 4.8.
- **Type variety (PK style):**
  - Regular trainers carry 3–4 types. PK has about 3% single-type teams, and a team's main type is about 43% of it.
  - Gym leaders can be themed. Gym trainers carry 1–3 of the gym's type.
- **Class variety:** don't stack one class on a route.
- **Items:** most Pokémon hold items, unless a team is too strong for its split.
- **No repeated Pokémon:**
  - Within a split, and against earlier splits.
  - A few repeats are fine, and a repeat fight with the same trainer can reuse its Pokémon.
- **Rival:** one team copied to all 6 variants (Brendan/May × starter), using the Kalos starters. The docs show one card.

## Level caps

- **Hard caps.** `EXP_CAP_HARD` and `LEVEL_CAP_FLAG_LIST` are set in `include/config/caps.h`.
  - At the cap, Pokémon get no EXP, and Rare Candy also stops at it.
  - There's no bonus EXP under the cap (`B_LEVEL_CAP_EXP_UP FALSE`).
- **The cap is the next boss's ace level.** The table is in `src/caps.c` (`struct LevelCapStep`). Each step clears when its boss's trainer flag is set.

| Split | Bosses → cap |
|---|---|
| 1 Norman | Rival (south end of Petalburg Coast, right after the Everstone) 14, Badge 1 17 |
| 2 Roxanne | Sidney (Rt 116) 24, Badge 2 26 |
| 3 Brawly | Archie (Route 106 beach, right outside Granite Cave) 32, Badge 3 35 |
| 4 Wattson | Rival (Rt 110) 41, Wally (Mauville) 44, Badge 4 47 |
| 5 Flannery | Maxie (Mt Chimney, end of the Magma gauntlet) 54, Badge 5 58 |
| 6 Winona | Shelly (Weather Inst.) 65, Rival (Rt 119) 66, Badge 6 70 |
| 7 Tate & Liza | Rival (Lilycove) 73, Maxie (Magma Hideout) 80, Matt 82, Badge 7 86 |
| 8 Juan | Maxie/Tabitha (Mossdeep) 89, Archie 91, Badge 8 93 |
| League | Wally (Victory Road) 97, Elite Four ends at 100 |

- **Not in the table yet:** Glacia (56), Drake (90) and Archie at Mt Pyre (77). Add them when those trainers are built.
- **Limit Candy (planned, not added):** a special item that goes 1 level past the cap, 1–2 per split.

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
  - Beau (Route 111 desert) still has his vanilla team: the desert opens in Split 6.
- **BOFA's base stats match PK's** (482 of 483 shared species; only Fearow differs), so PK comparisons are like for like. Gen 5–6 species use BOFA's own stats.
- **Split 1 re-levelled for hard caps** (2026-12-22): 25 fights (7 new: Route 102 Twins, Route 104 Rich Boy Chester, Trainer Grove Hex Maniac Anya (no Ghosts before Split 2), four on Petalburg Coast; IDs 912–916 and 925–926, specs in `tools/trainers/split1_new.txt`).
  - Levels sit under the next cap, Run & Bun style: Route 102 9–10, Route 104 11–12, Trainer Grove 12–13, Coast 13, rival 14 | Viridian Forest (optional, after the rival) 15–16, gym 15–16, Norman 17.
  - The rival fight moved from the gym door to Petalburg Coast: the Everstone is now at the coast's south end (24,47) and picking it up starts the fight; after a loss the rival waits there (talk to him). The gym blocker stays until he's beaten.
  - Splits 2 and 3 re-levelled the same way: Woods 20–21, Route 104 N 21–22, Route 116 tags 23, Sidney 24, Rustboro gym 25, Roxanne 26 | Rusturf 27, Wraithwood 28, Granite Cave 30–31, Archie 32, Route 106 beach 33, Dewford gym 33–34, Brawly & Phoebe 35.
  - Archie moved out of Wraithwood to the Route 106 beach: a trigger on the tile below the cave door (48,17); he keeps `TRAINER_ARCHIE_WRAITHWOOD` and `FLAG_HIDE_WRAITHWOOD_ARCHIE`. The last Wraithwood grunt now asks where he is.
  - Split 3 gained 8 regular trainers (IDs 917–924, `tools/trainers/split3_new.txt`): 2 per Granite Cave floor and 2 on the beach. No new Aqua grunts. The beach pair is Kindler Ellis (fire) and Swimmer Nerissa (rain).
  - Split 2 gained 3 regular trainers (IDs 927–929, `tools/trainers/split2_new.txt`): Bug Maniac Duncan (Petalburg Woods, Larvesta lead), Battle Girl Kira (Route 104 North bridge), Cooltrainer Aurora (Route 116, Fairy/Dragon). It's a short split, so that's enough.
- **AI matches PK (Gen 4).** Every custom trainer gets `Basic Trainer / Omniscient` (= PK's Basic + Evaluate Attack + Expert; no smart switching). `tools/trainers/pk_ai.py` adds PK's extras from the team's moves: Force Setup First Turn (stat-boosting setup), Prefer Baton Pass, Powerful Status (weather moves). apply_teams uses it too; run `pk_ai.py` after editing trainers.party by hand. Risky is sparse and hand-picked (`AI: Risky` in a spec): 4 evil grunts (Rusturf, Wraithwood 4, Fiery Path 2, Mt Chimney 2) and 3 others (Vesna, Lung, Bryant).
  - Type check (full teams, 2026-12-22): Splits 1–3 have no repeated species inside a split except a few pre-existing Split 1–2 ones; Split 3 leans Water (Aqua) and Fighting (Brawly) by theme.
- **Poryscript:** `tools/poryscript/poryscript` is a Linux binary, so make can't regenerate a `scripts.inc` on Windows. After editing a `.pory`, run `tools/poryscript/poryscript.exe -i <map>/scripts.pory -o <map>/scripts.inc -fc tools/poryscript/font_config.json -cc tools/poryscript/command_config.json` before building. Maps with a `.pory` must be edited there, not in the `.inc`.
- **Splits 6–9 are next,** one split at a time, with the user reviewing each.
- **The plan and open questions** are in `development_reports/Trainer_Redesign_Plan.md`.

## Workflow

- **Trainer teams:** write a spec file in `tools/trainers/` (see `split4.txt` for the format), then:
  - `python -I tools/trainers/apply_teams.py tools/trainers/splitN.txt --check` validates the spec. Learnability only produces warnings.
  - Run it again without `--check` to write `src/data/trainers.party`.
- **Adding a new trainer** needs four things:
  - A `#define` below `TRAINERS_COUNT` in `include/constants/opponents.h`, then bump `TRAINERS_COUNT`.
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
