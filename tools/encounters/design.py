"""Write the encounter tables in tables.py into src/data/wild_encounters.json.
    python -I tools/encounters/design.py          write
    python -I tools/encounters/design.py --check  only report what would change
Only maps named in tables.py are touched. Running it overwrites hand edits to those tables."""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import families as F, tables as T
PATH = os.path.join(F.ROOT, "src", "data", "wild_encounters.json")
RATES = {"land_mons": [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1], "water_mons": [60, 30, 5, 4, 1], "rock_smash_mons": [60, 30, 5, 4, 1], "fishing_mons": [60, 20, 20]}
ENC_RATE = {"land_mons": 20, "water_mons": 4, "rock_smash_mons": 20, "fishing_mons": 30}
CAVES = ("CAVE", "FALLS", "TOWER", "PYRE_1", "PYRE_2", "PYRE_3", "PYRE_4", "PYRE_5", "PYRE_6", "HIDEOUT", "CAVERN", "VICTORY", "PILLAR", "MAUVILLE_", "FIERY", "UNDERPASS", "SLAB")

# Split of the user's own tables and the custom areas, which tables.py leaves alone. Surf is never before Split 6.
EARLY = {"LITTLEROOT_TOWN": 1, "OLDALE_TOWN": 1, "ROUTE101": 1, "VIRIDIAN_FOREST": 1, "ROUTE102": 1, "ROUTE103": 1, "ROUTE104": 1, "PETALBURG_CITY": 1, "PETALBURG_COAST": 1,
         "TRAINER_GROVE": 1, "PETALBURG_WOODS": 2, "RUSTBORO_CITY": 2, "LOST_CAVE": 2, "ROUTE116": 2, "ROUTE115": 2, "RUSTURF_TUNNEL": 2, "WRAITHWOOD_FOREST": 3, "HOLLOWBROOK": 3,
         "GRANITE_CAVE_1F": 3, "GRANITE_CAVE_B1F": 3, "GRANITE_CAVE_B2F": 3, "GRANITE_CAVE_STEVENS_ROOM": 3, "ROUTE106": 3, "DEWFORD_TOWN": 3, "ROUTE117": 4,
         "HONEYWIND_MEADOW": 4, "FROSTVEIL_CAVERN_1F": 5, "FROSTVEIL_CAVERN_2F": 5, "FROSTVEIL_CAVERN_LAKE": 5, "GALECREST_CLIFFS": 6, "MOONFEN_MIRE": 7, "HOLLOWBROOK_CEMETERY": 7,
         "HOLLOWBROOK_CEMETERY_CRYPT": 7, "DRAGONTIDE_ISLE": 8}


def map_splits():
    """map -> first split any of its encounters can be reached (9 Victory Road, 10 postgame)."""
    out = {"MAP_" + k: v for k, v in EARLY.items()}
    for (m, _), (s, _) in parse().items():
        out[m] = min(s, out.get(m, 99))
    return out


def parse():
    """(map, method) -> (split, [(species const, level, marked)])"""
    out = {}
    for method, text in (("land_mons", T.LAND), ("water_mons", T.SURF), ("fishing_mons", T.ROD), ("rock_smash_mons", T.ROCK)):
        for line in text.split("\n"):
            if "|" not in line:
                continue
            maps, split, lv, mons = [x.strip() for x in line.split("|")]
            lo, hi = map(int, lv.split("-"))
            names = mons.split()
            assert len(names) == len(RATES[method]), (maps, method, len(names))
            row = []
            for i, n in enumerate(names):
                level = hi if n.endswith("^") else lo + i % (hi - lo)
                row.append((F.stage(F.const_of(n.rstrip("^")), level), level))
            for m in maps.split(","):
                assert ("MAP_" + m, method) not in out, (m, method)
                out["MAP_" + m, method] = (int(split), row)
    return out


def mon(s, lv):
    return {"min_level": lv, "max_level": lv, "species": s}


def main():
    j = json.load(open(PATH, encoding="utf-8"))
    enc = j["wild_encounter_groups"][0]["encounters"]
    first = {}
    for e in enc:
        first.setdefault(e["map"], e)
    changed = []
    for (mp, method), (_, row) in parse().items():
        e = first.get(mp)
        if e is None:
            e = first[mp] = {"map": mp, "base_label": "g" + "".join(w.title() for w in mp[4:].split("_"))}
            enc.append(e)
        mons = [mon(*x) for x in row]
        if method == "fishing_mons":        # old rod 70/30, good rod 60/20/20, super rod 40/40/15/4/1
            a, b, c = mons
            mons = [dict(x) for x in (a, b, a, b, c, a, b, c, c, c)]
        old = e.get(method)
        if not old or old["mons"] != mons:
            changed.append((mp, method, "changed" if old else "new"))
        rate = old["encounter_rate"] if old else 10 if method == "land_mons" and any(k in mp for k in CAVES) else ENC_RATE[method]
        e[method] = {"encounter_rate": rate, "mons": mons}
    if "--check" not in sys.argv:
        with open(PATH, "w", encoding="utf-8", newline="") as f:
            f.write(json.dumps(j, indent=2, ensure_ascii=False) + "\n")
    print(len(changed), "tables", "would change" if "--check" in sys.argv else "written")


if __name__ == "__main__":
    main()
