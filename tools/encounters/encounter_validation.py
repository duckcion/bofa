"""Check every wild encounter table in the game.  python -I tools/encounters/encounter_validation.py   (exit code 1 on any error)"""
import json, os, re, sys
from collections import Counter, defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import families as F, design as D, sim as S

SLOTS = {"land_mons": 12, "water_mons": 5, "rock_smash_mons": 5, "fishing_mons": 10}
FIRST_CAP = {1: 14, 2: 24, 3: 32, 4: 41, 5: 54, 6: 66, 7: 73, 8: 90, 9: 97, 10: 100}
# Named places that have no wild encounters, and why. Everything else in PLACES must have a table.
NONE = {"VERDANTURF_TOWN": "no grass or water", "FALLARBOR_TOWN": "no grass or water", "LAVARIDGE_TOWN": "no grass or fishing water", "FORTREE_CITY": "no grass or water",
        "MT_CHIMNEY": "story map; its few encounter tiles are left empty"}
PLACES = ["ROUTE%d" % n for n in range(101, 135)] + [
    "LITTLEROOT_TOWN", "OLDALE_TOWN", "PETALBURG_CITY", "RUSTBORO_CITY", "DEWFORD_TOWN", "SLATEPORT_CITY", "MAUVILLE_CITY", "VERDANTURF_TOWN", "FALLARBOR_TOWN", "LAVARIDGE_TOWN",
    "FORTREE_CITY", "LILYCOVE_CITY", "MOSSDEEP_CITY", "SOOTOPOLIS_CITY", "PACIFIDLOG_TOWN", "EVER_GRANDE_CITY", "PETALBURG_WOODS", "PETALBURG_COAST", "TRAINER_GROVE", "VIRIDIAN_FOREST",
    "LOST_CAVE", "RUSTURF_TUNNEL", "WRAITHWOOD_FOREST", "HOLLOWBROOK", "GRANITE_CAVE_1F", "GRANITE_CAVE_B1F", "GRANITE_CAVE_B2F", "GRANITE_CAVE_STEVENS_ROOM", "HONEYWIND_MEADOW",
    "FIERY_PATH", "JAGGED_PASS", "MT_CHIMNEY", "METEOR_FALLS_1F_1R", "METEOR_FALLS_1F_2R", "METEOR_FALLS_B1F_1R", "METEOR_FALLS_B1F_2R", "METEOR_FALLS_STEVENS_CAVE", "FROSTVEIL_CAVERN_1F",
    "FROSTVEIL_CAVERN_2F", "FROSTVEIL_CAVERN_LAKE", "MIRAGE_TOWER_1F", "MIRAGE_TOWER_2F", "MIRAGE_TOWER_3F", "MIRAGE_TOWER_4F", "NEW_MAUVILLE_ENTRANCE", "NEW_MAUVILLE_INSIDE",
    "ABANDONED_SHIP_ROOMS_B1F", "ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS", "GALECREST_CLIFFS", "SCORCHED_SLAB", "SAFARI_ZONE_SOUTH", "SAFARI_ZONE_SOUTHWEST", "SAFARI_ZONE_NORTH",
    "SAFARI_ZONE_NORTHWEST", "SAFARI_ZONE_SOUTHEAST", "SAFARI_ZONE_NORTHEAST", "MT_PYRE_1F", "MT_PYRE_2F", "MT_PYRE_3F", "MT_PYRE_4F", "MT_PYRE_5F", "MT_PYRE_6F", "MT_PYRE_EXTERIOR",
    "MT_PYRE_SUMMIT", "MAGMA_HIDEOUT_1F", "MAGMA_HIDEOUT_4F", "MOONFEN_MIRE", "HOLLOWBROOK_CEMETERY", "HOLLOWBROOK_CEMETERY_CRYPT", "UNDERWATER_ROUTE124", "UNDERWATER_ROUTE126",
    "SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM", "SHOAL_CAVE_LOW_TIDE_INNER_ROOM", "SHOAL_CAVE_LOW_TIDE_STAIRS_ROOM", "SHOAL_CAVE_LOW_TIDE_LOWER_ROOM", "SHOAL_CAVE_LOW_TIDE_ICE_ROOM",
    "SEAFLOOR_CAVERN_ENTRANCE", "SEAFLOOR_CAVERN_ROOM1", "SEAFLOOR_CAVERN_ROOM8", "CAVE_OF_ORIGIN_1F", "SKY_PILLAR_1F", "SKY_PILLAR_3F", "SKY_PILLAR_5F", "DRAGONTIDE_ISLE",
    "VICTORY_ROAD_1F", "VICTORY_ROAD_B1F", "VICTORY_ROAD_B2F", "DESERT_UNDERPASS", "ARTISAN_CAVE_1F", "ARTISAN_CAVE_B1F", "ALTERING_CAVE"]


def main():
    j = json.load(open(D.PATH, encoding="utf-8"))
    errors, notes = [], []
    err = lambda *a: errors.append(" ".join(map(str, a)))
    grp = j["wild_encounter_groups"][0]
    engine = {f["type"]: f["encounter_rates"] for f in grp["fields"]}
    for k, want in D.RATES.items():
        got = engine[k][2:5] if k == "fishing_mons" else engine[k]
        if got != want:
            err("engine slot odds changed for", k, got)
        if sum(want) != 100:
            err("odds do not total 100:", k)
    for m, r in S.CUSTOM.items():
        if sum(r) != 100 or len(r) != 12:
            err("custom odds do not total 100:", m, sum(r))
    maps, live, dup = set(S.SECT), {}, Counter()
    for e in grp["encounters"]:
        dup[e["map"]] += 1
        live.setdefault(e["map"], e)
    for m, n in dup.items():
        if n > 1 and m != "MAP_ALTERING_CAVE":
            err("map has", n, "entries, only the first is used:", m)
    where = defaultdict(set)
    for e in grp["encounters"]:
        first = live[e["map"]] is e
        if e["map"] not in maps:
            err("unknown map", e["map"])
        for k in SLOTS:
            if k not in e:
                continue
            mons = e[k]["mons"]
            if len(mons) != SLOTS[k]:
                err(e["map"], k, "has", len(mons), "slots, the engine reads", SLOTS[k])
            if not 0 < e[k]["encounter_rate"] <= 180:
                err(e["map"], k, "encounter rate", e[k]["encounter_rate"])
            for x in mons:
                n = F.dexnum(x["species"])
                if n > 721 or x["species"] not in F.SP and x["species"] not in F.ALIAS and n not in F.BASE:
                    err(e["map"], k, "species not allowed:", x["species"])
                elif F.root(n) in F.LEGEND:
                    err(e["map"], k, "wild legendary:", x["species"])
                elif any(f in x["species"] for f in F.FORMS if "TOTEM" not in f) or x["species"].endswith("_MEGA"):
                    err(e["map"], k, "Mega or regional form:", x["species"])
                if not 1 <= x["min_level"] <= x["max_level"] <= 100:
                    err(e["map"], k, "bad levels", x)
                if first and n in F.PARENT:
                    ev = F.PARENT[n][1]
                    if ev[0] == "EVO_LEVEL" and x["min_level"] < int(ev[1]):
                        notes.append(f"{e['map']} {k}: {x['species']} at L{x['min_level']}, below its evolution level {ev[1]}")
    mine = D.parse()
    for m, k, s, r in S.tables():
        if abs(sum(p for *_, p in r) - 100) > 1e-9:
            err(m, k, "odds total", sum(p for *_, p in r))
        for a, lo, hi, p in r:
            where[F.root(F.dexnum(a))].add(S.SECT.get(m) or m)
            if hi > FIRST_CAP[s]:
                err(m, k, a, "level", hi, "is above the first level cap of split", s, "=", FIRST_CAP[s])
        c = Counter(F.root(F.dexnum(a)) for a, *_ in r)
        same = [F.name_of(n) for n, q in c.items() if q > 1]
        if len(r) == 12 and len(c) < 6 and "ROUTE130" not in m and "ARTISAN" not in m and "VIRIDIAN" not in m:    # single-theme places
            err(m, k, "only", len(c), "families")
        if same and (m, k) in mine:
            notes.append(f"{m} {k}: repeated on purpose (raises its odds): {', '.join(same)}")
    for (m, k), (s, row) in mine.items():
        got = [(x["species"], x["max_level"]) for x in (live[m][k]["mons"][2:5] if k == "fishing_mons" else live[m][k]["mons"])]
        if got != row:
            err("game data differs from tables.py (run design.py or copy the edit over):", m, k)
    for p in PLACES:
        if ("MAP_" + p in live) == (p in NONE):
            err("place without a table:" if p not in NONE else "place listed as empty has a table:", p)
    fams = [n for n in F.FAM if n not in F.LEGEND]
    gone = [F.name_of(n) for n in fams if n not in where]
    print(len(live), "maps,", len(S.tables()), "live tables,", len(where), "of", len(fams), "non-legendary families in the wild; not wild:", ", ".join(gone) or "none")
    print("families by number of places:", dict(sorted(Counter(len(v) for v in where.values()).items())))
    print("places with no encounters:", "; ".join(f"{k} ({v})" for k, v in NONE.items()))
    if "-v" in sys.argv:
        print("\n".join(notes))
    print(len(notes), "notes (-v lists them),", len(errors), "errors")
    print("\n".join(errors))
    return bool(errors)


if __name__ == "__main__":
    sys.exit(main())
