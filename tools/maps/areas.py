"""The custom areas from Split 4 on. Each function returns (Map, primary tileset, secondary tileset, border)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from paint import GROUND, OLIVE_ROCK, SOLID, WATER, Ice, Map

G = "gTileset_General"
FOREST = [198 | SOLID, 199 | SOLID, 199 | SOLID, 198 | SOLID]
SIGN = 3 | SOLID


def meadow():
    m = Map(40, 30, seed=4)
    m.rect("T", 0, 0, 39, 1)
    m.rect("T", 0, 0, 1, 29)
    m.rect("T", 38, 0, 39, 29)
    m.rect("T", 0, 27, 39, 29)
    # winding sand road: in from Route 117 at the top, three lanes, greenhouse at the end
    m.path("S", [(21, 0), (21, 4)], 3)
    m.path("S", [(4, 4), (22, 4)], 2)
    m.path("S", [(4, 4), (4, 12)], 2)
    m.path("S", [(4, 12), (34, 12)], 2)
    m.path("S", [(34, 12), (34, 20)], 2)
    m.path("S", [(12, 20), (34, 20)], 2)
    m.path("S", [(12, 20), (12, 24)], 2)
    m.path("S", [(6, 24), (12, 24)], 2)
    m.rect("T", 25, 2, 37, 9)
    m.rect(".", 28, 4, 32, 6)          # hidden pocket behind the cut tree at (30, 8)
    m.rect(".", 30, 7, 30, 9)
    for x0, y0, x1, y1, gaps in ((8, 7, 24, 10, [(16, 10), (17, 10)]), (2, 15, 15, 18, [(8, 15), (9, 15)]),
                                 (16, 15, 32, 18, [(24, 15), (25, 15)])):
        m.rect("f", x0 + 1, y0 + 1, x1 - 1, y1 - 1)
        m.fence(x0, y0, x1, y1, gaps)
    m.rect("P", 29, 23, 36, 26)
    m.rect("P", 31, 22, 35, 26)
    m.rect("t", 16, 23, 26, 26)
    m.rect("t", 26, 10, 36, 11)
    m.rect("t", 8, 2, 18, 3)
    m.rect("t", 36, 14, 37, 20)
    # greenhouse (door at 6, 23) with planters on both sides
    s = SOLID
    m.put(4, 20, [[904, 905, 905, 905, 906], [912, 913, 913, 913, 914], [920, 907, 921, 907, 908]], s)
    m.put(4, 23, [[(928, s), (915, s), (929, 0), (915, s), (916, s)]])
    m.put(2, 22, [[692, 692], [700, 700]], s)
    m.put(9, 22, [[692, 692], [700, 700]], s)
    m.put(18, 6, [[SIGN]], 0)
    return m, G, "gTileset_Mauville", FOREST


def greenhouse():
    m = Map(14, 12)
    top = [528, 532, 531, 531, 529, 531, 534, 534, 529, 531, 534, 534, 531, 530]
    low = [536, 540, 542, 539, 537, 535, 547, 548, 537, 551, 563, 564, 563, 538]
    m.put(0, 0, [top, low], SOLID)
    m.put(0, 2, [[513] * 14 for _ in range(10)])
    for x in (1, 5, 8, 12):            # long planter tables
        for y in (4, 7):
            m.put(x, y, [[557], [565]], SOLID)
    for x in (2, 4, 9, 11):
        for y in (4, 7):
            m.put(x, y, [[558], [566]], SOLID)
    m.put(6, 11, [[6, 7]], 0)
    return m, "gTileset_Building", "gTileset_PrettyPetalFlowerShop", [512 | SOLID] * 4


ICE = [897 | SOLID] * 4
UP = [[887 | SOLID], [895 | GROUND]]     # ladder in the wall
DOWN = 907 | GROUND
EXIT = 902 | GROUND


def frost1():
    m = Ice(24, 24, "#")
    m.rect(".", 9, 18, 14, 21)
    m.rect(".", 3, 14, 20, 17)
    m.rect(".", 3, 9, 6, 13)
    m.rect(".", 3, 7, 20, 10)
    m.rect(".", 17, 3, 20, 6)
    m.rect(".", 7, 3, 20, 4)
    m.rect("i", 9, 15, 14, 16)
    m.rect("i", 9, 8, 14, 9)
    m.put(11, 21, [[EXIT, EXIT]], 0)
    m.put(8, 2, UP, 0)
    for x, y in ((3, 17), (20, 14), (20, 17), (13, 7), (7, 10), (17, 10), (16, 14)):
        m.g[y][x] = "o"
    return m, G, "gTileset_Cave", ICE


PUZZLE = """iiiiioiiiiiiiiii iiiiiioiiiiiiiii iiiioiiiiiiiiioi iiiiiiiiiioiiiii iiioiiiiiiiioiii oiiiiiiiiiiiiiii iiiiiiioiiiiiiii
iiiiiiiiiiioiiii iiiiooioiiioiiio iiiiiiiiiiiiiiii iiiioiiiiioiiiii iiiiiioiioiiioii iiiiiiiiiiioiiii iiiiiiiiiioiiioi""".split()


def frost2():
    m = Ice(24, 29, "#")
    m.rows(4, 8, PUZZLE)
    m.rect(".", 8, 6, 8, 7)
    m.rect(".", 8, 22, 8, 23)
    m.rect(".", 4, 24, 19, 26)
    m.rect(".", 4, 3, 19, 5)
    m.put(17, 25, [[DOWN]], 0)
    m.put(17, 2, UP, 0)
    m.g[24][4] = m.g[26][12] = m.g[5][5] = m.g[3][11] = "o"
    return m, G, "gTileset_Cave", ICE


def frost3():
    m = Ice(18, 18, "#")
    m.rect(".", 3, 4, 14, 14)
    m.rect(".", 5, 3, 12, 15)
    m.rect("i", 5, 7, 12, 12)
    m.put(8, 15, [[DOWN]], 0)
    for x, y in ((3, 4), (14, 4), (3, 14), (14, 14), (7, 9), (11, 11)):
        m.g[y][x] = "o"
    return m, G, "gTileset_Cave", ICE


def cliffs():
    m = Map(40, 50, seed=9, rock=OLIVE_ROCK, left="w")
    m.rect("M", 0, 0, 39, 49)
    m.rect("w", 0, 0, 2, 41)
    m.rect(".", 7, 4, 32, 10)
    m.rect(".", 7, 13, 32, 19)
    m.rect(".", 7, 22, 32, 28)
    m.rect(".", 7, 31, 32, 37)
    for y0, y1 in ((6, 10), (13, 19), (22, 28), (31, 37)):
        m.rough(".", 7, 8, y0, y1, deep=1)
        m.rough(".", 31, 32, y0, y1, deep=1)
    # beach at the bottom, joined to the sand strip on Route 115
    m.rect("N", 3, 38, 39, 49)
    m.rect("b", 0, 40, 30, 47)
    m.rect("w", 0, 40, 5, 42)
    m.rect("w", 0, 43, 2, 43)
    m.rect("b", 0, 48, 0, 49)
    m.rect("T", 2, 48, 15, 49)
    m.stairs(27, 38)
    m.stairs(9, 29)
    m.stairs(28, 20)
    m.stairs(9, 11)
    m.ledge(12, 38, sand=True)
    m.ledge(30, 29)
    m.ledge(13, 20)
    m.ledge(24, 11)
    # gravel trail
    m.path("k", [(27, 32), (27, 37)], 2)
    m.path("k", [(9, 33), (27, 33)], 2)
    m.path("k", [(9, 23), (9, 28)], 2)
    m.path("k", [(9, 25), (28, 25)], 2)
    m.path("k", [(28, 22), (28, 25)], 2)
    m.path("k", [(9, 16), (28, 16)], 2)
    m.path("k", [(9, 13), (9, 16)], 2)
    m.path("k", [(28, 16), (28, 19)], 2)
    m.path("k", [(9, 7), (19, 7)], 2)
    m.path("k", [(9, 7), (9, 10)], 2)
    for x, y in ((9, 31), (9, 32), (10, 31), (10, 32)):
        m.g[y][x] = "k"
    m.rect("t", 14, 35, 22, 36)
    m.rect("t", 13, 22, 20, 23)
    m.rect("t", 17, 14, 24, 15)
    m.rect("t", 26, 5, 31, 9)
    m.rect("M", 15, 31, 18, 32)
    m.rect("M", 20, 27, 23, 28)
    m.rect("M", 13, 18, 18, 19)
    m.rect("M", 14, 2, 25, 5)              # the dojo is carved into this rock
    m.put(19, 4, [[601], [609]], 0)
    m.fix[(19, 4)] |= SOLID
    m.put(17, 6, [[SIGN]], 0)
    m.tree((30, 34), (7, 26), (31, 14), (12, 4), (22, 34))
    return m, G, "gTileset_Fallarbor", [368 | WATER] * 4


def dojo():
    m = Map(16, 14)
    a, b = (514, 515, 536, 516), (522, 523, 544, 524)
    m.put(0, 0, [[a[0]] + [a[1 + i % 2] for i in range(6)] + [592, 672, 688] + [a[1 + i % 2] for i in range(5)] + [a[3]],
                 [b[0]] + [b[1 + i % 2] for i in range(6)] + [600, 680, 696] + [b[1 + i % 2] for i in range(5)] + [b[3]]], SOLID)
    m.put(0, 2, [[530] + [531] * 14 + [532]] + [[521] + [513] * 15 for _ in range(11)])
    mat = [[577 + i for i in range(7)], [585 + i for i in range(7)], [593 + i for i in range(7)], [601 + i for i in range(7)]]
    m.put(4, 3, mat)
    m.put(4, 7, mat)
    m.put(7, 13, [[6, 7]], 0)
    return m, "gTileset_Building", "gTileset_PetalburgGym", [520 | SOLID] * 4


def mire():
    m = Map(40, 42, seed=21)
    m.rect("T", 0, 0, 39, 41)
    m.rect(".", 0, 28, 8, 35)              # in from Route 120
    m.rect(".", 31, 28, 39, 35)            # out to Route 121
    m.rect("m", 2, 3, 9, 30)
    m.rect("m", 30, 3, 37, 30)
    m.rect(".", 8, 4, 31, 11)
    m.rect("P", 10, 4, 29, 11)             # the black lake
    m.rect("P", 9, 6, 9, 9)
    m.rect("P", 30, 5, 30, 9)
    m.rect(".", 17, 4, 22, 11)             # islet between the two boardwalks
    m.rect("m", 18, 5, 21, 10)
    m.rect(".", 8, 15, 31, 22)
    m.rect("L", 10, 15, 29, 22)            # the short way: long grass
    m.rect("m", 18, 18, 21, 19)
    for x, y in ((3, 5), (6, 9), (4, 13), (3, 19), (7, 24), (32, 6), (35, 11), (33, 17), (36, 23), (32, 26)):
        m.rect("p", x, y, x + 1, y + 1)
    for x, y in ((5, 14), (34, 8), (35, 18), (5, 25)):
        m.rect("p", x, y, x + 1, y)
    m.rect("T", 5, 17, 6, 18)
    m.rect("T", 8, 4, 8, 5)
    m.rect("T", 31, 10, 31, 11)
    m.rect("T", 34, 20, 35, 21)
    m.rect("t", 1, 32, 6, 34)
    m.rect("t", 33, 31, 37, 33)
    for y in (7, 8):                       # boardwalks
        for x in list(range(9, 17)) + list(range(23, 31)):
            m.fix[(x, y)] = PLANK[y - 7] | GROUND
    m.put(7, 29, [[SIGN]], 0)
    return m, G, "gTileset_Fortree", FOREST


def cemetery():
    m = Map(24, 32, seed=5)
    m.rect("T", 0, 0, 23, 2)
    m.rect("T", 0, 0, 1, 31)
    m.rect("T", 22, 0, 23, 31)
    m.rect("T", 0, 26, 23, 31)
    m.path("q", [(12, 25), (12, 31)], 3)   # the only way in; the gate is on row 27
    m.path("q", [(4, 23), (18, 23)], 2)
    m.path("q", [(18, 14), (18, 23)], 2)
    m.path("q", [(4, 14), (4, 23)], 2)
    m.path("q", [(4, 14), (18, 14)], 2)
    m.path("q", [(11, 8), (11, 14)], 2)
    m.rect("M", 8, 3, 15, 7)               # mausoleum hill
    m.put(11, 7, [[167]], 0)
    m.fence(7, 17, 16, 21, [(11, 21), (12, 21)])
    m.rect("t", 2, 9, 6, 11)
    m.rect("t", 16, 9, 21, 12)
    m.rect("t", 15, 25, 21, 25)
    m.put(12, 27, [[329, 329, 329]], SOLID)
    grave = lambda x, y, k: m.fix.__setitem__((x, y), k | SOLID)
    for x, y in ((9, 18), (11, 18), (13, 18), (15, 18), (9, 20), (14, 20), (3, 4), (5, 4), (4, 7), (6, 6), (17, 4), (19, 4), (18, 7), (20, 6),
                 (7, 11), (9, 11), (14, 11), (3, 25), (6, 25), (21, 15), (21, 18), (21, 21), (3, 18)):
        grave(x, y, 805)
    for x, y in ((8, 25), (15, 11), (2, 21), (20, 8)):
        grave(x, y, 804)
    return m, G, "gTileset_Facility", FOREST


def crypt():
    m = Map(12, 12)
    m.put(0, 0, [[513] * 12 for _ in range(12)], SOLID)
    m.put(1, 0, [[751, 740, 751, 751, 740, 740, 751, 751, 740, 751], [759, 748, 759, 759, 748, 748, 759, 759, 748, 759]], SOLID)
    m.put(1, 2, [[743] * 10] + [[742] * 10 for _ in range(7)])
    for x, y in ((2, 4), (3, 4), (8, 4), (9, 4), (2, 6), (3, 6), (8, 6), (9, 6), (2, 8), (9, 8)):
        m.fix[(x, y)] = 750 | SOLID
    m.put(5, 10, [[743, 742], [518, 519]])
    return m, G, "gTileset_Facility", [513 | SOLID] * 4


def isle():
    m = Map(30, 40, "w", seed=13)
    m.rect("b", 4, 19, 27, 35)
    m.rect("b", 6, 17, 7, 18)
    for x0, y0, x1, y1 in ((4, 34, 5, 35), (25, 34, 27, 35), (27, 30, 27, 35), (4, 19, 4, 19), (10, 35, 14, 35)):
        m.rect("w", x0, y0, x1, y1)
    m.rect("N", 10, 1, 25, 12)
    m.rect("N", 8, 9, 27, 28)
    m.rect("N", 9, 5, 26, 8)
    m.rect("N", 12, 0, 22, 0)
    m.rect("N", 28, 17, 28, 24)
    m.rect("b", 11, 3, 24, 10)             # arena
    m.rect(".", 10, 13, 25, 18)            # two grassy terraces
    m.rect(".", 10, 21, 25, 26)
    m.path("S", [(23, 24), (23, 26)], 2)
    m.path("S", [(11, 24), (23, 24)], 2)
    m.path("S", [(11, 21), (11, 24)], 2)
    m.path("S", [(11, 15), (11, 18)], 2)
    m.path("S", [(11, 15), (17, 15)], 2)
    m.path("S", [(17, 13), (17, 15)], 2)
    m.rect("t", 14, 21, 21, 23)
    m.rect("t", 20, 15, 25, 18)
    m.rect("N", 24, 13, 25, 14)
    m.rect("N", 10, 17, 10, 18)
    m.rect("N", 10, 25, 10, 26)
    m.rect("N", 10, 21, 10, 21)
    m.stairs(23, 27)
    m.stairs(11, 19)
    m.stairs(17, 11)
    m.ledge(14, 27, sand=True)
    r = m.rnd
    for y in range(4, 10):
        for x in range(12, 24):
            m.fix[(x, y)] = r.choice((564, 565, 612)) | GROUND
    for x, y in ((11, 3), (24, 3), (11, 6), (24, 6), (11, 10), (24, 10), (12, 4), (23, 9), (14, 3), (21, 3)):
        m.fix[(x, y)] = r.choice((519, 527, 535, 543)) | SOLID
    for x, y in ((6, 23), (6, 30), (16, 31), (22, 32)):
        m.fix[(x, y)] = 226 | SOLID
    return m, G, "gTileset_Pacifidlog", [368 | WATER] * 4


PLANK = (663, 671)
MAPS = {"HoneywindMeadow": meadow, "HoneywindMeadow_Greenhouse": greenhouse, "FrostveilCavern_1F": frost1,
        "FrostveilCavern_2F": frost2, "FrostveilCavern_Lake": frost3,
        "GalecrestCliffs": cliffs, "GalecrestCliffs_Dojo": dojo, "MoonfenMire": mire, "HollowbrookCemetery": cemetery,
        "HollowbrookCemetery_Crypt": crypt, "DragontideIsle": isle}


if __name__ == "__main__":
    from paint import save
    for name in sys.argv[1:] or MAPS:
        m, _, _, border = MAPS[name]()
        save(name, m, border)
        print(name, m.w, m.h)
