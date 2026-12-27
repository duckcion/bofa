"""The seven optional boss rooms and the four houses that lead to them. Rebuild: python tools/maps/boss_rooms.py
Rooms are put together from rooms the game already has (same tilesets), so they need no new art."""
import json
import os
import struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
F, S = 0x3000, 0x0400          # floor, solid
LAY = json.load(open(os.path.join(ROOT, "data", "layouts", "layouts.json")))["layouts"]


class Room:
    def __init__(self, src, cols=None, rows=None):
        l = next(l for l in LAY if l.get("id") == "LAYOUT_" + src)
        w, h = l["width"], l["height"]
        with open(os.path.join(ROOT, l["blockdata_filepath"]), "rb") as f:
            d = struct.unpack(f"<{w * h}H", f.read()[:w * h * 2])
        with open(os.path.join(ROOT, l["border_filepath"]), "rb") as f:
            self.border = f.read()
        self.sets = l["primary_tileset"], l["secondary_tileset"]
        self.g = [[d[y * w + x] for x in (cols or range(w))] for y in (rows or range(h))]

    def put(self, x, y, rows, solid=False):
        for j, r in enumerate(rows):
            for i, v in enumerate(r):
                if v is not None:
                    self.g[y + j][x + i] = v | (S if solid else F)


def study():            # Rustboro: two fossil displays, desks and specimen tubes
    return Room("SLATEPORT_CITY_OCEANIC_MUSEUM_2F", [*range(10), *range(14, 20)])


def cellar():           # Dewford: a ship's hold full of crates
    r = Room("SS_TIDAL_LOWER_DECK", rows=[0, 1, 2, 3, 4, 9, 9, 9, 9, 10, 11, 12])
    r.put(10, 1, [[689, 736, 746]], True)
    r.put(10, 2, [[541, 541, 541], [525, 525, 525], [525, 525, 525]])
    r.put(10, 2, [[639]], True)
    r.put(10, 1, [[689, 689, 689]], True)
    for y in range(5, 9):
        r.put(1, y, [[525] * 16])
    r.put(15, 8, [[736, 738]])
    r.put(13, 3, [[525], [525]])
    return r


def casino():           # Mauville: the back room, two roulette tables and a row of machines
    r = Room("MAUVILLE_CITY_GAME_CORNER", [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 15, 16, 17], range(11))
    r.put(9, 0, [[530] * 6, [538] * 6], True)
    r.put(9, 2, [[516] * 6, [514] * 6, [514] * 6])
    r.put(12, 1, [[559, 559]], True)
    r.put(12, 2, [[567, 567], ])
    r.g[2][12] = r.g[2][13] = 567 | S
    r.put(1, 5, [[514] * 9])                        # clear the slot machines
    for y in range(6, 11):
        r.put(1, y, [[514] * 9])
    r.put(1, 6, [[546, 547], [554, 555], [562, 563]], True)
    r.put(3, 6, [[525], [524], [524]])
    r.put(1, 9, [[532, 516, 533]])
    r.put(6, 10, [[518, 519]])
    r.put(10, 5, [[514] * 5])
    r.put(10, 10, [[514] * 5])
    return r


def bath():             # Lavaridge: a walled hot spring behind the house
    r = Room("LAVARIDGE_TOWN", range(15), range(13))
    w = 15
    for y in range(13):
        r.put(0, y, [[1] * w])
    r.put(0, 0, [[625] * w, [628] * w], True)
    for y in range(2, 13):
        r.put(0, y, [[523]], True)
        r.put(w - 1, y, [[523]], True)
    r.put(1, 12, [[523] * (w - 2)], True)
    for y in range(3, 11):
        r.put(3, y, [[680] * 9])
    p = Room("LAVARIDGE_TOWN", [2, 3, 4, 5, 6, 7], range(2, 8))
    wide = [0, 1, 2, 3, 3, 2, 4, 5]                 # stretch the pool to eight tiles
    for j in range(6):
        for i, k in enumerate(wide):
            r.g[2 + j][3 + i] = p.g[j][k]
    for y in range(2, 7):
        r.put(11, y, [[1, 1, 1]])
    r.put(3, 7, [[680] * 9])
    for x in (2, 12):
        for y in (4, 7, 10):
            r.put(x, y, [[542]], True)
    r.put(6, 11, [[36, 36]])
    r.put(6, 12, [[36, 36]])
    return r


def treetop():          # Fortree: a big tree house around the trunk
    r = Room("FORTREE_CITY_HOUSE1", [0, 1, 2, 2, 2, 3, 4, 5, 6, 6, 6, 7], [0, 1, 2, 3, 4, 4, 4, 5])
    r.put(2, 2, [[985, 985, 988]])
    r.put(2, 3, [[985, 985, 988]])
    r.put(1, 7, [[985] * 4])
    r.put(9, 1, [[992]], True)
    r.put(9, 2, [[1000]])
    return r


def observatory():      # Mossdeep: consoles under the big windows
    r = Room("MOSSDEEP_CITY_SPACE_CENTER_2F")
    r.put(0, 4, [[753] + [752] * 12])
    r.put(0, 5, [[753] + [752] * 12])
    r.put(3, 3, [[752] * 12])
    r.put(4, 6, [[752] * 6, [752] * 6, [752] * 6])
    return r


def shrine():           # Sootopolis: a sunken chamber with four pillars
    return Room("SEALED_CHAMBER_INNER_ROOM", rows=[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 15, 16, 17, 18, 19, 20, 21, 22])


UP = [[808, 809, 810], [816, 523, 818]]


def house(src, x, tiles, floor):
    def make():
        r = Room(src)
        r.put(x, 0, tiles, True)
        r.g[1][x + 1] = tiles[1][1]                 # the doorway itself is walkable, elevation 0
        r.put(x, 2, [[floor] * 3])
        return r
    return make


ROOMS = {"BossRoom_Study": study, "BossRoom_Cellar": cellar, "BossRoom_Casino": casino, "BossRoom_Bathhouse": bath,
         "BossRoom_Treetop": treetop, "BossRoom_Observatory": observatory, "BossRoom_Shrine": shrine,
         "RustboroCity_House1_Boss": house("RUSTBORO_CITY_HOUSE1", 3, UP, 811),
         "DewfordTown_House2_Boss": house("HOUSE4", 5, [[530, 609, 532], [538, 537, 540]], 545),
         "LavaridgeTown_House_Boss": house("HOUSE3", 3, [[530, 609, 532], [538, 523, 540]], 545),
         "MossdeepCity_House1_Boss": house("HOUSE2", 2, [[514, 515, 516], [522, 523, 524]], 548)}

if __name__ == "__main__":
    path = os.path.join(ROOT, "data", "layouts", "layouts.json")
    doc = json.load(open(path))
    for name, make in ROOMS.items():
        r = make()
        d = os.path.join(ROOT, "data", "layouts", name)
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "map.bin"), "wb") as f:
            f.write(b"".join(struct.pack(f"<{len(x)}H", *x) for x in r.g))
        with open(os.path.join(d, "border.bin"), "wb") as f:
            f.write(r.border)
        const = "LAYOUT_" + "".join("_" + c if c.isupper() and i and name[i - 1] != "_" else c for i, c in enumerate(name)).upper()
        e = {"id": const, "name": name + "_Layout", "width": len(r.g[0]), "height": len(r.g), "primary_tileset": r.sets[0],
             "secondary_tileset": r.sets[1], "border_filepath": f"data/layouts/{name}/border.bin",
             "blockdata_filepath": f"data/layouts/{name}/map.bin"}
        old = next((l for l in doc["layouts"] if l.get("id") == const), None)
        if old:
            old.update(e)
        else:
            doc["layouts"].append(e)
        print(const, e["width"], e["height"])
    raw = open(path, newline="").read()
    with open(path, "w", newline="") as f:
        f.write((json.dumps(doc, indent=2) + "\n").replace("\n", "\r\n" if "\r\n" in raw else "\n"))
