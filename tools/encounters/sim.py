"""Matchups and encounter-pool simulation for the wild encounter design.

Two separate things, kept apart on purpose:
  matchups()  a damage-calculator estimate: does one Pokemon beat one boss Pokemon in a 1-on-1? (no AI, switching, hazards, status or setup)
  pools()     a simulation of WHICH families a Nuzlocke player ends up with. It fights no battles.
"""
import json, os, random, re, sys
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import families as F, design as D
E = F.E
MOVES = E.moves_current()
MV = {m["name"].lower().replace(" ", "").replace("-", "").replace("'", ""): k for k, m in MOVES.items() if m.get("name")}
LS = E.learnsets_current()
TEACH = {m[1]: set(re.findall(r"MOVE_\w+", m[2])) for m in re.finditer(r"s(\w+)TeachableLearnset\[\] = \{(.*?)\};", E.read_current("src/data/pokemon/teachable_learnsets.h"), re.S)}
CHART = json.load(open(os.path.join(F.ROOT, "tools", "damage_calc", "data.json"), encoding="utf-8"))["chart"]

# ------------------------------------------------------------------ progression (src/caps.c, item docs)
def _items():
    """First split each TM and evolution item can be had in, from the Item Locations sheet."""
    import openpyxl
    wb = openpyxl.load_workbook(os.path.join(F.ROOT, "development_reports", "BOFA_Docs_PK_Format.xlsx"), read_only=True, data_only=True)
    tm, item = {}, {}
    last = None
    for r in wb["Item Locations"].iter_rows(values_only=True):
        c = [str(x) for x in r if x is not None]
        if len(c) >= 3 and re.match(r"Split \d|Postgame|After", c[1]):
            last = c[0]
            s = int(c[1][-1]) if c[1][-1].isdigit() else 9
            m = re.match(r"[TH]M\d+ (.+)", last)
            (tm if m else item).setdefault(m[1] if m else last, s)
    return {("MOVE_" + k.upper().replace(" ", "_").replace("-", "_").replace("'", "")): v for k, v in tm.items()}, item


TMS, ITEMS = _items()
TMS.pop("MOVE_HIDDEN_POWER", None)
R = "BRENDAN_%s_TREECKO"
BOSSES = [  # label, split, cap, trainers
    ("Rival (Petalburg Coast)", 1, 14, [R % "PETALBURG"]), ("Norman", 1, 17, ["NORMAN_1"]), ("Sidney (Route 116)", 2, 24, ["SIDNEY_ROUTE116"]),
    ("Roxanne", 2, 26, ["ROXANNE_1"]), ("Archie (Route 106)", 3, 32, ["ARCHIE_WRAITHWOOD"]), ("Brawly & Phoebe", 3, 35, ["BRAWLY_1", "PHOEBE_DEWFORD"]),
    ("Rival (Route 110)", 4, 41, [R % "ROUTE_110"]), ("Wally (Mauville)", 4, 44, ["WALLY_MAUVILLE"]), ("Wattson", 4, 47, ["WATTSON_1"]),
    ("Maxie (Mt Chimney)", 5, 54, ["MAXIE_MT_CHIMNEY"]), ("Glacia (Frostveil)", 5, 56, ["GLACIA_FROSTVEIL"]), ("Flannery", 5, 58, ["FLANNERY_1"]),
    ("Rival (Route 119)", 6, 66, [R % "ROUTE_119"]), ("Winona", 6, 70, ["WINONA_1"]), ("Maxie (Magma Hideout)", 7, 80, ["MAXIE_MAGMA_HIDEOUT"]),
    ("Tate & Liza", 7, 86, ["TATE_AND_LIZA_1"]), ("Drake (Dragontide)", 8, 90, ["DRAKE_DRAGONTIDE"]), ("Juan", 8, 92, ["JUAN_1"]), ("Archie (Seafloor)", 8, 96, ["ARCHIE"]),
    ("Wally (Victory Road)", 8, 97, ["WALLY_VR_1"]), ("Sidney (League)", 8, 100, ["SIDNEY"]), ("Phoebe (League)", 8, 100, ["PHOEBE"]), ("Glacia (League)", 8, 100, ["GLACIA"]),
    ("Drake (League)", 8, 100, ["DRAKE"]), ("Champion Garett", 8, 100, ["CHAMPION_GARETT"])]
SKIP = {"EFFECT_EXPLOSION", "EFFECT_OHKO", "EFFECT_FOCUS_PUNCH", "EFFECT_DREAM_EATER", "EFFECT_FUTURE_SIGHT", "EFFECT_FIRST_TURN_ONLY", "EFFECT_LAST_RESORT",
        "EFFECT_SYNCHRONOISE", "EFFECT_FLING", "EFFECT_NATURAL_GIFT", "EFFECT_SNORE", "EFFECT_BELCH", "EFFECT_FALSE_SWIPE"}
HALF = {"EFFECT_TWO_TURNS_ATTACK", "EFFECT_RECHARGE", "EFFECT_SOLAR_BEAM", "EFFECT_SEMI_INVULNERABLE"}
TYPE_ITEM = {"Charcoal": "Fire", "Mystic Water": "Water", "Miracle Seed": "Grass", "Magnet": "Electric", "Soft Sand": "Ground", "Hard Stone": "Rock", "Sharp Beak": "Flying",
             "Black Belt": "Fighting", "Black Glasses": "Dark", "Spell Tag": "Ghost", "Twisted Spoon": "Psychic", "Silk Scarf": "Normal", "Metal Coat": "Steel",
             "Never-Melt Ice": "Ice", "Poison Barb": "Poison", "Silver Powder": "Bug", "Dragon Fang": "Dragon", "Pixie Plate": "Fairy"}
BERRY = {"Rindo": "Grass", "Shuca": "Ground", "Yache": "Ice", "Passho": "Water", "Occa": "Fire", "Wacan": "Electric", "Chople": "Fighting", "Charti": "Rock", "Kasib": "Ghost",
         "Coba": "Flying", "Payapa": "Psychic", "Tanga": "Bug", "Colbur": "Dark", "Haban": "Dragon", "Babiri": "Steel", "Kebia": "Poison", "Roseli": "Fairy"}
NAT = {"Adamant": ("Atk", "SpA"), "Modest": ("SpA", "Atk"), "Jolly": ("Spe", "SpA"), "Timid": ("Spe", "Atk"), "Bold": ("Def", "Atk"), "Impish": ("Def", "SpA"), "Calm": ("SpD", "Atk"),
       "Careful": ("SpD", "SpA"), "Naughty": ("Atk", "SpD"), "Lonely": ("Atk", "Def"), "Mild": ("SpA", "Def"), "Rash": ("SpA", "SpD"), "Hasty": ("Spe", "Def"), "Naive": ("Spe", "SpD"),
       "Brave": ("Atk", "Spe"), "Quiet": ("SpA", "Spe"), "Relaxed": ("Def", "Spe"), "Sassy": ("SpD", "Spe")}
KEYS = dict(HP="baseHP", Atk="baseAttack", Def="baseDefense", SpA="baseSpAttack", SpD="baseSpDefense", Spe="baseSpeed")


def types_of(e):
    return list(dict.fromkeys(t[5:].title() for t in e["types"] if t.startswith("TYPE_"))) or ["Normal"]


def fighter(const, level, moves, ability="", item="", nature="", iv=31):
    e = F.SP[const]
    up, down = NAT.get(nature, ("", ""))
    st = {}
    for k, b in KEYS.items():
        v = (2 * e[b] + iv) * level // 100
        st[k] = v + level + 10 if k == "HP" else int((v + 5) * (1.1 if k == up else 0.9 if k == down else 1))
    return dict(const=const, lv=level, st=st, types=types_of(e), ab=ability.upper().replace(" ", "_"), item=item or "", nfe=bool(e["evolutions"]),
                moves=[m for m in moves if m in MOVES])


def eff(t, types):
    x = 1.0
    for d in types:
        x *= CHART.get(t, {}).get(d, 1)
    return x


def damage(a, d, m):
    mv = MOVES[m]
    bp = mv.get("power") or 0
    if bp <= 1 or mv.get("effect") in SKIP or "STATUS" in (mv.get("category") or ""):
        return 0
    if mv["effect"] == "EFFECT_MULTI_HIT":
        bp *= 5 if a["ab"] == "SKILL_LINK" else 3
    if mv["effect"] in HALF:
        bp /= 2
    t = (mv.get("type") or "TYPE_NORMAL")[5:].title()
    phys = mv["category"].endswith("PHYSICAL") if mv.get("category") else a["st"]["Atk"] >= a["st"]["SpA"]
    x = eff(t, d["types"])
    ab, db = a["ab"], d["ab"]
    if ab == "SCRAPPY" and t in ("Normal", "Fighting") and "Ghost" in d["types"]:
        x = eff(t, [q for q in d["types"] if q != "Ghost"])
    if ab not in ("MOLD_BREAKER", "TERAVOLT", "TURBOBLAZE"):
        if (db, t) in {("LEVITATE", "Ground"), ("FLASH_FIRE", "Fire"), ("WATER_ABSORB", "Water"), ("DRY_SKIN", "Water"), ("STORM_DRAIN", "Water"), ("VOLT_ABSORB", "Electric"),
                       ("LIGHTNING_ROD", "Electric"), ("MOTOR_DRIVE", "Electric"), ("SAP_SIPPER", "Grass")} or (db == "WONDER_GUARD" and x < 2):
            return 0
        if db in ("SOLID_ROCK", "FILTER") and x > 1:
            x *= .75
        if db == "THICK_FAT" and t in ("Fire", "Ice"):
            x *= .5
    if d["item"] == "Air Balloon" and t == "Ground" or x == 0:
        return 0
    atk, dfn = a["st"]["Atk" if phys else "SpA"], d["st"]["Def" if phys else "SpD"]
    if phys and ab in ("HUGE_POWER", "PURE_POWER"):
        atk *= 2
    if phys and ab == "GUTS" and a["item"] in ("Flame Orb", "Toxic Orb"):
        atk *= 1.5
    if a["item"] == ("Choice Band" if phys else "Choice Specs"):
        atk *= 1.5
    if phys and db == "INTIMIDATE" and ab not in ("CLEAR_BODY", "HYPER_CUTTER", "INNER_FOCUS", "DEFIANT"):
        atk *= 2 / 3
    if d["item"] == "Eviolite" and d["nfe"] or d["item"] == "Assault Vest" and not phys:
        dfn *= 1.5
    if ab == "TECHNICIAN" and bp <= 60:
        bp *= 1.5
    dmg = ((2 * a["lv"] // 5 + 2) * bp * atk / dfn) / 50 + 2
    if t in a["types"]:
        dmg *= 2 if ab == "ADAPTABILITY" else 1.5
    if ab == "TINTED_LENS" and x < 1:
        x *= 2
    if ab == "SHEER_FORCE" and mv.get("secondaryEffect"):
        dmg *= 1.3
    if a["item"] == "Life Orb":
        dmg *= 1.3
    if a["item"] == "Expert Belt" and x > 1 or TYPE_ITEM.get(a["item"]) == t:
        dmg *= 1.2
    if x > 1 and d["item"].endswith("Berry") and BERRY.get(d["item"].split()[0]) == t:
        dmg /= 2
    return dmg * x * .925 * min(1, (mv.get("accuracy") or 100) / 100)


def best(a, d):
    return max(((damage(a, d, m), m) for m in a["moves"]), default=(0, None))


def wins(a, d):
    """Does a beat d from full HP, both using their best attack every turn?"""
    (x, m), (y, n) = best(a, d), best(d, a)
    if x <= 0:
        return False
    hx = d["st"]["HP"] * (1.25 if d["item"] in ("Sitrus Berry", "Oran Berry") else 1)
    ta = -(-hx // x) + (1 if d["item"] == "Focus Sash" and x >= hx or d["ab"] == "STURDY" and x >= hx else 0)
    tb = 99 if y <= 0 else -(-a["st"]["HP"] // y)
    pa, pb = int(MOVES[m].get("priority") or 0) if m else 0, int(MOVES[n].get("priority") or 0) if n else 0
    first = pa > pb or pa == pb and a["st"]["Spe"] > d["st"]["Spe"] * (1.5 if d["item"] == "Choice Scarf" else 1)
    return ta <= tb if first else ta < tb


def boss_mons(keys):
    tr, out = E.trainers_current(), []
    byname = {(e.get("name") or "").lower(): c for c, e in reversed(list(F.SP.items())) if F.dexnum(c) <= 721 and "_MEGA" not in c.replace("_MEGANIUM", "")}
    for k in keys:
        for m in tr["TRAINER_" + k]["mons"]:
            s = m["species"].strip()
            c = s if s.startswith("SPECIES_") else byname.get(s.lower())
            if c not in F.SP:
                c = F.ALIAS.get(c, c)
            if c not in F.SP:
                raise SystemExit(f"boss species not found: {k} {s}")
            it = (m["item"] or "").strip()
            mega = c + "_MEGA"
            if it.lower().endswith("ite") and it != "Eviolite" and mega in F.SP:
                c = mega
            ab = (m["ability"] or "") if not c.endswith("_MEGA") else (F.SP[c]["abilities"] or [""])[0][8:]
            out.append(fighter(c, int(m["level"]), [MV.get(x.lower().replace(" ", "").replace("-", "").replace("'", "")) for x in m["moves"]], ab, it, m["nature"] or ""))
    return out


NEED = {"ITEM_LEADERS_CREST": 99, "ITEM_OVAL_STONE": 99, "ITEM_BLACK_AUGURITE": 99}


def item_split(tok):
    nm = tok[5:].replace("_", " ").title().replace("Kings", "King's")
    return NEED.get(tok, ITEMS.get(nm, ITEMS.get(nm.replace(" ", ""), 99)))


def evolve_ok(ev, level, split, const):
    k, a = ev[0], ev[1]
    if k == "EVO_LEVEL_RAIN" or k == "EVO_LEVEL_FOG":
        return level >= int(a) and split >= 6
    if k.startswith("EVO_LEVEL"):
        return level >= int(a)
    if k.startswith("EVO_ITEM"):
        return item_split(a) <= split
    if k == "EVO_MOVE":
        return any(m == a and l <= level for l, m in LS.get(F.SP[const].get("learnsetSymbol"), [])) or TMS.get(a, 99) <= split
    if k == "EVO_MAPSEC":
        return split >= 6
    if k == "EVO_SPECIFIC_MAP":
        return split >= (2 if "WOODS" in a else 8)
    return k in ("EVO_FRIENDSHIP", "EVO_SPECIFIC_MON_IN_PARTY", "EVO_BEAUTY") and (k != "EVO_BEAUTY")


def members(n, level, split):
    """Final forms of a family that can exist at this level and point in the game."""
    out, todo = [], [n]
    while todo:
        c = todo.pop()
        kids = [m for m, (p, _) in F.PARENT.items() if p == c and any(evolve_ok(ev, level, split, F.BASE[p]) for ev in F.METHODS[m])]
        todo += kids
        if not kids:
            out.append(c)
    return out


def movepool(m, level, split):
    line, c = [m], m
    while c in F.PARENT:
        c = F.PARENT[c][0]
        line.append(c)
    mv = {x for n in line for l, x in LS.get(F.SP[F.BASE[n]].get("learnsetSymbol"), []) if l <= level}
    key = re.sub(r"_(PLANT|WEST|OVERCAST|SPRING|AVERAGE|NORMAL|STANDARD|SHIELD|RED_STRIPED)$", "", F.BASE[m][8:]).title().replace("_", "")
    return mv | {x for x in TEACH.get(key, ()) if TMS.get(x, 99) <= split}


def matchups():
    """boss label -> {family: (wins, beats_ace, team size)} using the best final form and the better of its two wild abilities."""
    res = {}
    for label, split, cap, keys in BOSSES:
        team = boss_mons(keys)
        ace = max(range(len(team)), key=lambda i: team[i]["lv"])
        res[label] = {}
        for n in F.FAM:
            if n in F.LEGEND:
                continue
            top = (0, False)
            for m in members(n, cap, split):
                pool = movepool(m, cap, split)
                for ab in {a[8:] for a in F.SP[F.BASE[m]]["abilities"][:2]} - {"NONE"} or {""}:
                    me = fighter(F.BASE[m], cap, pool, ab, iv=15)
                    w = [wins(me, d) for d in team]
                    top = max(top, (sum(w), w[ace]))
            res[label][n] = (top[0], top[1], len(team))
    return res


def is_answer(r):
    w, ace, size = r
    return w * 2 >= size or ace and w * 3 >= size


# ------------------------------------------------------------------ locations
SECT = {}
for _p in os.listdir(os.path.join(F.ROOT, "data", "maps")):
    _f = os.path.join(F.ROOT, "data", "maps", _p, "map.json")
    if os.path.exists(_f):
        _j = json.load(open(_f, encoding="utf-8"))
        SECT[_j["id"]] = _j.get("region_map_section", "")[7:]
CUSTOM = {m[1]: [int(v) for v in m[2].split(",")] for m in re.finditer(r"\{\s*(MAP_\w+),\s*\{([\d,\s]+)\}\s*\}", E.read_current("src/data/wild_encounters_custom_rates.h"))}


def tables(path=None):
    """[(map, method, split, [(species, lo, hi, percent)])] exactly as the game reads them: first table per map, Good Rod slots for fishing."""
    j = json.load(open(path or D.PATH, encoding="utf-8"))
    mine, out, seen = D.parse(), [], set()
    for e in j["wild_encounter_groups"][0]["encounters"]:
        if e["map"] in seen:
            continue
        seen.add(e["map"])
        for k in D.RATES:
            if k not in e:
                continue
            mons = e[k]["mons"][2:5] if k == "fishing_mons" else e[k]["mons"]
            rate = CUSTOM.get(e["map"], D.RATES[k]) if k == "land_mons" else D.RATES[k]
            split = mine[e["map"], k][0] if (e["map"], k) in mine else max(D.EARLY.get(e["map"][4:], 10), 6 if k == "water_mons" else 1)
            out.append((e["map"], k, split, [(m["species"], m["min_level"], m["max_level"], p) for m, p in zip(mons, rate) if p]))
    return out


def locations(tab):
    loc = defaultdict(list)
    for m, k, s, r in tab:
        if m == "MAP_ROUTE130" and k == "land_mons":
            continue            # Mirage Island: only there on random days
        loc[SECT.get(m) or m].append((s, k, m, [(F.root(F.dexnum(a)), hi, p) for a, lo, hi, p in r], max(lo for _, lo, _, _ in r)))
    return loc


GIFT = [(1, ["Chikorita", "Cyndaquil", "Totodile"]), (1, ["Geodude", "Rhyhorn"]), (2, ["Lillipup", "Glameow", "Buneary"]), (3, ["Skorupi"]), (4, ["Ponyta", "Tauros", "Bouffalant", "Stantler", "Ducklett", "Torchic", "Swinub", "Girafarig", "Miltank", "Kangaskhan"]), (4, ["Eevee"]), (5, ["Togepi", "Elekid", "Magby"]), (6, ["Castform_Normal"]), (6, ["Amaura", "Tyrunt"]),
        (7, ["Beldum"]), (8, ["Axew", "Deino", "Gible"])]
SPEED = {"MOVE_THUNDER_WAVE", "MOVE_ICY_WIND", "MOVE_TAILWIND", "MOVE_TRICK_ROOM", "MOVE_STICKY_WEB", "MOVE_ELECTROWEB", "MOVE_ROCK_TOMB", "MOVE_BULLDOZE", "MOVE_LOW_SWEEP", "MOVE_GLARE",
         "MOVE_STUN_SPORE", "MOVE_STRING_SHOT", "MOVE_SCARY_FACE", "MOVE_COTTON_SPORE", "MOVE_NUZZLE"}
WEATHER = {"MOVE_RAIN_DANCE", "MOVE_SUNNY_DAY", "MOVE_HAIL", "MOVE_SANDSTORM"}


def pick(rng, rows, owned):
    rows = [r for r in rows if r[0] not in owned]
    if not rows:
        return None
    return rng.choices([r[0] for r in rows], [r[-1] for r in rows])[0]


def pools(runs=10000, routed=False, seed=721, upto=8):
    """One Pokemon per named location (map section) with the family Dupes Clause, plus gifts. Yields {split: owned set}.
    plain:  takes each place as soon as it opens, with a random method and floor there, and places in random order.
    routed: at each place, the method, floor and Repel lead with the best average tier given what is already owned, places in worst-first order,
            and it saves a place for up to two splits when a clearly better table opens there."""
    rng, loc = random.Random(seed), locations(tables())
    for _ in range(runs):
        owned, by, done = set(), {}, set()
        for split in range(1, upto + 1):
            for s, g in GIFT:
                if s == split:
                    opts = [F.root(F.dexnum(F.const_of(x))) for x in g]
                    owned.add(max(opts, key=lambda n: (F.VALUE[F.TIER[n]], F.SCORE[n])) if routed else rng.choice(opts))
            todo = [k for k, v in loc.items() if k not in done and any(o[0] <= split for o in v)]
            rng.shuffle(todo)

            def opts(k, at=split):
                out = []
                for s, meth, m, rows, _ in loc[k]:
                    if s > at:
                        continue
                    rows = [(n, lv, p) for n, lv, p in rows]
                    out.append(rows)
                    hi = max(lv for _, lv, _ in rows)
                    if meth != "fishing_mons" and any(lv < hi for _, lv, _ in rows):
                        out.append([r for r in rows if r[1] == hi])
                return out

            def val(rows):
                live = [(n, p) for n, _, p in rows if n not in owned]
                t = sum(p for _, p in live)
                return sum(F.VALUE[F.TIER[n]] * p for n, p in live) / t if t else 0
            if routed:
                todo.sort(key=lambda k: max(map(val, opts(k))))
            for k in todo:
                if routed:
                    rows = max(opts(k), key=val)
                    if split + 2 <= upto and max(map(val, opts(k, split + 2))) > val(rows) + .5:
                        continue
                else:
                    rows = rng.choice([o for o in loc[k] if o[0] <= split])[3]
                g = pick(rng, rows, owned)
                done.add(k)
                if g:
                    owned.add(g)
            by[split] = set(owned)
        yield by


def traits(split, cap):
    """family -> chance-weighted traits at this point: Intimidate, weather move, speed control, type immunities."""
    out = {}
    for n in F.FAM:
        if n in F.LEGEND:
            continue
        ms = members(n, cap, split)
        it = max((sum(a == "ABILITY_INTIMIDATE" for a in ab) / len(ab) for m in ms if (ab := [a for a in F.SP[F.BASE[m]]["abilities"][:2] if a != "ABILITY_NONE"])), default=0)
        mv = set().union(*(movepool(m, cap, split) for m in ms))
        im = {t for m in ms for t in CHART if eff(t, types_of(F.SP[F.BASE[m]])) == 0}
        out[n] = dict(intim=it, speed=bool(mv & SPEED), weather=bool(mv & WEATHER), immune=im)
    return out


def report(runs=10000, modes=("plain", "routed")):
    mu = matchups()
    ans = {b[0]: {n for n, r in mu[b[0]].items() if is_answer(r)} for b in BOSSES}
    caps = {s: max(b[2] for b in BOSSES if b[1] == s) for s in range(1, 9)}
    tr = {s: traits(s, c) for s, c in caps.items()}
    res = {"answers": {k: sorted(v) for k, v in ans.items()}}
    for mode in modes:
        hit, multi, avg, seen = Counter(), Counter(), Counter(), Counter()
        sp = {s: Counter() for s in caps}
        val, size, weak, strong, exc = defaultdict(float), defaultdict(float), Counter(), Counter(), Counter()
        for by in pools(runs, mode == "routed"):
            for label, split, cap, _ in BOSSES:
                k = len(ans[label] & by[split])
                hit[label] += k >= 1
                multi[label] += k >= 3
                avg[label] += k
            prev = set()
            for s, own in by.items():
                new = own - prev
                prev = own
                v = [F.VALUE[F.TIER[n]] for n in own]
                val[s] += sum(F.VALUE[F.TIER[n]] for n in new) / max(1, len(new))
                size[s] += len(own)
                a = sum(v) / len(v)
                weak[s] += a < 2.4
                strong[s] += sum(x >= 4 for x in v) > len(v) * .5
                exc[s] += any(F.TIER[n] == "S" for n in own)
                miss = 1
                for n in own:
                    miss *= 1 - tr[s][n]["intim"]
                sp[s]["intim"] += 1 - miss
                sp[s]["speed"] += any(tr[s][n]["speed"] for n in own)
                sp[s]["weather"] += any(tr[s][n]["weather"] for n in own)
                sp[s]["immune"] += len(set().union(*(tr[s][n]["immune"] for n in own)))
            seen.update(prev)
        q = lambda c, k: round(100 * c[k] / runs, 1)
        res[mode] = dict(
            bosses={b[0]: dict(one=q(hit, b[0]), three=q(multi, b[0]), mean=round(avg[b[0]] / runs, 1), families=len(ans[b[0]])) for b in BOSSES},
            splits={s: dict(owned=round(size[s] / runs, 1), new_strength=round(val[s] / runs, 2), weak=q(weak, s), strong=q(strong, s), has_S=q(exc, s), intimidate=q(sp[s], "intim"),
                            speed=q(sp[s], "speed"), weather=q(sp[s], "weather"), immunities=round(sp[s]["immune"] / runs, 1)) for s in caps},
            common=[(F.name_of(n), round(100 * c / runs, 1)) for n, c in seen.most_common(15)],
            rare=[(F.name_of(n), round(100 * seen[n] / runs, 2)) for n in sorted((n for n in F.FAM if n not in F.LEGEND), key=lambda n: seen[n])[:25]])
    return res


if __name__ == "__main__":
    runs = int(sys.argv[1]) if len(sys.argv) > 1 and sys.argv[1].isdigit() else 10000
    with ProcessPoolExecutor(2) as pool:        # one process for each player type
        a, b = pool.map(report, (runs, runs), (("plain",), ("routed",)))
    r = {**a, **b}
    r["runs"] = runs
    if len(sys.argv) > 2:
        json.dump(r, open(sys.argv[2], "w"), indent=1)
    for mode in ("plain", "routed"):
        print("==", mode)
        for k, v in r[mode]["bosses"].items():
            print(f"  {k:26} {v}")
        for k, v in r[mode]["splits"].items():
            print("  split", k, v)
        print("  common", r[mode]["common"], "\n  rare", r[mode]["rare"])
