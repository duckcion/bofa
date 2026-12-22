"""PK-style (Gen 4 Platinum) AI flags for custom trainers.

Every custom trainer gets PK's base set, Basic + Evaluate Attack + Expert, which here is
"Basic Trainer" (Check Bad Move + Try To Faint + Check Viability), plus Omniscient, because the
Gen 4 AI already reads the player's moves and ability. There is no smart switching, since Gen 4
trainers barely switch.

PK's per-trainer extras are chosen from the team's moves:
  Setup First Turn ("Status" in the PK docs) -> Force Setup First Turn: the team runs setup moves
  Baton Pass                                 -> Prefer Baton Pass:     the team has Baton Pass
  Weather                                    -> Powerful Status:       the team sets weather by move
  Risky                                      -> Risky:                 chosen by hand (AI: Risky in a spec)

Usage: python pk_ai.py          rewrites the AI line of every custom trainer in trainers.party
       apply_teams.py imports pk_ai_line() so re-applying a spec keeps the same flags.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PARTY = os.path.join(ROOT, "src", "data", "trainers.party")


def _key(move):
    return re.sub(r"[^a-z0-9]", "", move.lower().replace("move_", ""))


SETUP = {_key(m) for m in (
    "Swords Dance", "Dragon Dance", "Calm Mind", "Nasty Plot", "Bulk Up", "Quiver Dance", "Shell Smash",
    "Coil", "Agility", "Rock Polish", "Autotomize", "Shift Gear", "Belly Drum", "Curse", "Geomancy",
    "Tail Glow", "Hone Claws", "Work Up", "Growth", "Cosmic Power", "Iron Defense", "Amnesia",
    "Cotton Guard", "Acid Armor", "Defend Order")}
BATON = {_key("Baton Pass")}
WEATHER = {_key(m) for m in ("Rain Dance", "Sunny Day", "Sandstorm", "Hail")}


def pk_ai_line(moves, risky=False):
    """moves: every move on the team. Returns the trainers.party AI value."""
    ks = {_key(m) for m in moves}
    flags = ["Basic Trainer", "Omniscient"]
    if ks & SETUP:
        flags.append("Force Setup First Turn")
    if ks & BATON:
        flags.append("Prefer Baton Pass")
    if ks & WEATHER:
        flags.append("Powerful Status")
    if risky:
        flags.append("Risky")
    return " / ".join(flags)


def custom_ids():
    sys.path.insert(0, os.path.join(ROOT, "tools", "docgen"))
    import split1_plan as P
    ids = set()
    for sp in ("Split 1", "Split 2", "Split 3"):
        ids |= {t[0] for t in P.FIGHT_ORDER[sp]}
    tdir = os.path.join(ROOT, "tools", "trainers")
    for f in sorted(os.listdir(tdir)):
        if f.startswith("split") and f.endswith(".txt"):
            for line in open(os.path.join(tdir, f), encoding="utf-8"):
                m = re.match(r"=== ([A-Z0-9_,]+)", line)
                if m:
                    ids |= set(m.group(1).split(","))
    ids |= {f"TRAINER_{r}_PETALBURG_{s}" for r in ("BRENDAN", "MAY") for s in ("TREECKO", "TORCHIC", "MUDKIP")}
    return ids


def main():
    ids = custom_ids()
    s = open(PARTY, encoding="utf-8", newline="").read()
    parts = re.split(r"(?m)^(=== TRAINER_\w+ ===)", s)
    counts, seen = {}, set()
    for i in range(1, len(parts), 2):
        tid = parts[i][4:-4]
        if tid not in ids:
            continue
        body = parts[i + 1]
        m = re.search(r"(?m)^AI: ([^\r\n]*)", body)
        if not m:
            continue
        moves = re.findall(r"(?m)^- ([^\r\n]+)", body)
        line = pk_ai_line(moves, risky="Risky" in m.group(1))
        parts[i + 1] = body[:m.start(1)] + line + body[m.end(1):]
        seen.add(tid)
        for f in line.split(" / ")[2:]:
            counts[f] = counts.get(f, 0) + 1
    open(PARTY, "w", encoding="utf-8", newline="").write("".join(parts))
    print(f"{len(seen)} custom trainers set to PK AI; extras: {counts}")
    missing = sorted(ids - seen)
    if missing:
        print("not found in trainers.party:", missing)


if __name__ == "__main__":
    main()
