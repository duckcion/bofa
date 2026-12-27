"""Write the encounter documents into development_reports/encounters/ from the live game data and a simulation result.
    python -I tools/encounters/sim.py 10000 sim.json ; python -I tools/encounters/reports.py sim.json"""
import csv, json, os, sys
from collections import Counter, defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import families as F, design as D, sim as S

OUT = os.path.join(F.ROOT, "development_reports", "encounters")
SIM = json.load(open(sys.argv[1]))
CAP = {1: 17, 2: 26, 3: 35, 4: 47, 5: 58, 6: 70, 7: 86, 8: 96, 9: 100, 10: 100}
SPLIT = {**{i: f"Split {i}" for i in range(1, 9)}, 9: "Victory Road", 10: "Postgame"}
METHOD = {"land_mons": "Grass / cave", "water_mons": "Surf", "fishing_mons": "Good Rod", "rock_smash_mons": "Rock Smash"}
PLACE = lambda m: " ".join(w if w in ("1F", "2F", "3F", "4F", "5F", "6F", "B1F", "B2F", "1R", "2R", "3R") else w.title() for w in m.replace("MAP_", "").replace("ROUTE", "ROUTE_").replace("__", "_").split("_")).strip()
TAB = S.tables()
MU = S.matchups()
ANS = {b: {n for n, r in MU[b].items() if S.is_answer(r)} for b in MU}
USER = {(m, k) for m, k, *_ in TAB} - set(D.parse())
TR = {s: S.traits(s, CAP[s]) for s in range(1, 11)}
WALL = {"MOVE_WILL_O_WISP", "MOVE_LEECH_SEED", "MOVE_RECOVER", "MOVE_ROOST", "MOVE_WISH", "MOVE_SOFT_BOILED", "MOVE_SYNTHESIS", "MOVE_SLACK_OFF", "MOVE_MOONLIGHT"}
ROLE = [("MOVE_FAKE_OUT", "Fake Out"), ("MOVE_FOLLOW_ME", "redirection"), ("MOVE_RAGE_POWDER", "redirection"), ("MOVE_STEALTH_ROCK", "Stealth Rock"), ("MOVE_SPORE", "sleep (Spore)"),
        ("MOVE_WILL_O_WISP", "burns"), ("MOVE_THUNDER_WAVE", "paralysis"), ("MOVE_TAILWIND", "Tailwind"), ("MOVE_STICKY_WEB", "Sticky Web"), ("MOVE_TRICK_ROOM", "Trick Room"),
        ("MOVE_RAPID_SPIN", "Rapid Spin"), ("MOVE_LEECH_SEED", "Leech Seed"), ("MOVE_EXTREME_SPEED", "strong priority"), ("MOVE_MACH_PUNCH", "priority"), ("MOVE_SUCKER_PUNCH", "priority"),
        ("MOVE_AQUA_JET", "priority"), ("MOVE_BULLET_PUNCH", "priority"), ("MOVE_ICE_SHARD", "priority"), ("MOVE_SHADOW_SNEAK", "priority")]


def upcoming(s, n=3):
    return [b for b in S.BOSSES if b[1] >= s][:n]


_why = {}


def purpose(n, s):
    if (n, s) in _why:
        return _why[n, s]
    good = [b[0] for b in S.BOSSES if s <= b[1] <= s + 1 and n in ANS[b[0]]]
    ms = S.members(n, CAP[s], min(s, 8))
    out = []
    if good:
        out.append("answer to " + ", ".join(good[:3]))
    elif later := [b[0] for b in S.BOSSES if b[1] > s + 1 and n in ANS[b[0]]]:
        out.append("long-term: " + ", ".join(later[:2]))
    t = TR[s][n]
    if t["intim"]:
        out.append("Intimidate" + ("" if t["intim"] == 1 else f" ({t['intim']:.0%} of them)"))
    if t["immune"]:
        out.append("immune to " + "/".join(sorted(t["immune"])))
    pool = set().union(*(S.movepool(m, CAP[s], min(s, 8)) for m in ms))
    out += list(dict.fromkeys(v for k, v in ROLE if k in pool))[:2]
    if any(F.BASE[m] + "_MEGA" in F.SP or F.BASE[m] + "_MEGA_X" in F.SP for m in F.FAM[n]):
        out.append("has a Mega")
    _why[n, s] = "; ".join(out) or "team filler, type coverage"
    return _why[n, s]


def evo_text(ev):
    k, a = ev[0], ev[1]
    nice = a.replace("ITEM_", "").replace("MOVE_", "").replace("MAPSEC_", "").replace("MAP_", "").replace("SPECIES_", "").replace("_", " ").title()
    if k.startswith("EVO_LEVEL"):
        x = k[9:].strip("_").replace("_", " ").lower()
        return f"level {a}" + (f" ({x})" if x and x not in ("ninjask",) else "")
    if k.startswith("EVO_ITEM"):
        w = S.item_split(a)
        return nice + (f" (from Split {w})" if w <= 8 else " (Victory Road or later)" if w == 9 else " (NOT in the game)")
    return {"EVO_MOVE": f"knowing {nice}", "EVO_FRIENDSHIP": "high friendship", "EVO_MAPSEC": f"level up in {nice}", "EVO_SPECIFIC_MAP": f"level up in {nice}",
            "EVO_SPECIFIC_MON_IN_PARTY": f"level up with {nice} in the party", "EVO_BEAUTY": "beauty 170"}.get(k, k)


def reach(n, s):
    """First split this stage can exist if its family is first met in split s (99: never)."""
    if n not in F.PARENT or n in WILDAT and WILDAT[n] <= s:
        return s
    p = F.PARENT[n][0]
    a = reach(p, max(s, WILDAT.get(p, s) if p not in F.PARENT else s))
    for q in range(a, 11):
        if any(S.evolve_ok(ev, CAP[q], min(q, 8), F.BASE[p]) for ev in F.METHODS[n]):
            return min(q, WILDAT.get(n, 99))
    return WILDAT.get(n, 99)


def write(name, text):
    with open(os.path.join(OUT, name), "w", encoding="utf-8", newline="\n") as f:
        f.write(text.rstrip() + "\n")


NORMAN_MARILL = MU["Norman"][F.root(184)]
WT = [{F.root(F.dexnum(a)) for a, *_ in r} for m, k, s, r in TAB if k in ("water_mons", "fishing_mons")]
RECS = f"""
## Recommended changes (not made)

These touch your own tables or systems outside wild encounters, so they are left for you to decide.

1. **Petalburg City Good Rod is 100% Marill.** Everyone can have a Huge Power Pokemon for certain. It is not game-breaking (it beats {NORMAN_MARILL[0]} of Norman's {NORMAN_MARILL[2]} in the damage check), but the rod there has no variety.
2. **Split 3 grass is mostly middling** (about 9% A tier), right before Brawly & Phoebe, the boss with the fewest answers. Raising a Granite Cave or Dewford rare from 3% to 8% could help; that change was not simulated.
3. **Viridian Forest has only 4 families**, below your 6 to 10 target.
4. **Happiny, Chansey and Blissey can't be obtained, on purpose.**
5. **The weather TMs teach nobody.** Either remove the TMs or allow a few Pokemon to learn them.
6. **Dragontide Isle hands everyone a pseudo-legendary** (choice of Axew, Deino or Gible at level 70), whatever happened earlier.
7. **Sea families repeat.** {len(WT)} surf and rod tables share {len(set().union(*WT))} families, so many appear in 5 to 10 places instead of your 1 to 4.

## Your surf and rod tables that changed

Surf only opens in Split 6, but these were at level 30-35. Their Pokemon are kept, with a few slots reordered, and the levels now fit: **Route 105 (surf, rod), Route 106, Route 117, Dewford Town and Petalburg Coast (surf)**.
Honeywind Meadow and Galecrest Cliffs surf and rods had one or two families each and were redesigned. All other changed tables were still the original Emerald ones.

## Facts that differ from the brief

- Level caps are the game's real ones: Norman 17, Sidney 24, Roxanne 26, Archie 32, Brawly & Phoebe 35, Wattson 47, Flannery 58, Winona 70, Tate & Liza 86, Juan 92.
- No Pokemon sets weather, by ability or by move. Hidden abilities never appear in the wild.
- Surf comes after Flannery, so every surf table belongs to Split 6 or later. Dive and Waterfall are Split 8.
- The Super Rod is still given in Mossdeep. Its slots repeat the Good Rod fish, so it changes nothing.
- Verdanturf, Fallarbor, Lavaridge and Fortree have no wild encounters. Mt. Chimney has none either. Mauville City's water and Scorched Slab had none and now do.
"""
EXPLOITS = """## Exploits to know about

- **Endless Candy + Repel**: any lead can sit at the exact level. The tables put mid-tier Pokemon on the Repel slots for this reason; the S-tier ones are never on them in the new tables.
- **Dragontide Isle grass and Moonfen Mire** use one Pokemon per level, so Repel is much stronger there (see the table above).
- **Lead abilities work as in recent games**: Magnet Pull and Static pull Steel and Electric types, Flash Fire pulls Fire, Storm Drain pulls Water, Harvest pulls Grass, Synchronize copies natures.
- **Floors of one cave can differ** (Mt. Pyre, Safari Zone, Shoal Cave, Meteor Falls). Walk to the floor you want before your first encounter.
- **Trades, gifts and your starter** don't use up a place, so they are free extra families.
"""
os.makedirs(OUT, exist_ok=True)
# ---------------------------------------------------------------- wild_encounters_master.csv
WILDAT, first, places = {}, {}, defaultdict(set)
for m, k, s, r in sorted(TAB, key=lambda t: t[2]):
    for a, lo, hi, p in r:
        n = F.dexnum(a)
        WILDAT[n] = min(s, WILDAT.get(n, 99))
        first.setdefault(F.root(n), (s, m, k))
        places[F.root(n)].add(S.SECT.get(m) or m)
with open(os.path.join(OUT, "wild_encounters_master.csv"), "w", encoding="utf-8-sig", newline="") as f:
    w = csv.writer(f)
    w.writerow(["Location", "Map ID", "Encounter method", "Floor/subarea", "Slot", "Pokemon", "Dex number", "Min level", "Max level", "Probability", "Family", "Tier", "Earliest split",
                "Strategic purpose", "Table designed by"])
    for m, k, s, r in sorted(TAB, key=lambda t: (t[2], t[0], t[1])):
        sec = PLACE(S.SECT.get(m) or m)
        for i, (a, lo, hi, p) in enumerate(r):
            n = F.dexnum(a)
            ro = F.root(n)
            w.writerow([sec, m, METHOD[k], PLACE(m), i + (2 if k == "fishing_mons" else 0), F.name_of(n), n, lo, hi, f"{p}%", F.name_of(ro), F.TIER[ro], SPLIT[s], purpose(ro, s),
                        "kept (yours)" if (m, k) in USER else "new"])

# ---------------------------------------------------------------- pokemon_availability.csv
G = {}
for s, names in S.GIFT:
    for x in names:
        G.setdefault(F.root(F.dexnum(F.const_of(x))), (s, x.replace("_Normal", "")))
GHOW = {"Chikorita": "starter choice", "Cyndaquil": "starter choice", "Totodile": "starter choice", "Geodude": "trade, Petalburg City", "Rhyhorn": "trade, Petalburg City", "Amaura": "Sail Fossil, Oceanic Museum",
        "Tyrunt": "Jaw Fossil, Oceanic Museum", "Skorupi": "gift, Granite Shore", "Togepi": "gift, Lavaridge", "Elekid": "gift, Lavaridge", "Magby": "gift, Lavaridge",
        "Lillipup": "gift, Petalburg City", "Glameow": "gift, Petalburg City", "Buneary": "gift, Petalburg City", "Ponyta": "ranch egg, Route 117", "Tauros": "ranch egg, Route 117", "Bouffalant": "ranch egg, Route 117", "Stantler": "ranch egg, Route 117", "Ducklett": "ranch egg, Route 117", "Torchic": "ranch egg, Route 117", "Swinub": "ranch egg, Route 117", "Girafarig": "ranch egg, Route 117", "Miltank": "ranch egg, Route 117", "Kangaskhan": "ranch egg, Route 117",
        "Eevee": "optional boss Royce, Mauville City", "Beldum": "gift (Metang), Mossdeep", "Castform": "gift, Weather Institute", "Axew": "gift, Dragontide Isle",
        "Deino": "gift, Dragontide Isle", "Gible": "gift, Dragontide Isle"}
STATIC = {352: "static, Route 120", 100: "static, New Mauville", 442: "static, Hollowbrook Cemetery", 185: "static, Battle Frontier (postgame)",
          377: "static", 378: "static", 379: "static", 382: "static", 383: "static", 384: "static"}
FOSSIL_GONE = {F.root(x) for x in F.FOSSIL} - {696, 698}     # no fossil is wild (user's rule); Tyrunt and Amaura come from gifts
rows, lost = [], []
for n in range(1, 722):
    ro = F.root(n)
    leg = ro in F.LEGEND
    src = []
    if ro in first and not leg:
        src.append("wild")
    if ro in G:
        src.append(GHOW[G[ro][1]])
    src += [STATIC[x] for x in F.FAM[ro] if x in STATIC]
    ev = "; or ".join(evo_text(e) for e in F.METHODS.get(n, [])) or "base stage"
    s0 = min([first[ro][0]] if ro in first else [99], default=99)
    s0 = min(s0, G[ro][0]) if ro in G else s0
    q = reach(n, s0) if s0 < 99 else 99
    if n == 113 and 113 in WILDAT:
        q = WILDAT[113]
    why = ""
    if leg:
        why = "legendary or mythical: never wild" + ("; static encounter in the story or after it" if n in STATIC else "")
    elif q == 99:
        why = "its base stage is wild, but the evolution can't be done: " + ev if s0 < 99 else "no source"
        if n in (113, 242, 440) or F.root(n) in FOSSIL_GONE:
            why = "not available to the player, on purpose"
        lost.append((F.name_of(n), why))
    loc = f"{PLACE(first[ro][1])} ({METHOD[first[ro][2]]})" if ro in first and not leg and first[ro][0] <= s0 else GHOW[G[ro][1]] if ro in G and not leg else ""
    rows.append([n, F.name_of(n), F.name_of(ro), F.TIER[ro] if not leg else "-", loc, SPLIT[q] if q < 99 else "", ", ".join(dict.fromkeys(src)) or "none", ev,
                 "yes" if q <= 9 else "no", len(places.get(ro, ())) if not leg else 0, why])
with open(os.path.join(OUT, "pokemon_availability.csv"), "w", encoding="utf-8-sig", newline="") as f:
    w = csv.writer(f)
    w.writerow(["Dex number", "Pokemon", "Family", "Tier", "Family's earliest location", "This stage from", "Sources", "How this stage is reached", "Available before Elite Four", "Number of locations",
                "Why unavailable"])
    w.writerows(rows)
AV = Counter(r[8] for r in rows)


# ---------------------------------------------------------------- per-location sheet
def score(n, s):
    return F.VALUE[F.TIER[n]] + .35 * sum(n in ANS[b[0]] for b in upcoming(s))


secs = defaultdict(list)
for m, k, s, r in TAB:
    key = next((i for i, x in enumerate(secs[S.SECT.get(m) or m]) if x[1] == k and x[3] == r), None)
    if key is None:
        secs[S.SECT.get(m) or m].append([[m], k, s, r])
    else:
        secs[S.SECT.get(m) or m][key][0].append(m)
doc = ["# Wild encounters by location", "", "Built from the live game data by `tools/encounters/reports.py`. Odds are exact. \"Answer to\" means the family passes the 1-on-1 damage check "
       "described in `encounter_balance.md`; no battles were simulated.", "", "**Repel odds** assume a lead at the table's top level (the Endless Candy makes that easy).", ""]
REPEL = []
for sec, tabs in sorted(secs.items(), key=lambda kv: (min(t[2] for t in kv[1]), kv[0])):
    fam = {F.root(F.dexnum(a)): t[2] for t in tabs for a, *_ in t[3]}
    s0 = min(t[2] for t in tabs)
    doc += [f"## {PLACE(sec)}", "", f"Opens in **{SPLIT[s0]}**. {len(fam)} families in all, one encounter for the whole place." + (" More tables open later: " +
            ", ".join(sorted({f'{METHOD[t[1]]} in {SPLIT[t[2]]}' for t in tabs if t[2] > s0})) + "." if any(t[2] > s0 for t in tabs) else ""), ""]
    for ms, k, s, r in sorted(tabs, key=lambda t: (t[2], t[1])):
        odds, lv = Counter(), defaultdict(set)
        for a, lo, hi, p in r:
            odds[F.dexnum(a)] += p
            lv[F.dexnum(a)] |= {lo, hi}
        top = max(hi for _, _, hi, _ in r)
        kept = [(F.dexnum(a), p) for a, lo, hi, p in r if hi == top]
        tot = sum(p for _, p in kept)
        flat = tot >= 99.9 or k == "fishing_mons"
        rep = Counter()
        for n, p in kept:
            rep[n] += 100 * p / tot
        subs = ", ".join(PLACE(m) for m in ms) if len(tabs) > 1 or len(ms) > 1 else ""
        doc += [f"**{METHOD[k]}{' - ' + subs if subs else ''}** ({SPLIT[s]}{', your table, unchanged' if (ms[0], k) in USER else ''})", "",
                "| Pokemon | Level | Chance | Tier | Why catch it |" if flat else "| Pokemon | Level | Chance | With Repel | Tier | Why catch it |", "|---|---|---|---|---|" + ("" if flat else "---|")]
        for n, p in odds.most_common():
            ro = F.root(n)
            l = f"{min(lv[n])}-{max(lv[n])}" if len(lv[n]) > 1 else str(min(lv[n]))
            doc.append(f"| {F.name_of(n)} | {l} | {p}% | " + ("" if flat else (f"{rep[n]:.0f}% | " if rep[n] else "- | ")) + f"{F.TIER[ro]} | {purpose(ro, s)} |")
            if not flat and rep[n] >= 25 and F.TIER[ro] in "SA":
                REPEL.append((s, PLACE(ms[0]), METHOD[k], F.name_of(n), p, rep[n]))
        doc.append("")
    order = sorted(fam, key=lambda n: -score(n, fam[n]))
    bc = [n for n in order if F.TIER[n] in "BC"]
    doc += [f"Best: **{F.name_of(order[0])}**. Most underrated: **{F.name_of((bc or order[1:] or order)[0])}**. Weakest: **{F.name_of(order[-1])}**.", ""]
write("encounter_tables.md", "\n".join(doc))

# ---------------------------------------------------------------- encounter_balance.md
share, mine, user = defaultdict(Counter), Counter(), Counter()
for m, k, s, r in TAB:
    for a, lo, hi, p in r:
        t = F.TIER[F.root(F.dexnum(a))]
        for c in (share["all"], share[s], share[METHOD[k]], user if (m, k) in USER else mine):
            c[t] += p
pc = lambda c: " | ".join(f"{100 * c[t] / sum(c.values()):.0f}%" for t in "SABCD")
b = [f"""# Encounter balance

## What this is

Every wild table from Littleroot to the postgame. **{len(D.parse())} tables were written; {len(USER)} are your own tables and were left as they are** (Splits 1-3 grass and rods, plus the six custom areas).
{len(first)} of the {sum(n not in F.LEGEND for n in F.FAM)} non-legendary families are in the wild, and {AV['yes']} of 721 Pokemon can be had before the Elite Four.

- One encounter per named place, whole-family Dupes Clause, only #001-721, no wild legendaries, Megas or regional forms.
- Wild levels sit under the next cap, so nothing you catch breaks the level rules.
- Weak Pokemon fill the common slots only where they have a job; the strongest families sit at 1-5%.
- The table's top level is on chosen slots only, so Repel is a real tool from Split 4 on without handing out the strongest Pokemon.

## Tiers

A tier is the family's best stage: base stats in BOFA, the abilities a wild one can really have, its attacking stat and its Speed, then hand corrections where that misleads (movepool, typing, late evolution).

| Where | S | A | B | C | D |
|---|---|---|---|---|---|
| Your target | 5% | 20% | 40% | 30% | 5% |
| Whole game | {pc(share['all'])} |
| New tables | {pc(mine)} |
| Your tables | {pc(user)} |""" + "".join(f"\n| {SPLIT[s]} | {pc(share[s])} |" for s in range(1, 11)) + "".join(f"\n| {v} | {pc(share[v])} |" for v in METHOD.values()),
     f"""
## Simulation ({SIM['runs']:,} runs for each player type)

This simulates **which Pokemon a Nuzlocke player ends up with**. It does not simulate battles.

- **Casual**: takes each place as soon as it opens, with a random method there.
- **Planner**: picks the method, floor and Repel lead with the best average tier, and saves a place when a clearly better table opens there within two splits.
- Every place is caught with no failures, so real runs own fewer Pokemon than this.

| Split | Owned (casual / planner) | Average new tier value, 1-5 | Has an S family | Intimidate | Speed control | Type immunities |
|---|---|---|---|---|---|---|"""]
for s in map(str, range(1, 9)):
    x, y = SIM["plain"]["splits"][s], SIM["routed"]["splits"][s]
    b.append(f"| {s} | {x['owned']:.0f} / {y['owned']:.0f} | {x['new_strength']} / {y['new_strength']} | {x['has_S']}% / {y['has_S']}% | {x['intimidate']}% / {y['intimidate']}% | "
             f"{x['speed']}% / {y['speed']}% | {x['immunities']} / {y['immunities']} |")
b += ["", f"Weak pools (average under 2.4): {max(v['weak'] for v in SIM['plain']['splits'].values())}% at worst. Lopsided strong pools (over half S or A): "
      f"{max(v['strong'] for v in SIM['routed']['splits'].values())}% at worst.", "",
      "**Weather control is 0% in every split, by your own rule:** `tools/learnset_helpers/teachable.py` stops every Pokemon learning Rain Dance, Sunny Day, Sandstorm and Hail, and no species has a "
      "weather ability. The TMs for three of them are still in the game and teach nobody.", "", "## Boss coverage", "",
      "A **viable answer** beats at least half the boss's team one-on-one, or beats the ace and a third of the team. It is a damage estimate from full HP at the level cap with average IVs, no EVs and no held item, "
      "using the family's best stage at that point, its better wild ability, and level-up moves plus TMs you can already have. It ignores switching, hazards, status, setup moves, doubles and the AI, so read it as "
      "\"has the tools\", not \"wins\".", "", "| Boss | Families that answer | At least one (casual / planner) | At least three (casual / planner) | Average answers owned |", "|---|---|---|---|---|"]
for bo in S.BOSSES:
    x, y = SIM["plain"]["bosses"][bo[0]], SIM["routed"]["bosses"][bo[0]]
    b.append(f"| {bo[0]} (cap {bo[2]}) | {x['families']} | {x['one']}% / {y['one']}% | {x['three']}% / {y['three']}% | {x['mean']} / {y['mean']} |")
b += ["", "Brawly & Phoebe counts both teams together (six Pokemon), but you fight them as doubles, so their row is the harshest. The Elite Four and Champion are checked at level 100, with everything you can own by Split 8.", "",
      "## Strongest and weakest by split", "", "| Split | Best families first found here | Weakest |", "|---|---|---|"]
for s in range(1, 11):
    fs = sorted((n for n, v in first.items() if v[0] == s), key=lambda n: (-score(n, min(s, 8)), -F.SCORE[n]))
    b.append(f"| {SPLIT[s]} | {', '.join(F.name_of(n) for n in fs[:6]) or 'nothing new, only better odds'} | {', '.join(F.name_of(n) for n in fs[-4:]) if len(fs) > 9 else '-'} |")
allb = Counter(n for v in ANS.values() for n in v)
ab = Counter()
for m, k, s, r in TAB:
    for a, lo, hi, p in r:
        e = F.SP.get(a) or F.SP.get(F.ALIAS.get(a)) or F.SP[F.BASE[F.dexnum(a)]]
        two = [x[8:].replace("_", " ").title() for x in e["abilities"][:2] if x != "ABILITY_NONE"]
        for x in two:
            ab[x] += p / len(two)
tot = sum(ab.values())
b += ["", "## Families that answer the most bosses", "", ", ".join(f"{F.name_of(n)} ({c} of {len(S.BOSSES)})" for n, c in allb.most_common(15)) + ".", "",
      "## Abilities in the wild", "", "Chance that a random wild Pokemon has it (hidden abilities never appear in the wild): " +
      ", ".join(f"{x} {100 * ab[x] / tot:.1f}%" for x in ("Intimidate", "Levitate", "Sturdy", "Technician", "Magic Guard", "Regenerator", "Speed Boost", "Huge Power", "Pure Power", "Prankster", "Moxie", "Swift Swim", "Chlorophyll")) + ".", ""]
write("encounter_balance.md", "\n".join(b) + RECS)

# ---------------------------------------------------------------- encounter_routing.md
late = []
for sec, tabs in secs.items():
    v = lambda r: sum(F.VALUE[F.TIER[F.root(F.dexnum(a))]] * p for a, lo, hi, p in r) / 100
    s0 = min(t[2] for t in tabs)
    now, then = max(v(t[3]) for t in tabs if t[2] == s0), max(((v(t[3]), t[2], METHOD[t[1]], PLACE(t[0][0])) for t in tabs if t[2] > s0), default=None)
    if then and then[0] > now + .3 and then[1] < 9:
        late.append((then[0] - now, s0, PLACE(sec), now, then))
sure = []
for m, k, s, r in TAB:
    c = Counter()
    for a, lo, hi, p in r:
        c[F.root(F.dexnum(a))] += p
    n, p = c.most_common(1)[0]
    if p >= 60 and s < 10:
        sure.append((s, PLACE(m), METHOD[k], F.name_of(n), p, F.TIER[n]))
rt = ["# Encounter routing", "", "All odds come from the live tables. The one-encounter rule is per named place, so a cave's floors, its water and its rod all share one encounter.", "", "## Repel", "",
      "Repel hides wild Pokemon below your lead's level. From Split 4 on only some slots have the table's top level, so a lead at exactly that level narrows the table. The Endless Candy lets you set the level. "
      "Most of your Splits 1-3 tables use a single level, so Repel does nothing there; the ones with two or three levels (Route 104, Lost Cave, Steven's Room and others) can be narrowed. It never works on rods.", "", "Strong (S or A) Pokemon that Repel lifts to 25% or more:", "",
      "| Split | Place | Method | Pokemon | Normal | With Repel |", "|---|---|---|---|---|---|"]
rt += [f"| {SPLIT[s]} | {p} | {k} | {n} | {a}% | {c:.0f}% |" for s, p, k, n, a, c in sorted(REPEL)]
rt += ["", "## Dupes Clause", "", "- Owning a family removes it from every later table, and its share goes to the rest. Catch common, narrow tables first to clean up the wide ones.",
       "- Sea routes share the same fish, so by Split 8 most of a route's common slots are dupes and the 5%, 4% and 1% slots become likely. This is the main way to reach Lapras and Dratini.",
       "- The trades and gifts count as families too: Geodude or Rhyhorn, Lillipup/Glameow/Buneary, Skorupi, the ranch egg, Eevee, Togepi/Elekid/Magby, Tyrantrum or Aurorus and Metang all remove slots later on.", "", "## Places worth saving", "",
       "The average tier (1 to 5) of the best table when the place opens, against the best one that opens later:", "", "| Place | Opens | Now | Later table | Later |", "|---|---|---|---|---|"]
rt += [f"| {p} | {SPLIT[s]} | {a:.1f} | {t[2]}, {t[3]}, {SPLIT[t[1]]} | {t[0]:.1f} |" for _, s, p, a, t in sorted(late, reverse=True)]
rt += ["", "Saving a place costs you a team member until then. Places with only one table never gain from waiting.", "", "## Grass, surf or rod", "",
       "- Good Rod tables have three families at 60/20/20, so they are the most predictable pick.", "- Surf opens after Flannery (Split 6), for every place at once, including the early towns.",
       "- The Super Rod gives the same families as the Good Rod, so nothing depends on it.", "", "## Near-guaranteed encounters", "", "Families at 60% or more of a table before any Dupes Clause:", "",
       "| Split | Place | Method | Family | Chance | Tier |", "|---|---|---|---|---|---|"]
rt += [f"| {SPLIT[s]} | {p} | {k} | {n} | {c}% | {t} |" for s, p, k, n, c, t in sorted(sure)]
rt += ["", EXPLOITS]
write("encounter_routing.md", "\n".join(rt))
print("before E4:", AV, "| cannot evolve:", lost)
print("REPEL", len(REPEL), [x for x in sorted(REPEL) if x[5] >= 30]); print("SURE A/S", [x for x in sorted(sure) if x[5] in "SA"]); print("LATE", len(late))
print("top boss answers", [(F.name_of(n), c) for n, c in allb.most_common(12)])
