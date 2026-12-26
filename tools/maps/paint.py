"""Small map painter: draw terrain with letters, get finished map.bin blocks with the right edge tiles.

Terrain letters (outdoor, gTileset_General):
  . grass   , plain ground of the cliff set   T dense forest   O round tree (placed with tree())   S sand path
  P pond    w ocean    b beach    M rock/cliff mass    t tall grass   L long grass   f flower rows   m mud (Fortree)
Ice caves use '#' wall, '.' snow floor, 'i' sliding ice, 'o' boulder.
"""
import json
import os
import random
import struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SOLID, GROUND, WATER = 0x0400, 0x3000, 0x1000


def nine(up, down, left, right, t):
    """t = [TL, T, TR, L, C, R, BL, B, BR]; flags say whether the neighbour is the same terrain."""
    r = 0 if not up else 2 if not down else 1
    c = 0 if not left else 2 if not right else 1
    return t[r * 3 + c]


GRASS_ROCK = [104, 105, 106, 112, 113, 114, 120, 121, 122]
SAND_ROCK = [128, 129, 130, 136, 113, 138, 144, 145, 146]
WATER_ROCK = [370, 379, 372, 378, 113, 380, 386, 121, 388]
OLIVE_ROCK = [568, 569, 570, 576, 577, 578, 584, 585, 586]
FLOWERS = [535, 526, 533, 524, 531, 522, 529, 520, 527]


class Map:
    def __init__(self, w, h, fill=".", seed=1, rock=GRASS_ROCK, outside=None, left=None):
        self.w, self.h = w, h
        self.g = [[fill] * w for _ in range(h)]
        self.fix = {}                 # (x, y) -> raw block
        self.rnd = random.Random(seed)
        self.rock = rock
        self.left = left              # terrain past the left edge only
        self.outside = outside        # terrain assumed past the edge (None = same as the edge cell)

    def at(self, x, y):
        if 0 <= x < self.w and 0 <= y < self.h:
            return self.g[y][x]
        if x < 0 and self.left:
            return self.left
        return self.outside or self.g[min(max(y, 0), self.h - 1)][min(max(x, 0), self.w - 1)]

    def rect(self, c, x0, y0, x1, y1):
        for y in range(max(0, y0), min(self.h, y1 + 1)):
            for x in range(max(0, x0), min(self.w, x1 + 1)):
                self.g[y][x] = c

    def path(self, c, pts, width=2):
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            self.rect(c, min(x0, x1), min(y0, y1), max(x0, x1) + width - 1, max(y0, y1) + width - 1)

    def rows(self, x, y, lines, skip=" "):
        for j, l in enumerate(lines):
            for i, c in enumerate(l):
                if c not in skip and 0 <= x + i < self.w and 0 <= y + j < self.h:
                    self.g[y + j][x + i] = c

    def blob(self, c, cx, cy, rx, ry, wob=0.18):
        for y in range(self.h):
            for x in range(self.w):
                if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1 + self.rnd.uniform(-wob, wob):
                    self.g[y][x] = c

    def put(self, x, y, ids, flags=GROUND):
        """Stamp raw metatiles; ids is a list of rows. An id written as (id, flags) overrides the flags."""
        for j, row in enumerate(ids):
            for i, v in enumerate(row):
                if v is not None:
                    a, f = v if isinstance(v, tuple) else (v, flags)
                    self.fix[(x + i, y + j)] = a | f

    def stamp(self, name, x0, y0, x1, y1, dx, dy, skip=()):
        """Copy a rectangle of another map (same tilesets), e.g. a house from SlateportCity."""
        path = os.path.join(ROOT, "data", "layouts", "layouts.json")
        with open(path) as f:
            lay = next(l for l in json.load(f)["layouts"] if l.get("id") and l["blockdata_filepath"].split("/")[-2] == name)
        with open(os.path.join(ROOT, lay["blockdata_filepath"]), "rb") as f:
            b = f.read()
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                v = struct.unpack_from("<H", b, (y * lay["width"] + x) * 2)[0]
                if v & 1023 not in skip:
                    self.fix[(dx + x - x0, dy + y - y0)] = v

    def tree(self, *spots):
        """Round 2x2 trees."""
        for x, y in spots:
            self.rect("O", x, y, x + 1, y + 1)

    def fence(self, x0, y0, x1, y1, gaps=()):
        T = {(0, 0): 312, (1, 0): 314, (0, 1): 328, (1, 1): 330}
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                if x in (x0, x1) or y in (y0, y1):
                    if (x, y) in gaps:
                        continue
                    k = (int(x == x1), int(y == y1))
                    v = T[k] if x in (x0, x1) and y in (y0, y1) else 329 if y in (y0, y1) else 320 if x == x0 else 322
                    self.fix[(x, y)] = v | SOLID

    # ------------------------------------------------------------ terrain -> block
    def block(self, x, y):
        if (x, y) in self.fix:
            return self.fix[(x, y)]
        a = self.at
        c = a(x, y)
        n = lambda s: (a(x, y - 1) in s, a(x, y + 1) in s, a(x - 1, y) in s, a(x + 1, y) in s)
        if c == "T":
            return (self.rnd.choice((198, 199)) if a(x, y + 1) == "T" else self.rnd.choice((22, 23))) | SOLID
        if c == "O":
            # which corner of its 2x2 tree is this?
            top = self.treetop(x, y)
            left = self.treeleft(x, y)
            below = a(x, y + 1) == "O"
            if top:
                return (468 if left else 469) | SOLID
            return ((476 if left else 477) if below else (484 if left else 485)) | SOLID
        up_tree = a(x, y + 1) == "T"
        if c in ".,":
            if up_tree:
                return self.rnd.choice((14, 15)) | GROUND
            if a(x, y + 1) == "O":
                return (462 if self.treeleft(x, y + 1) else 463) | GROUND
            if a(x, y - 1) == "P":
                return 2 | GROUND
            return 1 | GROUND
        if c == "t":
            return (37 if up_tree else 13) | GROUND
        if c == "L":
            return (21 if a(x, y + 1) == "L" else 520) | GROUND
        if c == "f":
            return FLOWERS[(x - y) % 9] | GROUND
        if c == "S":
            return nine(*n("S"), [280, 281, 282, 288, 289, 290, 296, 297, 298]) | GROUND
        if c == "m":
            if up_tree:
                return 630 | GROUND
            return nine(*n("mp"), [648, 649, 650, 656, 657, 658, 664, 665, 666]) | GROUND
        if c == "p":          # puddle in mud or grass
            u, d, l, r = n("p")
            if a(x - 1, y) in "mp" and a(x + 1, y) in "mp" and a(x, y - 1) in "mp" and a(x, y + 1) in "mp":
                t = [628, 209, 629, 209, 209, 209, 636, 209, 637]
            else:
                t = [200, 201, 202, 208, 209, 210, 216, 217, 218]
            return nine(u, d, l, r, t) | GROUND
        if c == "P":
            u, d, l, r = n("P")
            if u and d and l and r:
                return (192 if a(x - 1, y - 1) != "P" else 194 if a(x + 1, y - 1) != "P" else 161) | WATER
            if u and not l and a(x - 1, y - 1) == "P":
                return 204 | WATER
            if u and not r and a(x + 1, y - 1) == "P":
                return 203 | WATER
            if up_tree:
                return 45 | WATER
            return nine(u, True, l, r, [176, 177, 178, 184, 161, 186, 184, 161, 186]) | WATER
        if c == "w":
            u, d, l, r = n("w")
            if a(x, y - 1) == "d":
                return 919 | WATER | SOLID
            if set("Q.").intersection((a(x, y - 1), a(x - 1, y), a(x + 1, y))):
                hi = "MNQ."                           # quay or grass straight above the water
                lu, ll, lr = a(x, y - 1) in hi, a(x - 1, y) in hi, a(x + 1, y) in hi
                if lu:
                    return (384 if ll else 385 if lr else 393) | WATER
                if ll:
                    return (400 if a(x - 1, y - 1) in hi else 408) | WATER
                return (402 if a(x + 1, y - 1) in hi else 410) | WATER
            land = "M"
            if a(x, y - 1) in "MNb" or a(x - 1, y) == "N" or a(x + 1, y) == "N":
                land = a(x, y - 1) if a(x, y - 1) in "MN" else "N"
            if a(x, y - 1) == land:
                return (384 if a(x - 1, y) == land else 385 if a(x + 1, y) == land else 393) | WATER
            if a(x - 1, y) == land:
                return (408 if a(x - 1, y - 1) == "w" else 400) | WATER
            if a(x + 1, y) == land:
                return (410 if a(x + 1, y - 1) == "w" else 402) | WATER
            return 368 | WATER
        if c == "b":
            s = "bMN.,TOtk"
            u, d, l, r = n(s)
            if u and d and l and r:
                dg = [a(x + i, y + j) in s for i, j in ((-1, -1), (1, -1), (-1, 1), (1, 1))]
                return ([317, 318, 325, 326][dg.index(False)] if False in dg else 292) | GROUND
            return nine(u, d, l, r, [283, 284, 285, 291, 292, 293, 299, 300, 301]) | GROUND
        if c in "MN":
            u, d, l, r = n("MN")
            near = {a(x, y - 1), a(x, y + 1), a(x - 1, y), a(x + 1, y)}
            k = WATER_ROCK if "w" in near else SAND_ROCK if "b" in near else OLIVE_ROCK if c == "M" and self.rock is OLIVE_ROCK else GRASS_ROCK
            return nine(u, d, l, r, k) | SOLID
        if c == "d":                                  # wooden dock (Slateport tiles added by tiles.py)
            return (928 if a(x, y - 1) == "d" else 918) | GROUND
        if c == "Q":                                  # brick quay with a white kerb along the water
            u, d, l, r = (a(x, y - 1) == "w", a(x, y + 1) == "w", a(x - 1, y) == "w", a(x + 1, y) == "w")
            k = (597 if l else 589 if r else 581) if u else (766 if l else 767 if r else 605) if d else 564 if l else 572 if r else 514
            return k | GROUND | (0 if k == 514 else SOLID)
        if c == "c":                                  # cobbled street
            dg = [a(x + i, y + j) in "cQ" for i, j in ((-1, -1), (1, -1), (-1, 1), (1, 1))]
            u, d, l, r = n("cQ")
            if u and d and l and r and False in dg:
                return [571, 570, 563, 562][dg.index(False)] | GROUND
            return nine(u, d, l, r, [520, 521, 522, 528, 529, 530, 536, 537, 538]) | GROUND
        if c == "q":
            return nine(*n("q"), [464, 465, 466, 472, 473, 474, 480, 481, 482]) | GROUND
        if c == "k":
            return nine(*n("k"), [720, 721, 722, 728, 536, 730, 736, 737, 738]) | GROUND
        raise SystemExit(f"no rule for {c!r} at {x},{y}")

    def stairs(self, x, y, rows=2):
        for j in range(rows):
            self.fix[(x, y + j)], self.fix[(x + 1, y + j)] = 175 | GROUND, 207 | GROUND

    def rough(self, c, x0, x1, y0, y1, over="M", deep=2):
        """Uneven sides: push the wall in or out by a few tiles every two rows."""
        for y in range(y0, y1 + 1, 2):
            a, b = self.rnd.randint(0, deep), self.rnd.randint(0, deep)
            for j in (y, min(y + 1, y1)):
                for x in list(range(x0, x0 + a)) + list(range(x1 - b + 1, x1 + 1)):
                    if self.g[j][x] in ".b":
                        self.g[j][x] = over

    def ledge(self, x, y, rows=2, n=2, sand=False):
        """Gap in a cliff band with a one-way drop at its bottom row."""
        self.rect("b" if sand else ".", x, y, x + n - 1, y + rows - 1)
        for i in range(n):
            self.fix[(x + i, y + rows - 1)] = (151 if sand else 135) | SOLID

    def _run(self, x, y, dx, dy):
        n = 0
        while 0 <= x - dx * (n + 1) < self.w and 0 <= y - dy * (n + 1) < self.h and self.at(x - dx * (n + 1), y - dy * (n + 1)) == "O":
            n += 1
        return n

    def treetop(self, x, y):
        return self._run(x, y, 0, 1) % 2 == 0

    def treeleft(self, x, y):
        return self._run(x, y, 1, 0) % 2 == 0

    def bin(self):
        return struct.pack(f"<{self.w * self.h}H", *(self.block(x, y) for y in range(self.h) for x in range(self.w)))


class Ice(Map):
    """Ice cave (gTileset_Cave). '#' must be at least 2 thick."""

    def block(self, x, y):
        if (x, y) in self.fix:
            return self.fix[(x, y)]
        a = self.at
        c = a(x, y)
        if c == "#":
            n = [a(x, y - 1) == "#", a(x, y + 1) == "#", a(x - 1, y) == "#", a(x + 1, y) == "#"]
            if all(n):
                if a(x + 1, y + 1) != "#":
                    return 891 | SOLID
                if a(x - 1, y + 1) != "#":
                    return 892 | SOLID
                if a(x - 1, y - 1) != "#" or a(x + 1, y - 1) != "#":
                    return 899 | SOLID
                return 897 | SOLID
            return nine(*n, [888, 889, 890, 896, 897, 898, 904, 905, 906]) | SOLID
        if c == "i":
            return 909 | GROUND
        if c == "o":
            return self.rnd.choice((893, 894)) | SOLID
        if a(x, y + 1) == "i" and a(x, y - 1) != "i":
            return 911 | GROUND
        if a(x, y - 1) == "i" and a(x, y + 1) != "i":
            return 903 | GROUND
        return 901 | GROUND


class Cave(Map):
    """Rock cave. '#' wall (at least 2 thick), '.' floor, ',' second floor, 'o' boulder, 'w' water (gTileset_Cave).
    kind = (nine wall tiles, corner tiles for floor at lower right / lower left / upper right / upper left, floors, boulders)"""
    KINDS = {
        "pink": ([792, 793, 794, 800, 819, 802, 808, 809, 810], (796, 797, 804, 804), (795, 801), (816, 817)),
        "green": ([520, 521, 522, 528, 529, 530, 536, 537, 538], (539, 540, 547, 548), (513, 514), (515, 516)),
    }
    SHORE = {792: 830, 793: 818, 794: 831, 800: 838, 802: 839, 808: 836, 810: 837}

    def __init__(self, w, h, kind, seed=1):
        super().__init__(w, h, "#", seed)
        self.kind = self.KINDS[kind]

    def block(self, x, y):
        if (x, y) in self.fix:
            return self.fix[(x, y)]
        a = self.at
        c = a(x, y)
        wall, corner, floor, rocks = self.kind
        if c == "#":
            n = [a(x, y - 1) == "#", a(x, y + 1) == "#", a(x - 1, y) == "#", a(x + 1, y) == "#"]
            if all(n):
                for k, (i, j) in zip(corner, ((1, 1), (-1, 1), (1, -1), (-1, -1))):
                    if a(x + i, y + j) != "#":
                        return k | SOLID
                return wall[4] | SOLID
            k = nine(*n, wall)
            if "w" in (a(x, y - 1), a(x, y + 1), a(x - 1, y), a(x + 1, y)):
                k = self.SHORE.get(k, k)
            return k | SOLID
        if c == "w":
            return 635 | WATER
        if c == "o":
            return self.rnd.choice(rocks) | SOLID
        return floor[c == ","] | GROUND


def save(name, m, border):
    d = os.path.join(ROOT, "data", "layouts", name)
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, "map.bin"), "wb") as f:
        f.write(m.bin())
    with open(os.path.join(d, "border.bin"), "wb") as f:
        f.write(struct.pack("<4H", *border))
