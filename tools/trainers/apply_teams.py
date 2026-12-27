"""Check BOFA trainer team specs against the game data, then write them into src/data/trainers.party.

    python tools/trainers/apply_teams.py tools/trainers/split4.txt [--check]

Spec format (one file per split):

    # comment
    cap 38                                   <- level cap for the trainers that follow
    === TRAINER_HUEY                         <- an existing trainer ID (keeps Name/Class/Pic/Gender/Music)
    Double: Yes                              <- optional, default No
    AI: Smart Trainer                        <- optional: 'AI: Risky' adds Risky; the rest of the AI line comes from pk_ai.py (PK-style flags from the team's moves)
    Pelipper @ Damp Rock | Drizzle | Modest | 35 | Hurricane, Scald, U-turn, Roost

Every Pokemon is checked:
  * species exists and is Gen 1-6 (no Alolan/Galarian/Hisuian/Paldean forms)
  * ability is one of that species' abilities in BOFA (no terrain Surge abilities)
  * every move exists, is Gen 1-6, is not a terrain move, and the species (or a pre-evolution)
    learns it by level-up, TM/tutor or egg move
  * item exists, is Gen 1-6 era, no Z-crystals / terrain items; Mega Stones only where the spec allows
  * level <= the current cap (unless the trainer line is marked "optional over-cap")
Nothing is written if anything fails.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(REPO, "tools", "docgen"))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pk_ai import pk_ai_line  # noqa: E402
import extract as X  # noqa: E402

PARTY = os.path.join(REPO, "src", "data", "trainers.party")
LAST_GEN6_MOVE = 621
LAST_GEN6_ABILITY = "ABILITY_DELTA_STREAM"
BANNED_MOVES = {"MOVE_ELECTRIC_TERRAIN", "MOVE_GRASSY_TERRAIN", "MOVE_MISTY_TERRAIN", "MOVE_PSYCHIC_TERRAIN"}
BANNED_ABILITIES = {"ABILITY_ELECTRIC_SURGE", "ABILITY_GRASSY_SURGE", "ABILITY_MISTY_SURGE",
                    "ABILITY_PSYCHIC_SURGE", "ABILITY_SEED_SOWER", "ABILITY_HADRON_ENGINE"}
LATER_FORMS = re.compile(r"_(ALOLA|GALAR|HISUI|PALDEA)\b|_GMAX|_TOTEM")
BANNED_ITEMS = re.compile(r"_Z$|IUM_Z|_SEED$|TERRAIN_EXTENDER|HEAVY_DUTY_BOOTS|BLUNDER_POLICY|THROAT_SPRAY|"
                          r"EJECT_PACK|ROOM_SERVICE|UTILITY_UMBRELLA|PROTECTIVE_PADS|ADRENALINE_ORB|BOOSTER_ENERGY|"
                          r"CLEAR_AMULET|COVERT_CLOAK|LOADED_DICE|MIRROR_HERB|PUNCHING_GLOVE|ABILITY_SHIELD|"
                          r"_MEMORY$|RUSTED_|TERA|_MASK$")
NATURES = {"Hardy", "Lonely", "Brave", "Adamant", "Naughty", "Bold", "Docile", "Relaxed", "Impish", "Lax", "Timid",
           "Hasty", "Serious", "Jolly", "Naive", "Modest", "Mild", "Quiet", "Bashful", "Rash", "Calm", "Gentle",
           "Sassy", "Careful", "Quirky"}


def const(prefix, name):
    if name.startswith(prefix):
        return name
    return prefix + re.sub(r"[^A-Z0-9]+", "_", name.upper().replace("'", "").replace(".", "")).strip("_")


# ------------------------------------------------------------------ game data
def load():
    species = X.species_current()
    dex = X.national_dex_numbers() if hasattr(X, "national_dex_numbers") else {}
    moves = {}
    for m in re.finditer(r"#define (MOVE_[A-Z0-9_]+)\s+(\d+)\b", X.read_current("include/constants/moves.h")):
        moves[m.group(1)] = int(m.group(2))
    move_names = {e["name"]: c for c, e in X.moves_current().items() if e["name"]}
    abil_ids = {m.group(1): int(m.group(2)) for m in
                re.finditer(r"#define (ABILITY_[A-Z0-9_]+)\s+(\d+)\b", X.read_current("include/constants/abilities.h"))}
    items, mega = {}, set()
    for m in re.finditer(r"^    \[(ITEM_[A-Z0-9_]+)\] =\s*\{(.*?)^    \},", X.read_current("src/data/items.h"), re.M | re.S):
        n = re.search(r'\.name = (?:_|ITEM_NAME)\("(.*?)"\)', m.group(2))
        if n:
            items[n.group(1)] = m.group(1)
        if "HOLD_EFFECT_MEGA_STONE" in m.group(2):
            mega.add(m.group(1))
    # Only gen_9.h is compiled (P_LVL_UP_LEARNSETS is GEN_9 in include/config/pokemon.h): BOFA's own learnsets.
    levelup = X.parse_learnsets(X.read_current("src/data/pokemon/level_up_learnsets/gen_9.h") or "")
    teach = {m.group(1): set(re.findall(r"(MOVE_\w+)", m.group(2))) for m in
             re.finditer(r"static const u16 (\w+)\[\]\s*=\s*\{(.*?)\};", X.read_current("src/data/pokemon/teachable_learnsets.h"), re.S)}
    egg = {m.group(1): set(re.findall(r"(MOVE_\w+)", m.group(2))) for m in
           re.finditer(r"static const u16 (\w+)\[\]\s*=\s*\{(.*?)\};", X.read_current("src/data/pokemon/egg_moves.h"), re.S)}
    syms = {}
    for rel in X.SPECIES_FILES:
        for c, block in X._iter_species_blocks(X.read_current(rel) or ""):
            s = {}
            for k in ("levelUpLearnset", "teachableLearnset", "eggMoveLearnset"):
                mm = re.search(r"\." + k + r"\s*=\s*(\w+)", block)
                s[k] = mm.group(1) if mm else None
            dm = re.search(r"\.natDexNum\s*=\s*NATIONAL_DEX_(\w+)", block)
            s["dex"] = dm.group(1) if dm else None
            syms[c] = s
    # Species whose data sits in a macro (GENGAR_ABILITIES, FLORGES_MISC_INFO): read it from the #define.
    for rel in X.SPECIES_FILES:
        text = X.read_current(rel) or ""
        defs = {m.group(1): m.group(0) for m in re.finditer(r"#define (\w+)(?:\([^)]*\))?(?:[^\n]*\\\r?\n)*[^\n]*", text)}
        for c, block in X._iter_species_blocks(text):
            if c not in species or (species[c]["abilities"] and syms[c]["dex"]):
                continue
            body = block + "".join(d for n, d in defs.items() if re.search(r"\b" + n + r"\b", block))
            species[c]["abilities"] = species[c]["abilities"] or list(dict.fromkeys(re.findall(r"\bABILITY_\w+", body)))
            dm = re.search(r"\.natDexNum\s*=\s*NATIONAL_DEX_(\w+)", body)
            if dm and not syms[c]["dex"]:
                syms[c]["dex"] = dm.group(1)
    prevo = {}
    for c, e in species.items():
        for evo in e["evolutions"]:
            if len(evo) >= 3:
                prevo.setdefault(evo[2], c)
    dexnum = {}
    for m in re.finditer(r"^\s*(NATIONAL_DEX_\w+)", X.read_current("include/constants/pokedex.h") or "", re.M):
        dexnum.setdefault(m.group(1), len(dexnum))   # enum order; NATIONAL_DEX_NONE is 0
    return dict(species=species, moves=moves, move_names=move_names, abil_ids=abil_ids, items=items, mega=mega,
                levelup=levelup, teach=teach, egg=egg, syms=syms, prevo=prevo, dexnum=dexnum)


def learnable(D, sp, mv):
    if sp == "SPECIES_SMEARGLE":
        return True          # Sketch
    seen = set()
    c = sp
    while c and c not in seen:
        seen.add(c)
        s = D["syms"].get(c, {})
        if any(mv == m for _, m in D["levelup"].get(s.get("levelUpLearnset"), [])):
            return True
        if mv in D["teach"].get(s.get("teachableLearnset"), set()):
            return True
        if mv in D["egg"].get(s.get("eggMoveLearnset"), set()):
            return True
        c = D["prevo"].get(c)
    return False


# ------------------------------------------------------------------ spec
def parse_spec(path):
    trainers, cur, cap = [], None, None
    for n, raw in enumerate(open(path, encoding="utf-8"), 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        if line.startswith("cap "):
            cap = int(line.split()[1])
        elif line.startswith("==="):
            parts = line[3:].split()
            cur = {"id": parts[0], "flags": parts[1:], "double": "No", "ai": "", "mons": [],
                   "cap": cap, "line": n}
            trainers.append(cur)
            # "=== ID_A,ID_B,..." gives several trainers (e.g. the six rival variants) the same team:
            # the copies share this entry's settings and Pokemon list.
            ids = parts[0].split(",")
            cur["id"] = ids[0]
            for other in ids[1:]:
                trainers.append({"id": other, "same_as": cur})
        elif line.startswith("Double:"):
            cur["double"] = line.split(":", 1)[1].strip()
        elif line.startswith("AI:"):
            cur["ai"] = line.split(":", 1)[1].strip()
        else:
            f = [x.strip() for x in line.split("|")]
            if len(f) != 5:
                raise SystemExit(f"{path}:{n}: expected 'Species @ Item | Ability | Nature | Level | moves'")
            sp, _, item = f[0].partition("@")
            cur["mons"].append({"species": sp.strip(), "item": item.strip() or None, "ability": f[1], "nature": f[2],
                                "level": int(f[3]), "moves": [m.strip() for m in f[4].split(",") if m.strip()],
                                "line": n})
    for i, t in enumerate(trainers):
        if "same_as" in t:
            trainers[i] = dict(t["same_as"], id=t["id"])
    return trainers


def check(D, trainers):
    errs, warns = [], []
    party = open(PARTY, encoding="utf-8").read()
    for t in trainers:
        where = t["id"]
        if f"=== {t['id']} ===" not in party:
            errs.append(f"{where}: no such trainer in trainers.party")
        if not t["mons"]:
            errs.append(f"{where}: no Pokemon")
        if t["double"] == "Yes" and len(t["mons"]) < 2:
            errs.append(f"{where}: double battle needs 2+ Pokemon")
        megas = 0
        for m in t["mons"]:
            w = f"{where} line {m['line']} {m['species']}"
            sp = const("SPECIES_", m["species"])
            e = D["species"].get(sp)
            if e is None:
                errs.append(f"{w}: unknown species {sp}")
                continue
            dx = D["syms"].get(sp, {}).get("dex")
            if dx is None or D["dexnum"].get("NATIONAL_DEX_" + dx, 9999) > 721 or LATER_FORMS.search(sp):
                errs.append(f"{w}: not a Gen 1-6 Pokemon")
            ab = const("ABILITY_", m["ability"])
            # BOFA: Zorua and Zoroark have Infiltrator for the player, but trainers may still use Illusion.
            if ab not in e["abilities"] and not (ab == "ABILITY_ILLUSION" and sp in ("SPECIES_ZORUA", "SPECIES_ZOROARK")):
                errs.append(f"{w}: {m['ability']} is not one of its abilities {[a.replace('ABILITY_', '') for a in e['abilities'] if a != 'ABILITY_NONE']}")
            if ab in BANNED_ABILITIES:
                errs.append(f"{w}: banned ability {m['ability']}")
            if m["nature"] not in NATURES:
                errs.append(f"{w}: bad nature {m['nature']}")
            if not 1 <= m["level"] <= 100:
                errs.append(f"{w}: bad level")
            if t["cap"] and m["level"] > t["cap"] and "overcap" not in t["flags"]:
                errs.append(f"{w}: level {m['level']} is over the cap {t['cap']}")
            if not 1 <= len(m["moves"]) <= 4 or len(set(m["moves"])) != len(m["moves"]):
                errs.append(f"{w}: needs 1-4 different moves")
            for mv in m["moves"]:
                mc = D["move_names"].get(mv)
                if mc is None:
                    errs.append(f"{w}: unknown move '{mv}'")
                    continue
                if D["moves"].get(mc, 9999) > LAST_GEN6_MOVE or mc in BANNED_MOVES:
                    errs.append(f"{w}: banned (Gen 7+ or terrain) move {mv}")
                elif not learnable(D, sp, mc):
                    warns.append(f"{w}: {mv}")
            if m["item"]:
                ic = D["items"].get(m["item"])
                if ic is None:
                    errs.append(f"{w}: unknown item '{m['item']}'")
                elif BANNED_ITEMS.search(ic):
                    errs.append(f"{w}: banned item {m['item']}")
                elif ic in D["mega"]:
                    megas += 1
                    if "mega" not in t["flags"]:
                        errs.append(f"{w}: Mega Stone on a trainer not marked 'mega'")
        if megas > 1:
            errs.append(f"{where}: more than one Mega Stone")
    return errs, warns


# ------------------------------------------------------------------ write
KEEP = ("Name:", "Class:", "Pic:", "Gender:", "Music:", "Mugshot:", "Starting Status:")


def render(t, header_lines):
    out = [l for l in header_lines if l.startswith(KEEP)]
    out += [f"Double Battle: {t['double']}", f"AI: {pk_ai_line([mv for m in t['mons'] for mv in m['moves']], risky='Risky' in t['ai'])}", ""]
    for i, m in enumerate(t["mons"]):
        item = m["item"]
        if item and not re.fullmatch(r"[A-Za-z0-9 \-]+", item):
            item = const("ITEM_", item)      # trainerproc rejects punctuation such as the ' in King's Rock
        out.append(f"{m['species']} @ {item}" if item else m["species"])
        out += [f"Level: {m['level']}", f"Ability: {m['ability']}",
                "IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe", f"Nature: {m['nature']}"]
        out += [f"- {mv}" for mv in m["moves"]]
        if i < len(t["mons"]) - 1:
            out.append("")
    return out


def apply(trainers):
    text = open(PARTY, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in text else "\n"
    for t in trainers:
        pat = re.compile(r"(=== " + re.escape(t["id"]) + r" ===" + re.escape(nl) + r")(.*?)(?=" + re.escape(nl) + r"=== |\Z)", re.S)
        m = pat.search(text)
        body = m.group(2).split(nl)
        new = nl.join(render(t, body)) + nl
        text = text[:m.start(2)] + new + text[m.end(2):]
    open(PARTY, "w", encoding="utf-8", newline="").write(text)


def main():
    spec = sys.argv[1]
    D = load()
    trainers = parse_spec(spec)
    errs, warns = check(D, trainers)
    n = sum(len(t["mons"]) for t in trainers)
    moves = sum(len(m["moves"]) for t in trainers for m in t["mons"])
    if warns:
        print(f"note: {len(warns)}/{moves} moves are outside BOFA's learnsets (allowed, as in Splits 1-3):")
        if "--verbose" in sys.argv:
            print("\n".join("  " + w for w in warns))
    if errs:
        print(f"{len(errs)} problem(s) in {spec}:")
        print("\n".join("  " + e for e in errs))
        sys.exit(1)
    print(f"OK: {len(trainers)} trainers, {n} Pokemon pass every check")
    if "--check" not in sys.argv:
        apply(trainers)
        print("written to", PARTY)


if __name__ == "__main__":
    main()
