"""Mt. Chimney's crater and the Magma Hideout (all but the 3F_2R armory), drawn with lava. Run: python tools/maps/volcano.py [names]
Also fills two empty slots (933, 934) of the Lavaridge tileset with plank bridges over lava."""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from paint import GROUND, ROOT, SOLID, Map, nine

G, LAVA, V = "gTileset_General", "gTileset_Lavaridge", "v"
ROCK = [616, 617, 618, 624, 625, 626, 632, 628, 634]
SHORE = {616: 531, 617: 931, 618: 533, 624: 649, 626: 838, 632: 539, 628: 839, 634: 541}
BORDER = [625 | SOLID] * 4


def bridges():
    d = os.path.join(ROOT, "data", "tilesets", "secondary", "lavaridge")
    for f, size, new in (("metatiles.bin", 16, [struct.pack("<8H", *[0x6260] * 4, 0x8359, 0x835A, 0x8359, 0x835A),
                                              struct.pack("<8H", *[0x6260] * 4, 0x833B, 0x833B, 0x834B, 0x834B)]),
                         ("metatile_attributes.bin", 2, [struct.pack("<H", 0x1000)] * 2)):
        p = os.path.join(d, f)
        b = bytearray(open(p, "rb").read())
        for i, v in enumerate(new):
            b[(421 + i) * size:(422 + i) * size] = v
        open(p, "wb").write(b)


class Volcano(Map):
    """'#' rock (2 thick or more), '.' floor, ',' dotted floor, 'v' lava, 'H' bridge walked up and down, '=' bridge walked
    left and right. Floor that touches lava becomes a solid rim, so a path needs one extra tile on each side."""

    def __init__(self, w, h, fill="#", seed=1, floor=930):
        super().__init__(w, h, fill, seed)
        self.floor = floor

    def base(self, name):
        """Start from the original map; cells keep their old look until they are repainted with cut()."""
        b = open(os.path.join(ROOT, "tools", "maps", "base", name + ".bin"), "rb").read()
        for i, v in enumerate(struct.unpack(f"<{self.w * self.h}H", b)):
            x, y = i % self.w, i // self.w
            self.fix[(x, y)] = v
            self.g[y][x] = V if v & 1023 in (701, 819, 540) else "#" if v & SOLID else "."

    def oval(self, c, x0, y0, x1, y1, n=2):
        """Rectangle with its corners rounded off by n steps."""
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if min(x - x0, x1 - x) + min(y - y0, y1 - y) >= n:
                    self.g[y][x] = c

    def cut(self, x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.fix.pop((x, y), None)

    def box(self, name, w, x0, y0, x1, y1, *spots):
        """Copy machines out of one of the original hideout maps."""
        b = open(os.path.join(ROOT, "tools", "maps", "base", "MagmaHideout_" + name + ".bin"), "rb").read()
        for dx, dy in spots:
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    v = struct.unpack_from("<H", b, (y * w + x) * 2)[0]
                    self.fix[(dx + x - x0, dy + y - y0)] = v

    def drill(self, *spots):
        self.box("2F_3R", 60, 11, 11, 12, 12, *spots)

    def crate(self, *spots):
        self.box("3F_2R", 24, 14, 9, 15, 11, *spots)

    def radar(self, *spots):
        self.box("3F_2R", 24, 11, 9, 12, 11, *spots)

    def reactor(self, *spots):
        self.box("3F_2R", 24, 10, 6, 16, 8, *spots)

    def door(self, x, y):
        self.fix[(x, y - 1)], self.fix[(x, y)] = 598 | SOLID, 606 | GROUND

    def exit(self, x, y):
        self.fix[(x, y)] = 520 | GROUND
        for i in range(3):
            self.fix[(x - 1 + i, y + 1)] = (525 + i) | SOLID

    def drop(self, x, y, n=2):
        """One-way ledge through a wall band two tiles high, starting at row y."""
        for i in range(n):
            self.g[y][x + i] = "."
            self.g[y + 1][x + i] = "."
            self.fix[(x + i, y + 1)] = 746 | SOLID

    def block(self, x, y):
        if (x, y) in self.fix:
            return self.fix[(x, y)]
        a, c = self.at, self.at(x, y)
        near = (a(x, y - 1), a(x, y + 1), a(x - 1, y), a(x + 1, y))
        if c == V:
            return (819 if self.rnd.random() < 0.28 else 701) | SOLID
        if c == "H":
            return 933 | GROUND
        if c == "=":
            return 934 | GROUND
        if c == "#":
            n = [q == "#" for q in near]
            if all(n):
                for k, (i, j) in zip((635, 636, 639, 639), ((1, 1), (-1, 1), (1, -1), (-1, -1))):
                    if a(x + i, y + j) != "#":
                        return k | SOLID
                return (787 if self.rnd.random() < 0.02 else 625) | SOLID
            if V in near:
                return SHORE[nine(*(q != V for q in near), ROCK)] | SOLID
            return nine(*n, ROCK) | SOLID
        if V in near:                                   # rim of a path or island
            return SHORE[nine(*(q != V for q in near), ROCK)] | SOLID
        if a(x + 1, y + 1) == V and a(x + 1, y) in "#.," and a(x, y + 1) in "#.,":
            return 635 | SOLID
        if a(x - 1, y + 1) == V and a(x - 1, y) in "#.," and a(x, y + 1) in "#.,":
            return 636 | SOLID
        if V in (a(x - 1, y - 1), a(x + 1, y - 1)):
            return 932 | GROUND
        if c == ",":
            return (784 if self.rnd.random() < 0.06 else 776) | GROUND
        return (787 if self.rnd.random() < 0.04 else self.floor) | GROUND


def chimney():
    """Maxie waits on a rock island in a lake of lava; one causeway leads out to it."""
    m = Volcano(40, 47, seed=5, floor=625)
    m.base("MtChimney")
    m.cut(10, 0, 27, 16)
    m.rect(".", 10, 7, 27, 16)
    m.rect("#", 9, 0, 13, 5)
    m.rect(V, 14, 0, 24, 6)
    m.oval(V, 12, 5, 25, 15, 2)
    m.oval(".", 14, 6, 23, 12, 2)                # island
    m.rect("#", 15, 3, 22, 6)                    # its peak
    m.rect(V, 14, 4, 14, 6)
    m.rect(V, 23, 4, 23, 6)
    m.rect(".", 17, 12, 20, 16)                  # causeway
    m.fix[(20, 7)] = 772 | SOLID                 # meteorite machine
    m.fix[(20, 6)] = 853 | SOLID
    return m, BORDER


def hide_1f():
    m = Volcano(36, 31, seed=11)
    m.rect(".", 5, 8, 24, 22)
    m.oval(V, 3, 8, 26, 22, 3)
    m.rect(V, 3, 20, 5, 22)
    m.rect(V, 24, 20, 26, 22)
    m.rect(".", 7, 23, 33, 28)                   # shore by the way in
    m.rect(".", 3, 25, 5, 27)                    # alcove behind the boulders
    m.rect(".", 6, 26, 6, 26)
    m.oval(".", 5, 13, 12, 17, 1)                   # islands and bridges
    m.rect("H", 9, 18, 9, 22)
    m.rect("=", 13, 15, 16, 15)
    m.oval(".", 17, 13, 23, 18, 1)
    m.rect("H", 20, 8, 20, 12)
    m.rect(".", 12, 3, 25, 7)                    # far shore
    m.rect(".", 29, 16, 33, 20)                  # back doors, one way down
    m.rect("#", 27, 8, 28, 22)
    m.rect("#", 27, 21, 35, 22)
    m.drop(30, 21)
    m.exit(15, 28)
    m.door(22, 2)
    m.door(30, 15)
    m.door(32, 15)
    m.crate((25, 25))
    m.radar((27, 25))
    m.drill((13, 4), (15, 4))
    return m, BORDER


def hide_2f2():
    m = Volcano(36, 28, seed=12)
    m.rect(V, 8, 4, 28, 24)
    m.rect(".", 2, 4, 7, 24)                     # west shelf
    m.rect("=", 8, 7, 12, 7)
    m.oval(".", 13, 4, 21, 10, 1)                   # north island
    m.rect("=", 22, 7, 23, 7)
    m.oval(".", 24, 5, 26, 9, 0)                    # Flame Orb rock
    m.rect("H", 17, 11, 17, 14)
    m.oval(".", 13, 15, 21, 21, 2)                  # south island
    m.rect("H", 17, 22, 17, 22)
    m.rect(".", 15, 23, 19, 24)
    m.rect("#", 8, 25, 28, 27)
    m.rect("=", 22, 18, 28, 18)
    m.rect(".", 29, 4, 33, 24)                   # east shelf
    m.rect("#", 2, 13, 3, 15)
    m.rect("#", 32, 11, 33, 13)
    m.exit(4, 24)
    m.door(31, 3)
    m.radar((2, 16))
    m.crate((32, 19))
    m.drill((14, 5), (19, 5))
    return m, BORDER


def hide_2f1():
    """The drill bay: long halls joined at alternate ends, split by streams of lava."""
    m = Volcano(32, 31, seed=13)
    m.rect(".", 2, 3, 29, 8)
    m.rect(".", 2, 12, 29, 17)
    m.rect(".", 2, 21, 29, 27)
    m.rect(".", 25, 18, 27, 20)
    m.rect(".", 4, 9, 6, 11)
    m.rect(V, 12, 21, 15, 27)
    m.rect(V, 15, 12, 18, 17)
    m.rect(V, 13, 3, 16, 8)
    m.rect("=", 12, 24, 15, 24)
    m.rect("=", 15, 14, 18, 14)
    m.rect("=", 13, 6, 16, 6)
    m.exit(5, 27)
    m.door(26, 2)
    m.door(21, 2)
    m.drill((2, 21), (4, 21), (6, 21), (18, 21), (20, 21), (22, 26), (24, 26), (7, 12), (9, 12), (20, 12), (22, 12), (28, 12))
    m.crate((8, 25), (9, 3), (28, 21))
    m.radar((18, 25), (28, 15), (2, 3))
    return m, BORDER


def hide_3f1():
    """The furnace: a ring of rock round a lake of lava, with the workshop door behind it."""
    m = Volcano(30, 28, seed=14)
    m.rect(".", 2, 3, 27, 24)
    m.oval(V, 8, 8, 21, 18, 3)
    m.oval(".", 12, 11, 17, 15, 1)                  # Flamethrower rock
    m.rect("H", 14, 16, 14, 18)
    m.rect("#", 2, 12, 4, 14)
    m.rect("#", 25, 12, 27, 14)
    m.rect("#", 17, 19, 19, 24)
    m.rect(V, 16, 18, 18, 18)
    m.exit(23, 24)
    m.exit(5, 24)
    m.door(14, 2)
    m.crate((26, 21), (17, 3))
    m.radar((10, 3))
    m.reactor((9, 22))
    m.drill((2, 16), (26, 8))
    return m, BORDER


def flue(seed):
    def draw():
        """The way back up: one long causeway through the flue."""
        m = Volcano(18, 22, seed=seed)
        m.rect(".", 2, 6, 15, 15)
        m.oval(V, 2, 6, 15, 15, 1)
        m.rect(".", 3, 3, 14, 5)
        m.rect(".", 3, 16, 14, 18)
        m.oval(".", 6, 10, 11, 12, 1)
        m.rect("H", 8, 6, 8, 9)
        m.rect("H", 9, 13, 9, 15)
        m.door(8, 2)
        m.exit(9, 18)
        m.drill((3, 17), (13, 17), (3, 3), (13, 3))
        return m, BORDER
    return draw


def hide_4f():
    """Groudon's lake. The path runs all the way round it to Maxie's altar."""
    m = Volcano(42, 34, seed=16)
    m.rect(".", 2, 3, 38, 6)                     # north gallery
    m.rect(".", 2, 3, 5, 29)                     # west gallery
    m.oval(V, 8, 9, 30, 24, 0)
    m.rect(".", 2, 25, 22, 30)                   # south gallery
    m.oval(".", 15, 17, 25, 22, 1)                  # altar
    m.rect(".", 18, 23, 20, 24)                  # neck: Tabitha
    m.rect("=", 26, 20, 30, 20)
    m.rect(".", 31, 13, 38, 24)                  # east shelf, only from the altar
    m.rect(V, 9, 25, 12, 30)                     # lava falls across the galleries
    m.rect(V, 24, 3, 27, 6)
    m.rect(V, 2, 15, 5, 18)
    m.rect("=", 9, 29, 12, 29)
    m.rect("=", 24, 5, 27, 5)
    m.rect("H", 4, 15, 4, 18)
    m.door(36, 2)
    m.door(35, 12)
    m.crate((20, 19), (31, 3), (2, 8), (33, 22))
    m.radar((18, 3), (36, 22))
    m.drill((9, 3), (11, 3), (13, 3), (15, 27), (37, 15))
    m.fix[(21, 17)] = 868 | SOLID                # control stand
    m.fix[(21, 16)] = 860 | SOLID
    return m, BORDER


MAPS = {"MtChimney": chimney, "MagmaHideout_1F": hide_1f, "MagmaHideout_2F_1R": hide_2f1, "MagmaHideout_2F_2R": hide_2f2,
        "MagmaHideout_2F_3R": flue(21), "MagmaHideout_3F_1R": hide_3f1, "MagmaHideout_3F_3R": flue(22), "MagmaHideout_4F": hide_4f}

if __name__ == "__main__":
    import re
    from paint import save
    bridges()
    p = os.path.join(ROOT, "data", "layouts", "layouts.json")
    t = open(p, encoding="utf-8", newline="").read()
    for name in sys.argv[1:] or MAPS:
        m, border = MAPS[name]()
        if name != "MtChimney":
            save(name, m, border)
        else:
            open(os.path.join(ROOT, "data", "layouts", name, "map.bin"), "wb").write(m.bin())
        t = re.sub(r'("name": "%s_Layout",\s+"width": )\d+(,\s+"height": )\d+' % name, lambda q: f"{q[1]}{m.w}{q[2]}{m.h}", t)
        print(name, m.w, m.h)
    open(p, "w", encoding="utf-8", newline="").write(t)
