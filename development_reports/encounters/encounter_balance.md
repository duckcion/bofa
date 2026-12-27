# Encounter balance

## What this is

Every wild table from Littleroot to the postgame. **191 tables were written; 45 are your own tables and were left as they are** (Splits 1-3 grass and rods, plus the six custom areas).
297 of the 312 non-legendary families are in the wild, and 646 of 721 Pokemon can be had before the Elite Four.

- One encounter per named place, whole-family Dupes Clause, only #001-721, no wild legendaries, Megas or regional forms.
- Wild levels sit under the next cap, so nothing you catch breaks the level rules.
- Weak Pokemon fill the common slots only where they have a job; the strongest families sit at 1-5%.
- The table's top level is on chosen slots only, so Repel is a real tool from Split 4 on without handing out the strongest Pokemon.

## Tiers

A tier is the family's best stage: base stats in BOFA, the abilities a wild one can really have, its attacking stat and its Speed, then hand corrections where that misleads (movepool, typing, late evolution).

| Where | S | A | B | C | D |
|---|---|---|---|---|---|
| Your target | 5% | 20% | 40% | 30% | 5% |
| Whole game | 2% | 21% | 45% | 29% | 4% |
| New tables | 2% | 20% | 45% | 30% | 4% |
| Your tables | 4% | 25% | 41% | 27% | 3% |
| Split 1 | 1% | 16% | 36% | 41% | 6% |
| Split 2 | 0% | 37% | 41% | 16% | 6% |
| Split 3 | 0% | 8% | 67% | 25% | 0% |
| Split 4 | 0% | 20% | 45% | 32% | 2% |
| Split 5 | 5% | 13% | 42% | 36% | 4% |
| Split 6 | 1% | 23% | 48% | 27% | 1% |
| Split 7 | 1% | 27% | 43% | 25% | 4% |
| Split 8 | 4% | 18% | 44% | 33% | 1% |
| Victory Road | 2% | 17% | 47% | 24% | 10% |
| Postgame | 1% | 12% | 26% | 10% | 52% |
| Grass / cave | 4% | 22% | 50% | 20% | 5% |
| Surf | 1% | 23% | 42% | 31% | 3% |
| Good Rod | 1% | 18% | 34% | 44% | 2% |
| Rock Smash | 0% | 0% | 81% | 11% | 7% |

## Simulation (10,000 runs for each player type)

This simulates **which Pokemon a Nuzlocke player ends up with**. It does not simulate battles.

- **Casual**: takes each place as soon as it opens, with a random method there.
- **Planner**: picks the method, floor and Repel lead with the best average tier, and saves a place when a clearly better table opens there within two splits.
- Every place is caught with no failures, so real runs own fewer Pokemon than this.

| Split | Owned (casual / planner) | Average new tier value, 1-5 | Has an S family | Intimidate | Speed control | Type immunities |
|---|---|---|---|---|---|---|
| 1 | 12 / 12 | 2.82 / 3.0 | 20.9% / 20.0% | 12.6% / 10.3% | 96.1% / 96.0% | 3.5 / 3.8 |
| 2 | 19 / 19 | 3.11 / 3.3 | 20.9% / 20.0% | 34.4% / 57.5% | 100.0% / 100.0% | 4.5 / 4.8 |
| 3 | 26 / 26 | 2.86 / 3.01 | 21.8% / 23.1% | 61.1% / 82.3% | 100.0% / 100.0% | 7.7 / 8.0 |
| 4 | 36 / 36 | 3.05 / 3.31 | 31.5% / 100.0% | 78.0% / 84.0% | 100.0% / 100.0% | 8.0 / 8.0 |
| 5 | 44 / 44 | 2.96 / 3.22 | 67.2% / 100.0% | 81.7% / 84.8% | 100.0% / 100.0% | 8.0 / 8.0 |
| 6 | 54 / 54 | 2.95 / 3.17 | 70.7% / 100.0% | 84.4% / 85.3% | 100.0% / 100.0% | 8.0 / 8.0 |
| 7 | 67 / 68 | 3.22 / 3.51 | 100.0% / 100.0% | 91.3% / 86.2% | 100.0% / 100.0% | 8.0 / 8.0 |
| 8 | 83 / 86 | 3.08 / 3.14 | 100.0% / 100.0% | 98.4% / 92.6% | 100.0% / 100.0% | 8.0 / 8.0 |

Weak pools (average under 2.4): 0.7% at worst. Lopsided strong pools (over half S or A): 4.7% at worst.

**Weather control is 0% in every split, by your own rule:** `tools/learnset_helpers/teachable.py` stops every Pokemon learning Rain Dance, Sunny Day, Sandstorm and Hail, and no species has a weather ability. The TMs for three of them are still in the game and teach nobody.

## Boss coverage

A **viable answer** beats at least half the boss's team one-on-one, or beats the ace and a third of the team. It is a damage estimate from full HP at the level cap with average IVs, no EVs and no held item, using the family's best stage at that point, its better wild ability, and level-up moves plus TMs you can already have. It ignores switching, hazards, status, setup moves, doubles and the AI, so read it as "has the tools", not "wins".

| Boss | Families that answer | At least one (casual / planner) | At least three (casual / planner) | Average answers owned |
|---|---|---|---|---|
| Rival (Petalburg Coast) (cap 14) | 162 | 100.0% / 100.0% | 98.4% / 100.0% | 5.3 / 5.4 |
| Norman (cap 17) | 77 | 100.0% / 100.0% | 68.7% / 100.0% | 3.1 / 4.8 |
| Sidney (Route 116) (cap 24) | 92 | 100.0% / 100.0% | 93.0% / 97.5% | 4.5 / 4.8 |
| Roxanne (cap 26) | 87 | 100.0% / 100.0% | 99.6% / 99.9% | 7.1 / 6.4 |
| Archie (Route 106) (cap 32) | 90 | 100.0% / 100.0% | 100.0% / 100.0% | 8.2 / 8.9 |
| Brawly & Phoebe (cap 35) | 40 | 100.0% / 100.0% | 76.8% / 100.0% | 3.4 / 4.0 |
| Rival (Route 110) (cap 41) | 104 | 100.0% / 100.0% | 100.0% / 100.0% | 11.4 / 11.7 |
| Wally (Mauville) (cap 44) | 47 | 100.0% / 100.0% | 89.9% / 99.9% | 4.4 / 6.4 |
| Wattson (cap 47) | 75 | 100.0% / 100.0% | 99.8% / 99.7% | 7.8 / 6.8 |
| Maxie (Mt Chimney) (cap 54) | 89 | 100.0% / 100.0% | 100.0% / 100.0% | 17.4 / 17.2 |
| Glacia (Frostveil) (cap 56) | 166 | 100.0% / 100.0% | 100.0% / 100.0% | 23.1 / 25.2 |
| Flannery (cap 58) | 63 | 100.0% / 100.0% | 100.0% / 100.0% | 9.3 / 11.4 |
| Rival (Route 119) (cap 66) | 97 | 100.0% / 100.0% | 100.0% / 100.0% | 14.1 / 15.9 |
| Winona (cap 70) | 100 | 100.0% / 100.0% | 100.0% / 100.0% | 16.9 / 20.9 |
| Maxie (Magma Hideout) (cap 80) | 43 | 100.0% / 100.0% | 100.0% / 100.0% | 14.0 / 15.7 |
| Tate & Liza (cap 86) | 124 | 100.0% / 100.0% | 100.0% / 100.0% | 24.3 / 28.0 |
| Drake (Dragontide) (cap 90) | 97 | 100.0% / 100.0% | 100.0% / 100.0% | 30.8 / 36.4 |
| Juan (cap 92) | 60 | 100.0% / 100.0% | 100.0% / 100.0% | 11.2 / 15.5 |
| Archie (Seafloor) (cap 96) | 79 | 100.0% / 100.0% | 100.0% / 100.0% | 18.4 / 23.1 |
| Wally (Victory Road) (cap 97) | 98 | 100.0% / 100.0% | 100.0% / 100.0% | 22.1 / 26.8 |
| Sidney (League) (cap 100) | 47 | 100.0% / 100.0% | 100.0% / 100.0% | 11.1 / 14.9 |
| Phoebe (League) (cap 100) | 43 | 100.0% / 100.0% | 100.0% / 100.0% | 9.9 / 13.3 |
| Glacia (League) (cap 100) | 84 | 100.0% / 100.0% | 100.0% / 100.0% | 29.0 / 32.7 |
| Drake (League) (cap 100) | 30 | 100.0% / 100.0% | 100.0% / 100.0% | 9.3 / 12.5 |
| Champion Garett (cap 100) | 71 | 100.0% / 100.0% | 100.0% / 100.0% | 19.4 / 22.9 |

Brawly & Phoebe counts both teams together (six Pokemon), but you fight them as doubles, so their row is the harshest. The Elite Four and Champion are checked at level 100, with everything you can own by Split 8.

## Strongest and weakest by split

| Split | Best families first found here | Weakest |
|---|---|---|
| Split 1 | Growlithe, Tepig, Absol, Vulpix, Azurill, Sandile | Caterpie, Delibird, Sunkern, Bidoof |
| Split 2 | Timburr, Turtwig, Shroomish, Magnemite, Bulbasaur, Squirtle | Chingling, Foongus, Paras, Wurmple |
| Split 3 | Beldum, Flabébé, Gastly, Duskull, Druddigon, Rufflet | Carbink, Shuckle, Seel, Spearow |
| Split 4 | Elekid, Lillipup, Ralts, Shinx, Magikarp, Togepi | Volbeat, Plusle, Bonsly, Minun |
| Split 5 | Bagon, Swinub, Larvesta, Rhyhorn, Machop, Fennekin | Zangoose, Diglett, Rattata, Cubone |
| Split 6 | Dratini, Gible, Totodile, Tynamo, Piplup, Mudkip | Taillow, Ditto, Zigzagoon, Luvdisc |
| Split 7 | Larvitar, Goomy, Munchlax, Tympole, Murkrow, Solosis | Furfrou, Wynaut, Smeargle, Kricketot |
| Split 8 | Deino, Axew, Noibat | - |
| Victory Road | nothing new, only better odds | - |
| Postgame | Unown | - |

## Families that answer the most bosses

Slakoth (22 of 25), Lillipup (22 of 25), Sawk (21 of 25), Totodile (21 of 25), Throh (19 of 25), Druddigon (19 of 25), Eevee (19 of 25), Archen (18 of 25), Magikarp (18 of 25), Durant (17 of 25), Tyrunt (17 of 25), Heracross (17 of 25), Wailmer (17 of 25), Sandile (16 of 25), Bouffalant (16 of 25).

## Abilities in the wild

Chance that a random wild Pokemon has it (hidden abilities never appear in the wild): Intimidate 2.2%, Levitate 4.3%, Sturdy 1.3%, Technician 0.4%, Magic Guard 1.2%, Regenerator 0.0%, Speed Boost 0.1%, Huge Power 1.8%, Pure Power 0.1%, Prankster 0.1%, Moxie 0.1%, Swift Swim 14.5%, Chlorophyll 1.5%.

## Recommended changes (not made)

These touch your own tables or systems outside wild encounters, so they are left for you to decide.

1. **Petalburg City Good Rod is 100% Marill.** Everyone can have a Huge Power Pokemon for certain. It is not game-breaking (it beats 2 of Norman's 6 in the damage check), but the rod there has no variety.
2. **Split 3 grass is mostly middling** (about 9% A tier), right before Brawly & Phoebe, the boss with the fewest answers. Raising a Granite Cave or Dewford rare from 3% to 8% could help; that change was not simulated.
3. **Viridian Forest has only 4 families**, below your 6 to 10 target.
4. **Happiny, Chansey and Blissey can't be obtained, on purpose.**
5. **The weather TMs teach nobody.** Either remove the TMs or allow a few Pokemon to learn them.
6. **Dragontide Isle hands everyone a pseudo-legendary** (choice of Axew, Deino or Gible at level 70), whatever happened earlier.
7. **Sea families repeat.** 123 surf and rod tables share 56 families, so many appear in 5 to 10 places instead of your 1 to 4.

## Your surf and rod tables that changed

Surf only opens in Split 6, but these were at level 30-35. Their Pokemon are kept, with a few slots reordered, and the levels now fit: **Route 105 (surf, rod), Route 106, Route 117, Dewford Town and Petalburg Coast (surf)**.
Honeywind Meadow and Galecrest Cliffs surf and rods had one or two families each and were redesigned. All other changed tables were still the original Emerald ones.

## Facts that differ from the brief

- Level caps are the game's real ones: Norman 17, Sidney 24, Roxanne 26, Archie 32, Brawly & Phoebe 35, Wattson 47, Flannery 58, Winona 70, Tate & Liza 86, Juan 92.
- No Pokemon sets weather, by ability or by move. Hidden abilities never appear in the wild.
- Surf comes after Flannery, so every surf table belongs to Split 6 or later. Dive and Waterfall are Split 8.
- The Super Rod is still given in Mossdeep. Its slots repeat the Good Rod fish, so it changes nothing.
- Verdanturf, Fallarbor, Lavaridge and Fortree have no wild encounters. Mt. Chimney has none either. Mauville City's water and Scorched Slab had none and now do.
