"""Check that every map script's LOCALID_* still points at the object it was written for.

A map's object events are numbered by their position in map.json. Deleting an object renumbers
everything after it, which silently breaks `.set LOCALID_X, N` (cutscenes move the wrong NPC).
This compares each LOCALID against vanilla (the commit before BOFA's first trainer removals) by
the object's graphics, script and flag, and prints any that no longer match.

usage: python -I tools/docgen/check_localids.py      (run from the repo root; set GIT to git.exe)
"""
import json, os, re, subprocess

GIT = os.environ.get("GIT", "git")
BASE = "f867b345c4^"   # last commit before "Remove optional trainers"


def main():
    bad = 0
    for m in sorted(os.listdir("data/maps")):
        if not os.path.exists(f"data/maps/{m}/map.json"):
            continue
        r = subprocess.run([GIT, "show", f"{BASE}:data/maps/{m}/map.json"], capture_output=True, text=True, encoding="utf-8")
        if r.returncode:
            continue   # map added by BOFA
        old = json.loads(r.stdout).get("object_events", [])
        new = json.load(open(f"data/maps/{m}/map.json", encoding="utf-8")).get("object_events", [])
        rs = subprocess.run([GIT, "show", f"{BASE}:data/maps/{m}/scripts.inc"], capture_output=True, text=True, encoding="utf-8").stdout
        oldset = {k: int(v) for k, v in re.findall(r"(?m)^\.set (LOCALID_\w+), (\d+)", rs)}
        for fn in ("scripts.pory", "scripts.inc"):
            p = f"data/maps/{m}/{fn}"
            if not os.path.exists(p):
                continue
            s = open(p, encoding="utf-8").read()
            for name, n in re.findall(r"(?m)^\s*(?:\.set|const)\s+(LOCALID_\w+)\s*[,=]\s*(\d+)", s):
                n = int(n)
                if n > len(new):
                    bad += 1
                    print(f"{m:28} {name:28} {n} is past the last object ({len(new)})")
                    continue
                if name not in oldset:
                    continue
                o = old[oldset[name] - 1]
                ident = (o["graphics_id"], o["script"], o["flag"])
                cand = [i + 1 for i, x in enumerate(new) if (x["graphics_id"], x["script"], x["flag"]) == ident]
                if cand and n not in cand:
                    bad += 1
                    print(f"{m:28} {name:28} is {n}, should be {cand} ({o['graphics_id'][14:]} {o['flag']})")
            break   # a map's .pory is its source when present
    print(f"{bad} problem(s)")


if __name__ == "__main__":
    main()
