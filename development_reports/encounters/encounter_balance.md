# Encounter balance

## What this is

Every wild table from Littleroot to the postgame. **191 tables were written; 45 are your own tables and were left as they are** (Splits 1-3 grass and rods, plus the six custom areas).
311 of the 312 non-legendary families are in the wild, and 665 of 721 Pokemon can be had before the Elite Four.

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
| New tables | 2% | 20% | 46% | 29% | 4% |
| Your tables | 4% | 25% | 43% | 25% | 3% |
| Split 1 | 1% | 16% | 41% | 36% | 6% |
| Split 2 | 0% | 37% | 41% | 16% | 6% |
| Split 3 | 0% | 9% | 66% | 25% | 0% |
| Split 4 | 0% | 20% | 45% | 32% | 2% |
| Split 5 | 5% | 13% | 43% | 35% | 4% |
| Split 6 | 0% | 23% | 49% | 27% | 1% |
| Split 7 | 1% | 27% | 43% | 25% | 4% |
| Split 8 | 4% | 18% | 44% | 32% | 1% |
| Victory Road | 2% | 17% | 47% | 24% | 10% |
| Postgame | 1% | 7% | 31% | 9% | 52% |
| Grass / cave | 3% | 22% | 50% | 20% | 5% |
| Surf | 1% | 23% | 42% | 31% | 3% |
| Good Rod | 1% | 18% | 35% | 43% | 2% |
| Rock Smash | 0% | 0% | 81% | 11% | 7% |

## Simulation (10,000 runs for each player type)

This simulates **which Pokemon a Nuzlocke player ends up with**. It does not simulate battles.

- **Casual**: takes each place as soon as it opens, with a random method there.
- **Planner**: picks the method, floor and Repel lead with the best average tier, and saves a place when a clearly better table opens there within two splits.
- Every place is caught with no failures, so real runs own fewer Pokemon than this.

| Split | Owned (casual / planner) | Average new tier value, 1-5 | Has an S family | Intimidate | Speed control | Type immunities |
|---|---|---|---|---|---|---|
| 1 | 12 / 12 | 2.88 / 3.07 | 20.2% / 19.5% | 12.3% / 9.8% | 96.2% / 96.5% | 3.5 / 3.8 |
| 2 | 19 / 19 | 3.07 / 3.16 | 20.2% / 19.5% | 21.2% / 14.5% | 100.0% / 100.0% | 4.4 / 4.7 |
| 3 | 26 / 26 | 2.89 / 2.99 | 21.2% / 21.9% | 50.0% / 64.3% | 100.0% / 100.0% | 7.2 / 7.5 |
| 4 | 35 / 34 | 2.85 / 3.04 | 22.7% / 21.9% | 64.5% / 67.7% | 100.0% / 100.0% | 7.7 / 8.0 |
| 5 | 42 / 41 | 2.79 / 3.02 | 43.3% / 43.2% | 69.4% / 69.2% | 100.0% / 100.0% | 7.8 / 8.0 |
| 6 | 51 / 51 | 2.87 / 3.08 | 47.3% / 50.4% | 73.5% / 71.9% | 100.0% / 100.0% | 7.8 / 8.0 |
| 7 | 63 / 64 | 3.06 / 3.41 | 62.5% / 83.8% | 84.6% / 74.0% | 100.0% / 100.0% | 7.8 / 8.0 |
| 8 | 80 / 83 | 3.07 / 3.12 | 98.7% / 100.0% | 97.4% / 82.9% | 100.0% / 100.0% | 7.9 / 8.0 |

Weak pools (average under 2.4): 0.1% at worst. Lopsided strong pools (over half S or A): 1.1% at worst.

**Weather control is 0% in every split, by your own rule:** `tools/learnset_helpers/teachable.py` stops every Pokemon learning Rain Dance, Sunny Day, Sandstorm and Hail, and no species has a weather ability. The TMs for three of them are still in the game and teach nobody.

## Boss coverage

A **viable answer** beats at least half the boss's team one-on-one, or beats the ace and a third of the team. It is a damage estimate from full HP at the level cap with average IVs, no EVs and no held item, using the family's best stage at that point, its better wild ability, and level-up moves plus TMs you can already have. It ignores switching, hazards, status, setup moves, doubles and the AI, so read it as "has the tools", not "wins".

| Boss | Families that answer | At least one (casual / planner) | At least three (casual / planner) | Average answers owned |
|---|---|---|---|---|
| Rival (Petalburg Coast) (cap 14) | 162 | 100.0% / 100.0% | 98.7% / 100.0% | 5.3 / 5.4 |
| Norman (cap 17) | 75 | 97.1% / 100.0% | 55.3% / 100.0% | 2.7 / 4.4 |
| Sidney (Route 116) (cap 24) | 90 | 99.5% / 100.0% | 83.7% / 97.4% | 3.9 / 4.7 |
| Roxanne (cap 26) | 86 | 100.0% / 100.0% | 99.1% / 99.5% | 6.3 / 5.6 |
| Archie (Route 106) (cap 32) | 83 | 100.0% / 100.0% | 98.7% / 99.7% | 6.1 / 6.6 |
| Brawly & Phoebe (cap 35) | 36 | 91.5% / 100.0% | 29.5% / 21.1% | 1.9 / 1.9 |
| Rival (Route 110) (cap 41) | 102 | 100.0% / 100.0% | 100.0% / 100.0% | 12.4 / 11.9 |
| Wally (Mauville) (cap 44) | 43 | 100.0% / 100.0% | 98.3% / 100.0% | 5.3 / 6.8 |
| Wattson (cap 47) | 69 | 99.9% / 99.2% | 94.8% / 82.3% | 5.4 / 4.1 |
| Maxie (Mt Chimney) (cap 54) | 86 | 100.0% / 100.0% | 100.0% / 100.0% | 15.4 / 14.8 |
| Glacia (Frostveil) (cap 56) | 163 | 100.0% / 100.0% | 100.0% / 100.0% | 20.8 / 21.4 |
| Flannery (cap 58) | 62 | 100.0% / 100.0% | 99.8% / 100.0% | 7.9 / 8.6 |
| Rival (Route 119) (cap 66) | 96 | 100.0% / 100.0% | 100.0% / 100.0% | 13.4 / 13.5 |
| Winona (cap 70) | 93 | 100.0% / 100.0% | 100.0% / 100.0% | 14.3 / 16.3 |
| Maxie (Magma Hideout) (cap 80) | 40 | 100.0% / 100.0% | 100.0% / 100.0% | 12.9 / 14.5 |
| Tate & Liza (cap 86) | 121 | 100.0% / 100.0% | 100.0% / 100.0% | 19.9 / 24.2 |
| Drake (Dragontide) (cap 90) | 92 | 100.0% / 100.0% | 100.0% / 100.0% | 26.4 / 30.3 |
| Juan (cap 92) | 57 | 100.0% / 100.0% | 100.0% / 100.0% | 8.6 / 11.6 |
| Archie (Seafloor) (cap 96) | 79 | 100.0% / 100.0% | 100.0% / 100.0% | 15.4 / 19.3 |

Brawly & Phoebe counts both teams together (six Pokemon), but you fight them as doubles, so their row is the harshest. The Elite Four is left out because its teams are still the original ones.

## Strongest and weakest by split

| Split | Best families first found here | Weakest |
|---|---|---|
| Split 1 | Growlithe, Tepig, Absol, Vulpix, Azurill, Sandile | Caterpie, Delibird, Sunkern, Bidoof |
| Split 2 | Timburr, Turtwig, Shroomish, Magnemite, Bulbasaur, Squirtle | Chingling, Foongus, Paras, Wurmple |
| Split 3 | Beldum, Flabébé, Duskull, Tyrunt, Gastly, Druddigon | Carbink, Shuckle, Seel, Spearow |
| Split 4 | Elekid, Ralts, Lillipup, Magikarp, Togepi, Staryu | Volbeat, Plusle, Bonsly, Minun |
| Split 5 | Bagon, Swinub, Larvesta, Rhyhorn, Machop, Fennekin | Zangoose, Diglett, Rattata, Cubone |
| Split 6 | Dratini, Gible, Totodile, Archen, Tynamo, Piplup | Taillow, Ditto, Zigzagoon, Luvdisc |
| Split 7 | Larvitar, Goomy, Munchlax, Murkrow, Solosis, Shinx | Furfrou, Wynaut, Smeargle, Kricketot |
| Split 8 | Deino, Axew, Noibat | - |
| Victory Road | nothing new, only better odds | - |
| Postgame | Unown | - |

## Families that answer the most bosses

Druddigon (17 of 19), Totodile (16 of 19), Slakoth (16 of 19), Throh (15 of 19), Heracross (15 of 19), Lillipup (15 of 19), Sawk (14 of 19), Eevee (14 of 19), Hippopotas (14 of 19), Archen (13 of 19), Durant (13 of 19), Tyrunt (13 of 19), Mudkip (13 of 19), Pancham (13 of 19), Magikarp (13 of 19).

## Abilities in the wild

Chance that a random wild Pokemon has it (hidden abilities never appear in the wild): Intimidate 2.1%, Levitate 3.9%, Sturdy 1.4%, Technician 0.4%, Magic Guard 1.2%, Regenerator 0.0%, Speed Boost 0.1%, Huge Power 1.8%, Pure Power 0.1%, Prankster 0.1%, Moxie 0.1%, Swift Swim 14.7%, Chlorophyll 1.5%.

## Recommended changes (not made)

These touch your own tables or systems outside wild encounters, so they are left for you to decide.

1. **Petalburg City Good Rod is 100% Marill.** Everyone can have a Huge Power Pokemon for certain. It is not game-breaking (it beats 2 of Norman's 6 in the damage check), but the rod there has no variety.
2. **Split 3 grass is mostly middling** (about 9% A tier), right before Brawly & Phoebe, the boss with the fewest answers. Raising a Granite Cave or Dewford rare from 3% to 8% could help; that change was not simulated.
3. **Viridian Forest has only 4 families**, below your 6 to 10 target.
4. **Happiny can't evolve**: there is no Oval Stone. Chansey is wild instead, so Blissey is still available.
5. **The weather TMs teach nobody.** Either remove the TMs or allow a few Pokemon to learn them.
6. **Dragontide Isle hands everyone a pseudo-legendary** (choice of Axew, Deino or Gible at level 70), whatever happened earlier.
7. **Sea families repeat.** 123 surf and rod tables share 59 families, so many appear in 5 to 10 places instead of your 1 to 4.
8. **The Elite Four teams are still the original ones**, so they are not in the boss check.

## Your surf and rod tables that changed

Surf only opens in Split 6, but these were at level 30-35. Their Pokemon are kept, with a few slots reordered, and the levels now fit: **Route 105 (surf, rod), Route 106, Route 117, Dewford Town and Petalburg Coast (surf)**.
Honeywind Meadow and Galecrest Cliffs surf and rods had one or two families each and were redesigned. All other changed tables were still the original Emerald ones.

## Facts that differ from the brief

- Level caps are the game's real ones: Norman 17, Sidney 24, Roxanne 26, Archie 32, Brawly & Phoebe 35, Wattson 47, Flannery 58, Winona 70, Tate & Liza 86, Juan 92.
- No Pokemon sets weather, by ability or by move. Hidden abilities never appear in the wild.
- Surf comes after Flannery, so every surf table belongs to Split 6 or later. Dive and Waterfall are Split 8.
- The Super Rod is still given in Mossdeep. Its slots repeat the Good Rod fish, so it changes nothing.
- Verdanturf, Fallarbor, Lavaridge and Fortree have no wild encounters. Mt. Chimney has none either. Mauville City's water and Scorched Slab had none and now do.
