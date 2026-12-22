# BOFA trainer redesign plan (Splits 4 to Elite Four)

Draft for review. Nothing in the ROM has changed yet.

## 1. What the numbers say

| | Platinum Kaizo | BOFA today |
|---|---|---|
| Splits 1-3 trainers | 115 (Roark 26, Gardenia 47, Fantina 42) | 56 (Norman 20, Roxanne 21, Brawly 15) |
| Later splits trainers | 360 (Maylene 37, Wake 38, Byron 70, Candice 49, Volkner 25, Galactic 113, E4 28) | still vanilla teams |
| Whole game | about 475 | - |
| Leader aces | 16, 28, 38, 47, 54, 65, ~72, 84, E4 100 | 17, 26, 35, then not set |
| Held items | 90-100% of Pokémon; 100% from Wake on | 99% in Splits 1-3 |
| IVs / EVs | effectively max IVs, no EVs | 31 everywhere, no EVs |
| Team sizes | 4-6 normal, 1-2 for "gimmick" trainers | 3-6 |
| Doubles / tags | about 8% of fights | a few doubles, plus the Split 2 and 3 tag gauntlets |

Your Splits 1-3 match PK's level pace almost exactly (17 / 26 / 35 against 16 / 28 / 38). The gap is the number of trainers: you have about half of PK's.

## 2. Hard level caps

Switch to a hard cap: once a Pokémon reaches the cap, it gets no more EXP. Rare Candies are capped too. The cap is always the ace level of the next "cap boss". Beating that boss moves the cap to the next one.

Each split has 1-4 cap bosses. Regular trainers ramp from the last cap up to about 2 levels under the next one.

| Split | Cap boss (in order) | Cap |
|---|---|---|
| 1 Norman | Norman | 17 (existing) |
| 2 Roxanne | Elite Four Sidney | 24 (existing) |
| | Roxanne | 26 (existing) |
| 3 Brawly | Aqua Leader Archie | 29 (existing) |
| | Brawly and Phoebe (tag) | 35 (existing) |
| 4 Wattson | Rival, Route 110 | 38 (R&B rival 38) |
| | **Wally, Mauville** | 40 |
| | Wattson | 43 (R&B badge 4: 42) |
| 5 Flannery | **Magma Admin Tabitha, Mt Chimney** | 50 (R&B Vito 48) |
| | **Magma Leader Maxie, Mt Chimney** | 54 (R&B Maxie 54) |
| | **Elite Four Glacia, Meteor Falls** | 56 |
| | Flannery | 58 (R&B 58) |
| 6 Winona | Aqua Admin Shelly, Weather Institute | 65 (R&B 65) |
| | Rival, Route 119 | 66 (R&B 66) |
| | Winona | 70 (R&B 70) |
| 7 Tate & Liza | Rival, Lilycove | 73 (R&B 73) |
| | Archie, Mt Pyre | 77 (R&B Archie tag 77) |
| | **Maxie, Magma Hideout** | 80 (R&B 80) |
| | Aqua Admin Matt, Aqua Hideout | 82 (R&B 82) |
| | Tate & Liza (double) | 86 (R&B 86) |
| 8 Juan | **Maxie and Tabitha, Space Center (tag with Steven)** | 89 (R&B 89) |
| | **Elite Four Drake, Route 128** | 90 |
| | Archie, Seafloor Cavern | 91 (R&B 90) |
| | Juan | 93 (R&B 93) |
| 9 Elite Four | **Wally, Victory Road** | 97 (R&B Vito 97) |
| | Elite Four and Champion Wallace, all about 99-100 as in R&B | 100 |

The curve follows Run & Bun's boss caps from `Trainer Battles.xlsx`. Its third badge is at 35, the same as your Brawly, so after that each BOFA cap sits at or within a level or two of the matching R&B boss. Only R&B's spacing and levels are used. None of its teams are, since they use Gen 7+ Pokémon and Megas.

**Bold** marks the fights that are new or upgraded:
- two Wally fights;
- the next two Elite Four previews (Glacia and Drake), continuing what you did with Sidney and Phoebe;
- more Magma bosses.

How it's built:
- In `include/config/caps.h`, set `B_EXP_CAP_TYPE` to `EXP_CAP_HARD`, `B_LEVEL_CAP_TYPE` to `LEVEL_CAP_FLAG_LIST` and `B_RARE_CANDY_CAP` to `TRUE`.
- In `src/caps.c`, rebuild the flag list: each entry is a boss's "defeated" flag and the next cap.
- Keep `B_LEVEL_CAP_EXP_UP` set to `FALSE`, so there's no bonus EXP for Pokémon under the cap.
- Over-levelling is possible only with a new special candy (working name "Limit Candy"). It gives +1 level past the cap. Normal Rare Candies and Exp. Candies stop at the cap. A Pokémon above the cap gets no EXP from anything until the cap passes its level. Plan: 1-2 per split, as boss or hidden-item rewards. The candy is not being added yet; it comes in a later step.
- Remove the current soft-cap check that blocks you from fighting a gym leader while over-levelled.

## 3. Trainer counts (after Brawly: PK has 360, Run & Bun 370)

| Split | Areas | Target trainers | R&B same stretch | Villain mix |
|---|---|---|---|---|
| 4 Wattson | Slateport, Route 110, Mauville, Routes 117 and 111 south, Trainer Grove | 40 | 26 | Aqua (Slateport Museum) |
| 5 Flannery | Routes 111-114, Fiery Path, Fallarbor, Meteor Falls, Mt Chimney, Jagged Pass, Lavaridge | 65 | 65 | **Magma-heavy**: Fiery Path, Meteor Falls, Mt Chimney gauntlet |
| 6 Winona | Routes 118 and 119, Weather Institute, Wraithwood Forest, Fortree | 70 | 71 | Aqua (Weather Institute) |
| 7 Tate & Liza | Routes 120-124, Safari Zone, Lilycove, Mt Pyre, Magma Hideout, Aqua Hideout, Mossdeep | 85 | 86 | **Magma Hideout, the big gauntlet (~20)**, then Aqua Hideout |
| 8 Juan | Space Center, Routes 125-128, Shoal Cave, Seafloor Cavern, Sootopolis | 80 | 80 | Magma at the Space Center, Aqua at Seafloor |
| 9 Elite Four | Victory Road, Elite Four, Champion | 40 | 42 | - |
| **Total** | | **380** | 370 | about 60% Magma / 40% Aqua from here on, since Splits 1-3 were mostly Aqua |

With your current 56 that makes about 436 trainers, the same as Run & Bun's 436 and close to PK's 475. Matching PK fully would also mean adding about 40-60 trainers to Splits 1-3 (see question 1).

Where possible, the new trainers reuse existing vanilla trainer slots on these maps. New trainers get new IDs and map objects only where a route needs more.

## Difficulty reference: Run & Bun (fallback only)

**Platinum Kaizo is the difficulty benchmark.** Team strength, team size, items, IVs and strategy all follow PK (section 1 and section 4). Run & Bun is used only where PK doesn't settle a question, plus for the boss level spacing behind the caps.

The table below comes from `Trainer Battles.xlsx`. "Regular" means every trainer not marked [Boss].

| R&B split (badge) | Regular trainers | Avg team | Top mon vs next cap | Items | Setup / hazard teams | Doubles | Regular Mega teams |
|---|---|---|---|---|---|---|---|
| 1-2 (cap 21 / 25) | 22 / 18 | 3.1 | 2-6 under | 96-100% | ~15% / ~5% | 0-2 | 0 |
| 3 (cap 35) | 19 | 3.8 | 2 under | 97% | 30% / 5% | 4 | 0 |
| 4 (cap 42) | 22 | 4.0 | 3 under | 100% | 50% / 5% | 3 | 1 |
| 5 (cap 58) | 62 | 3.5 | ~9 under the final cap (mid-split caps in between) | 97% | 40% / 20% | 6 | 2 |
| 6 (cap 70) | 66 | 3.2 | ~10 under | 71% | 33% / 14% | 12 | 3 |
| 7 (cap 86) | 78 | 4.4 | ~11 under | 94% | 58% / 27% | 15 | 3 |
| 8 (cap 93) | 77 | 4.4 | ~8 under | 64% | 40% / 23% | 10 | 7 |
| Victory Road (cap 97) | 32 | 6.0 | 1 under | 100% | 78% / 44% | 9 | 19 |

Used only as tiebreakers (PK first):
- **Level:** a regular trainer's top Pokémon sits 1-3 levels under the cap that applies at that point in the split, never above it. Optional trainers can go over, like PK's superbosses. PK and R&B agree on this.
- **Team size:** follows PK: mostly 4-6 Pokémon, with a few 1-2 Pokémon gimmick trainers, and 6 from the Elite Four split on. R&B's teams are smaller (about 3-4), so they are not the model here. Your Splits 1-3 average about 4.5, already in PK's range.
- **Strategy:** from Split 4 about a third to half of regular teams have a setup move, and about a quarter of later teams set hazards. These are spread out so routes vary.
- **Doubles:** about 10-20% of regular fights from Split 6 on.
- **Items:** every Pokémon holds one. R&B leaves items off its 2-Pokémon duos in Splits 6 and 8, and BOFA can do the same to balance a strong duo.

## 4. Team rules (copied from how PK balances)

- **Items:** every Pokémon holds one. Early-split trainers whose team is already strong drop an item or two to compensate, as PK does on a few of its early fights.
- **IVs and EVs:** 31 IVs on everything, as now; no EVs. Later bosses may get EVs, but only if you want that.
- **AI:** regular trainers stay "Basic Trainer"; gym leaders, admins, rivals, Wally and the Elite Four get "Smart Trainer". The key on the doc sheets will show this.
- **Team shape:** like PK, most trainers have 4-6 Pokémon. A few "gimmick" trainers run 1-2 strong mons above the curve and are usually optional, like PK's Rangers and Tubers. Leaders and bosses have 6, with the ace 1-3 levels above the rest.
- **Variety:** every route mixes archetypes rather than mono-type teams. Examples: rain or sun weather cores, sand and hail, hazard stack (Stealth Rock, Spikes, Toxic Spikes plus phazing), screens plus setup, Baton Pass chain, Trick Room, stall (Toxic, Protect, recovery), status spreaders, doubles spread-move teams, priority and pivot (U-turn, Volt Switch).
- **Allowed:** weather, hazards, screens, stall, Trick Room.
- **Not allowed:**
  - Z-Moves, Dynamax and Tera;
  - Mega Evolution before Brawly (see "Mega Evolution" below);
  - terrain of any kind: no Surge abilities, terrain moves or Seed Sower;
  - Aurora Veil, and other moves and mechanics after Gen 6;
  - Gen 7+ Pokémon, items and abilities on trainers.
- **Terrain config:** `B_THUNDERSTORM_TERRAIN` is TRUE right now, so Route 119's storm would create Electric Terrain. It will be set to FALSE.

## Mega Evolution (from Split 4 on)

Megas unlock after the third badge (Brawly). All Gen 6 Megas are in scope.

- **Player access:** the Mega Ring (`ITEM_MEGA_RING`) is given right after Brawly, for example by Steven. Mega Stones are placed from Split 4 on: about 2-4 per split, as hidden items, boss rewards and post-gym gifts. No Mega Stones exist before then.
- **Trainers:** at most one Mega per team, as the game itself enforces.
- **Who gets one:**
  - Cap bosses (rival, Wally, admins, Maxie and Archie, leaders, Elite Four, Champion) have a Mega from Split 4 on.
  - Regular trainers almost never do: at most 1-2 per split, usually an optional or Ace Trainer fight. Run & Bun does the same: 0-3 regular Mega teams per split up to Tate & Liza, and 7 in Juan's.
  - Victory Road is the one exception, where Megas are common, as in R&B (19 of its 32 trainers).
- **Balancing around Megas:**
  - A Mega counts as the team's ace. The rest of the team is built to support it: weather setter for Mega Charizard Y or Mega Tyranitar, Trick Room for Mega Camerupt or Mega Mawile, hazards ahead of Mega Gyarados, and so on. The level cap still comes from the boss's highest level.
  - A team with a Mega gives its other Pokémon weaker items or slightly lower levels (1-2 under the Mega), so the Mega is the threat rather than six maxed Pokémon.
  - The strongest Megas (Mega Mewtwo, Mega Rayquaza, Mega Salamence, Mega Metagross, Mega Kangaskhan, Mega Lucario, Mega Gengar) are kept for Split 8 and later, mostly the Elite Four and Champion.
  - Player Mega Stones follow the same order: weaker Megas early (Mega Ampharos, Mega Manectric, Mega Absol, Mega Sableye), strong ones late.
  - The PK-style split sheets will mark a Mega on the card (the stone shows as its held item), so it's easy to see which teams have one.

## 5. Delivery order

1. Level caps and configs (one change you can test right away).
2. Split 4 teams. You review them on the PK-style split sheet.
3. Splits 5, 6, 7, 8 and 9, one at a time, each rebuilt into the docs and built into the ROM before the next.

## 6. Open questions

1. Should Splits 1-3 get about 60 extra trainers to match PK's density, or stay as they are?
2. Should Glacia (Meteor Falls) and Drake (Route 128) be mandatory, or optional with a reward like PK's superbosses? Optional bosses don't set a cap.
