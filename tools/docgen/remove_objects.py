"""Remove object events from a map and renumber its LOCALID_* constants to match.

Objects are numbered by position in map.json, so deleting one shifts every later number.
This deletes the objects whose script is named, then rewrites `.set LOCALID_X, N` (scripts.inc)
or `const LOCALID_X = N` (scripts.pory) so each still points at the same object. A LOCALID that
pointed at a removed object stops the run. After a .pory edit, regenerate scripts.inc.

usage: python -I tools/docgen/remove_objects.py MapName ScriptLabel [ScriptLabel ...]
"""
import json, os, re, sys


def main():
    m, labels = sys.argv[1], set(sys.argv[2:])
    path = f"data/maps/{m}/map.json"
    raw = open(path, encoding="utf-8").read()
    j = json.loads(raw)
    objs = j["object_events"]
    gone = [i + 1 for i, o in enumerate(objs) if o["script"] in labels]
    missing = labels - {o["script"] for o in objs}
    if missing:
        sys.exit(f"not on {m}: {sorted(missing)}")
    remap, n = {}, 0
    for i in range(1, len(objs) + 1):
        if i not in gone:
            n += 1
            remap[i] = n
    for fn in ("scripts.pory", "scripts.inc"):
        p = f"data/maps/{m}/{fn}"
        if not os.path.exists(p):
            continue
        s = open(p, encoding="utf-8", newline="").read()

        def fix(mm):
            old = int(mm.group(3))
            if old in gone:
                sys.exit(f"{fn}: {mm.group(2)} points at a removed object ({old})")
            return f"{mm.group(1)}{remap.get(old, old)}"
        s2 = re.sub(r"(?m)^(\s*(?:\.set|const)\s+(LOCALID_\w+)\s*[,=]\s*)(\d+)", fix, s)
        if s2 != s:
            open(p, "w", encoding="utf-8", newline="").write(s2)
            print(f"renumbered LOCALIDs in {fn}")
        break
    j["object_events"] = [o for i, o in enumerate(objs, 1) if i not in gone]
    nl = "\r\n" if "\r\n" in raw else "\n"
    open(path, "w", encoding="utf-8", newline=nl).write(json.dumps(j, indent=2, ensure_ascii=False) + "\n")
    print(f"{m}: removed objects {gone}")


if __name__ == "__main__":
    main()
