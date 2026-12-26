"""Redrawn versions of the areas from Splits 1-3. Same format as areas.py; run: python tools/maps/remakes.py [names]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from areas import FOREST, G, SIGN
from paint import GROUND, SOLID, WATER, Cave, Map, save

SEA = [368 | WATER] * 4
SAND = 292 | GROUND


def palms(m, *spots, ids=(920, 921)):
    """Palm trees on sand: (x, y) is the trunk, the crown is one tile above."""
    for x, y in spots:
        m.fix[(x, y - 1)] = ids[0] | GROUND | SOLID
        m.fix[(x, y)] = ids[1] | GROUND | SOLID


def parasol(m, x, y, colour):
    a = {"blue": 738, "red": 740, "green": 742}[colour]
    for j in range(3):
        for i in range(2):
            m.fix[(x + i, y + j)] = (a + i + (8 if j else 0) + (8 if j == 2 else 0)) | GROUND | (SOLID if j == 1 else 0)


def lounger(m, x, y, towel=False):
    a = 736 if towel else 737
    m.fix[(x, y)], m.fix[(x, y + 1)], m.fix[(x, y + 2)] = a | GROUND, (a + 8) | GROUND | SOLID, (a + 16) | GROUND


def flowers(m, x0, y0, x1, y1):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            m.fix[(x, y)] = 4 | GROUND


def coast():
    """A horseshoe bay: cliff village, stairs to the beach, boardwalk over the water, harbour, lighthouse point."""
    m = Map(40, 60, fill="w", seed=12)
    # village on the cliff
    m.rect(".", 0, 0, 39, 15)
    m.rect("T", 0, 0, 15, 6)
    m.rect("T", 0, 7, 2, 15)
    m.rect("T", 21, 0, 39, 6)
    m.rect("T", 36, 7, 39, 15)
    m.rect("M", 0, 16, 39, 18)
    m.path("c", [(17, 9), (17, 13)], 3)
    m.rect("c", 6, 12, 32, 13)
    m.rect("c", 7, 13, 8, 15)
    m.stamp("SlateportCity", 12, 0, 24, 8, 12, 0)
    m.stamp("SlateportCity", 2, 22, 6, 26, 4, 7)
    m.stamp("SlateportCity", 20, 41, 23, 44, 11, 8)
    m.stamp("SlateportCity", 24, 41, 29, 44, 23, 8)
    m.fence(10, 15, 35, 15)
    flowers(m, 10, 14, 15, 14)
    flowers(m, 21, 14, 32, 14)
    for x in (31, 33):
        m.tree((x, 9))
    # stairs down to the beach
    m.stairs(7, 16, 3)
    # west beach
    m.rect("M", 0, 19, 1, 47)
    m.blob("b", 1, 25, 12, 7.5, 0.05)
    m.blob("b", 1, 33, 13.5, 7, 0.05)
    m.blob("b", 1, 41, 9, 6, 0.05)
    m.rect("b", 2, 19, 10, 24)
    m.rect("M", 0, 19, 1, 49)
    m.rect("M", 0, 16, 39, 18)
    m.rect("t", 29, 8, 35, 11)
    m.rect("t", 3, 13, 5, 15)
    m.rect("t", 33, 14, 35, 14)
    m.stamp("Route109", 10, 2, 14, 5, 2, 20)
    # boardwalk with a lookout platform in the middle of the bay
    m.rect("d", 13, 32, 28, 33)
    m.rect("d", 18, 29, 23, 36)
    m.rect("d", 14, 31, 16, 33)
    # harbour
    m.rect("Q", 28, 19, 37, 45)
    m.stamp("SlateportCity", 2, 41, 9, 44, 29, 20)
    m.stamp("SlateportCity", 24, 32, 31, 38, 30, 34)
    m.rect("d", 25, 24, 27, 25)
    m.rect("d", 25, 41, 27, 42)
    m.stamp("SlateportCity", 10, 34, 13, 38, 33, 25)
    # lighthouse point
    m.rect(".", 25, 46, 37, 57)
    m.rect("w", 25, 46, 27, 47)
    m.rect("w", 25, 56, 26, 57)
    m.rect("w", 37, 46, 37, 48)
    m.rect("c", 31, 46, 34, 52)
    m.rect("c", 28, 51, 34, 52)
    m.fence(28, 46, 36, 48, [(x, y) for x in range(29, 36) for y in range(46, 49)] + [(28, 48), (36, 48)])
    m.fence(25, 48, 37, 57, [(x, 48) for x in range(28, 37)] + [(25, 56), (26, 57), (25, 57), (26, 56)])
    m.fence(25, 55, 27, 57, [(25, 55), (26, 55), (27, 55), (25, 56), (25, 57), (26, 57), (26, 56)])
    m.fix[(25, 55)] = 328 | SOLID
    m.fix[(26, 55)] = 329 | SOLID
    m.fix[(27, 55)] = 322 | SOLID
    m.fix[(27, 56)] = 320 | SOLID
    m.fix[(27, 57)] = 328 | SOLID
    m.stamp("SlateportCity", 32, 51, 33, 54, 34, 50)
    m.fix[(34, 50)], m.fix[(35, 50)] = 926 | GROUND | SOLID, 927 | GROUND | SOLID
    flowers(m, 26, 49, 30, 49)
    flowers(m, 28, 53, 32, 53)
    m.rect("t", 28, 54, 31, 56)
    # sandbar, rocks and boats
    m.blob("b", 14, 50, 4.5, 3, 0.05)
    palms(m, (12, 50), (17, 49), (12, 24), (3, 28), (11, 28), (3, 35), (7, 40), (3, 43), (13, 30))
    parasol(m, 5, 26, "red")
    parasol(m, 9, 24, "blue")
    parasol(m, 5, 33, "green")
    parasol(m, 14, 50, "red")
    for x, y, tw in ((7, 27, 0), (8, 27, 0), (7, 34, 0), (4, 38, 1)):
        lounger(m, x, y, bool(tw))
    for x, y in ((21, 22), (22, 39), (4, 53), (20, 55)):
        m.stamp("SlateportCity", 34, 44, 36, 46, x, y)
    for x, y in ((3, 49), (9, 47), (17, 44), (10, 56), (23, 52), (15, 22), (0, 57)):
        m.stamp("Route109", 1, 2, 2, 3, x, y)
    for x, y in ((6, 50), (1, 53), (22, 48), (17, 57), (18, 25)):
        m.stamp("Route109", 0, 0, 1, 1, x, y)
    m.stamp("Route109", 3, 27, 6, 31, 0, 48)
    return m, G, "gTileset_Slateport", SEA


def lost_cave():
    """A crystal cave: blue crystals up the west path, red up the east path, a lake between them, the shrine on top."""
    m = Cave(28, 30, "pink", seed=3)
    m.rows(0, 0, CAVERN)
    m.put(13, 27, [[827, 827]])
    blue, red = (799, 843, 798, 842), (846, 847)
    for y in range(30):                         # crystals grow on the side walls: blue in the west, red in the east
        for x in range(1, 27):
            if m.g[y][x] == "#" and m.g[y - 1][x] == "#" and m.g[(y + 1) % 30][x] == "#" and y % 2 and 7 < y < 23:
                if x < 12 and m.g[y][x + 1] in ".,":
                    m.fix[(x, y)] = m.rnd.choice(blue) | SOLID
                elif x < 12 and m.g[y][x - 1] in ".,":
                    m.fix[(x, y)] = 845 | SOLID
                elif x > 15 and m.g[y][x - 1] in ".,":
                    m.fix[(x, y)] = m.rnd.choice(red) | SOLID
                elif x > 15 and m.g[y][x + 1] in ".,":
                    m.fix[(x, y)] = 806 | SOLID
    return m, G, "gTileset_Cave", [819 | SOLID] * 4


CAVERN = """############################
############################
############################
###########......###########
#########o.,,,,,,.o#########
########..,,,,,,,,..########
######....,,,,,,,,....######
####o.....o,,,,,,o.....o####
####......###..###......####
###.....####....####.....###
###....#####.oo.#####....###
###...###############....###
###...###############....###
####...##wwwwwwwwwwww##...###
####...##wwwwwwwwwwww##...###
####...##wwww##wwwwww##..####
###....##wwww##wwwwww##..####
###...###wwwwwwwwwwww##...###
###...##wwwwwwwwwwwww##...###
###o..################...o###
###....##############....###
####....############....####
####.o....,,,,,,,,....o.####
######....,,,,,,,,....######
########.o,,,,,,,,o.########
###########.,,,,.###########
###########.,,,,.###########
###########.,,,,.###########
############################
############################""".split()
CAVERN = [r[:28].ljust(28, "#") for r in CAVERN]


def grove():
    """A leafy lane round to the south gate, with a pond garden and the two berry trees in the middle."""
    m = Map(20, 20, "T", seed=6)
    m.rect(".", 2, 2, 11, 4)
    m.rect(".", 2, 2, 4, 17)
    m.rect(".", 2, 15, 15, 17)
    m.rect(".", 8, 6, 18, 14)
    m.rect(".", 13, 15, 18, 16)
    m.rect(".", 10, 17, 15, 19)
    m.rect("T", 4, 5, 7, 7)
    m.rect("T", 4, 10, 7, 13)
    m.rect("T", 5, 8, 7, 9)
    m.rect("T", 5, 4, 5, 4)
    m.rect("T", 7, 4, 11, 4)
    m.rect("T", 8, 14, 9, 14)
    m.path("S", [(10, 0), (10, 2)], 2)
    m.path("S", [(2, 2), (10, 2)], 2)
    m.path("S", [(2, 2), (2, 16)], 2)
    m.path("S", [(2, 16), (12, 16)], 2)
    m.path("S", [(12, 16), (12, 19)], 2)
    m.rect("P", 12, 8, 16, 11)
    m.rect("P", 13, 7, 15, 7)
    m.rect("t", 8, 6, 10, 9)
    m.rect("t", 15, 14, 18, 16)
    for x, y in ((11, 7), (17, 7), (11, 11), (17, 11), (12, 12), (14, 12), (16, 12), (12, 6), (16, 6), (4, 3), (4, 17), (5, 15), (9, 15)):
        m.fix[(x, y)] = 4 | GROUND
    m.rect("T", 10, 18, 11, 19)                 # narrow gate; the Hex Maniac waits in the notch at (14, 18)
    m.rect("T", 14, 19, 15, 19)
    m.rect("T", 15, 18, 15, 18)
    return m, G, "gTileset_Petalburg", FOREST


def hollowbrook():
    """A dead mining town in the fog: the old mine, empty houses, dead fields and one shack still lived in."""
    m = Map(24, 20, seed=8)
    m.rect("T", 0, 0, 23, 1)
    m.rect("T", 0, 0, 1, 19)
    m.rect("T", 22, 0, 23, 19)
    m.rect("T", 0, 18, 23, 19)
    m.path("k", [(8, 0), (8, 9)], 3)
    m.rect("k", 3, 9, 20, 11)
    m.path("k", [(10, 9), (10, 17)], 3)
    m.rect("k", 3, 7, 5, 9)
    m.rect("k", 18, 9, 20, 16)
    m.rect("M", 2, 2, 6, 6)                      # the mine
    m.put(4, 6, [[167]], 0)
    m.stamp("FallarborTown", 5, 15, 8, 17, 12, 6)
    m.stamp("FallarborTown", 5, 15, 8, 17, 3, 13)
    m.put(17, 12, [[8, 9, 10], [16, (17, GROUND), 18], [24, (25, GROUND), 26], [32, (33, GROUND), 34]], SOLID)
    m.put(13, 12, [[522] * 4 for _ in range(4)])
    m.put(13, 2, [[522] * 7 for _ in range(3)])
    m.put(10, 18, [[None, 36, None]])
    m.g[17][10] = m.g[17][12] = "."
    m.rect(".", 10, 18, 12, 18)
    m.fix[(10, 18)] = m.fix[(12, 18)] = 226 | SOLID
    for x, y in ((7, 5), (7, 8), (2, 11), (12, 11), (17, 8), (21, 9), (2, 17), (13, 16), (20, 5)):
        m.fix[(x, y)] = m.rnd.choice((537, 547) if m.at(x, y) == "k" else (225, 224)) | SOLID
    m.put(11, 8, [[534]], SOLID)
    return m, G, "gTileset_Fallarbor", FOREST


def granite_shore():
    """Rancher Andy's cove: palms, tide pools, a pen of rocks for the Dwebble and a little dock."""
    m = Map(20, 16, "b", seed=5)
    m.blob("w", -1, 11, 8, 7, 0.06)
    m.rect("w", 0, 13, 9, 15)
    m.rect("b", 0, 0, 1, 3)
    m.stamp("DewfordTown", 6, 5, 10, 8, 13, 6)
    m.rect("M", 17, 0, 19, 2)
    m.rect("M", 18, 0, 19, 15)
    m.rect("M", 13, 14, 19, 15)
    m.rect("b", 8, 8, 10, 11)
    m.put(2, 9, [[553] * 6])
    m.put(2, 10, [[561] * 6], WATER | SOLID)
    palms(m, (2, 2), (6, 3), (11, 4), (10, 13), (12, 11), (17, 5), (16, 13), (5, 1), ids=(569, 570))
    for x, y in ((14, 3), (15, 2), (13, 2), (16, 4), (11, 14)):
        m.fix[(x, y)] = 226 | SOLID
    for x, y in ((1, 7), (4, 13), (1, 14)):
        m.stamp("Route109", 1, 2, 2, 3, x, y)
    return m, G, "gTileset_Dewford", [579 | SOLID] * 4


def wraithwood():
    """A dark wood you can only cross one way round: every bend has an Aqua grunt."""
    m = Map(28, 30, "T", seed=17)
    m.rect(".", 5, 23, 12, 27)
    m.rect(".", 7, 19, 8, 22)
    m.rect(".", 2, 13, 12, 18)
    m.rect(".", 3, 9, 4, 12)
    m.rect(".", 2, 4, 10, 8)
    m.rect(".", 11, 7, 14, 8)
    m.rect(".", 15, 8, 25, 25)
    m.rect(".", 13, 20, 14, 22)
    m.rect(".", 24, 5, 25, 7)
    m.rect(".", 12, 3, 25, 4)
    m.rect(".", 12, 1, 13, 2)
    for x, y in ((9, 21), (5, 11), (12, 9), (23, 6)):
        m.g[y][x] = "."
    m.rect("P", 7, 14, 10, 16)
    m.rect("P", 18, 21, 22, 24)
    m.rect("P", 19, 20, 21, 20)
    for r in ((5, 23, 7, 25), (10, 24, 12, 26), (2, 13, 5, 15), (2, 17, 6, 18), (11, 13, 12, 18), (2, 5, 5, 7), (8, 5, 10, 6),
              (15, 10, 17, 14), (22, 9, 25, 13), (15, 18, 17, 24), (23, 17, 25, 23), (15, 3, 21, 3)):
        m.rect("t", *r)
    m.tree((8, 11), (21, 14))
    m.g[11][8:10] = m.g[12][8:10] = list("TT")
    # the empty house in its overgrown garden
    m.rect("L", 18, 11, 21, 15)
    m.rect("L", 22, 14, 22, 16)
    for y in range(11, 17):
        for x in range(18, 23):
            if m.g[y][x] == "L":
                m.fix[(x, y)] = 21 | GROUND
    m.put(18, 10, [[8, 9, 10], [16, 17, 18], [24, 25, 26], [32, (33, GROUND), 34]], SOLID)
    m.put(8, 28, [[36, 36]])
    return m, G, "gTileset_Petalburg", FOREST


def viridian():
    """A bright wood with a pond glade in the middle and a clearing with the old teacher at the far end."""
    m = Map(17, 25, "T", seed=2)
    m.rect(".", 3, 16, 13, 20)
    m.rect(".", 2, 12, 3, 17)
    m.rect(".", 2, 7, 14, 11)
    m.rect(".", 13, 5, 14, 7)
    m.rect(".", 2, 1, 14, 4)
    m.g[14][4] = m.g[6][12] = "."
    m.rect("T", 2, 7, 3, 8)
    m.rect("P", 6, 8, 9, 10)
    m.rect("t", 9, 16, 13, 19)
    m.rect("t", 2, 9, 4, 11)
    m.rect("t", 11, 9, 14, 11)
    m.rect("t", 7, 1, 11, 3)
    m.tree((3, 18))
    for x, y in ((5, 8), (10, 8), (5, 10), (10, 10), (6, 11), (8, 11), (6, 7), (8, 7), (3, 4), (5, 4), (7, 17), (5, 20), (8, 20)):
        m.fix[(x, y)] = 4 | GROUND
    m.put(6, 21, [[(517, GROUND), (517, GROUND)], [(783, GROUND), (783, GROUND)], [(791, SOLID)] * 2], 0)
    return m, G, "gTileset_Rustboro", FOREST


def mining_tunnel():
    """The old mine road under Hollowbrook."""
    m = Cave(20, 10, "green", seed=4)
    m.rect(".", 2, 4, 6, 6)
    m.rect(".", 5, 2, 9, 5)
    m.rect(".", 8, 4, 13, 7)
    m.rect(".", 12, 3, 17, 5)
    m.rect(".", 16, 4, 18, 5)
    m.rect(",", 9, 6, 12, 7)
    for x, y in ((3, 4), (9, 2), (8, 7), (13, 3), (12, 7)):
        m.g[y][x] = "o"
    return m, G, "gTileset_RusturfTunnel", [529 | SOLID] * 4


MAPS = {"PetalburgCoast": coast, "LostCave": lost_cave, "TrainerGrove": grove, "Hollowbrook": hollowbrook, "GraniteShore": granite_shore,
        "WraithwoodForest": wraithwood, "ViridianForest": viridian, "HollowbrookShack_MiningTunnel": mining_tunnel}

if __name__ == "__main__":
    for name in sys.argv[1:] or MAPS:
        m, _, _, border = MAPS[name]()
        save(name, m, border)
        print(name, m.w, m.h)
