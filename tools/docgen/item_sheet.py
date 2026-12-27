"""Everything the Item Locations sheet needs, read straight from the game files.

rows() returns one entry per place an item is found: item balls, hidden items and shops come from the
map files; NPC gifts and rewards come from GIFTS below (add a line there when a script hands something out).
What an item needs to be reached (Cut, Surf, Waterfall ...) is worked out by walking the map.
"""
import glob
import io
import json
import os
import re
import struct
from collections import deque
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from optional_bosses import BOSSES, REWARDS  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
AFTER = 9        # after Juan: Waterfall areas, Victory Road
POST = 10        # after the Champion
SPLIT_NAME = {**{i: f"Split {i}" for i in range(1, 9)}, AFTER: "After Juan", POST: "Postgame"}


def _read(*p):
    with open(os.path.join(ROOT, *p), encoding="utf-8") as f:
        return f.read()


# (item, split, where). Item may carry a count: "TM_ROCK_TOMB x2".
GIFTS = [
    ("ENDLESS_CANDY", 1, "Littleroot Town: the supplies you get at the start"),
    ("MEGA_RING", 3, "Brawly, right after the tag battle"),
    # Mega Stones won from trainers
    ("BEEDRILLITE", 4, "Route 117: beat Bug Maniac Derek"),
    ("BANETTITE", 4, "Rusturf Tunnel dig site: beat Admin Courtney"),
    ("MANECTITE", 5, "Mt. Chimney: beat Admin Tabitha"),
    ("CAMERUPTITE", 5, "Mt. Chimney: beat Maxie"),
    ("ABOMASITE", 5, "Frostveil Cavern: beat Glacia"),
    ("HOUNDOOMINITE", 5, "Beat Flannery"),
    ("AMPHAROSITE", 6, "Wattson in Mauville City, after New Mauville"),
    ("ALTARIANITE", 6, "Beat Winona"),
    ("MEDICHAMITE", 6, "Galecrest Dojo: beat Master Ishiro (this or Lopunnite)"),
    ("LOPUNNITE", 6, "Galecrest Dojo: beat Master Ishiro (this or Medichamite)"),
    ("GYARADOSITE", 7, "Aqua Hideout: beat Admin Matt"),
    ("BLASTOISINITE", 8, "Mossdeep Space Center: beat the admins"),
    ("PIDGEOTITE", 8, "Route 127: beat Bird Keeper Aidan"),
    ("SWAMPERTITE", 8, "Beat Juan"),
    # Held items
    ("FOCUS_SASH", 1, "Petalburg City: Wally, on your first visit"),
    ("SILK_SCARF", 1, "Petalburg City: Gentleman"),
    ("MYSTIC_WATER", 1, "Route 104 South: beat Fisherman Darian"),
    ("MIRACLE_SEED", 1, "Trainer Grove: beat Picnicker Maisie"),
    ("OLD_GATEAU", 1, "Mom, after you get the Pokedex"),
    ("CHARCOAL", 2, "Petalburg Woods: camper boy"),
    ("BLACK_BELT", 2, "Route 116: beat Cooltrainers Cole and Maya"),
    ("QUICK_CLAW", 2, "Rustboro City: Trainers' School teacher"),
    ("EXP_SHARE", 2, "Rustboro City: man near the south entrance"),
    ("TWISTED_SPOON", 2, "Beat Roxanne"),
    ("LUM_BERRY x5", 3, "Hollowbrook: old woman"),
    ("RAGE_CANDY_BAR", 3, "Rusturf Tunnel: dropped by the fleeing Aqua grunt"),
    ("SOFT_SAND", 4, "Route 109: girl on the beach"),
    ("HARD_STONE", 4, "Route 116: Tunneler's Rest House"),
    ("SOOTHE_BELL", 4, "Slateport City: Pokemon Fan Club"),
    ("MUSCLE_BAND", 5, "Route 111: beat all four Winstrates"),
    ("LAVA_COOKIE", 5, "Mt. Chimney: old woman (shop)"),
    ("MENTAL_HERB", 6, "Fortree City: boy in a tree house"),
    ("CLEANSE_TAG", 7, "Mt. Pyre 1F: old woman"),
    ("KINGS_ROCK", 7, "Mossdeep City: boy on the beach"),
    ("SHELL_BELL", 8, "Shoal Cave: old man, for 4 Shoal Shells and 4 Shoal Salts"),
    ("FOCUS_BAND", 8, "Shoal Cave: Black Belt"),
    ("LEFTOVERS", 8, "Old Magma base: beat Admin Courtney"),
    ("CHOICE_BAND", 7, "Slateport Harbor: trade Capt. Stern the Scanner (pick one Choice item)"),
    ("CHOICE_SPECS", 7, "Slateport Harbor: trade Capt. Stern the Scanner (pick one Choice item)"),
    ("CHOICE_SCARF", 7, "Slateport Harbor: trade Capt. Stern the Scanner (pick one Choice item)"),
    # Evolution items
    ("SHINY_STONE", 2, "Lost Cave: deepest point (pick this or the Moon Stone)"),
    ("MOON_STONE", 2, "Lost Cave: deepest point (pick this or the Shiny Stone)"),
    ("SUN_STONE", 7, "Mossdeep Space Center: sailor on 1F"),
    # TMs and HMs
    ("TM_PROTECT", 1, "Beat Norman"),
    ("TM_BULLET_SEED x2", 1, "Route 104: boy at the north end of the south part"),
    ("HM_ROCK_SMASH", 1, "Viridian Forest: Black Belt at the end"),
    ("HM_CUT", 2, "Rustboro City: the Cutter's house"),
    ("TM_WING_ATTACK x2", 2, "Rustboro City: Trainers' School student"),
    ("TM_ROCK_TOMB x2", 2, "Beat Roxanne"),
    ("HM_FLASH", 3, "Granite Cave 1F: Hiker"),
    ("TM_BRICK_BREAK x2", 3, "Beat Brawly and Phoebe"),
    ("TM_THIEF", 4, "Slateport City: Oceanic Museum 1F, Aqua grunt"),
    ("TM_TORMENT", 4, "Slateport City: Battle Tent lobby"),
    ("TM_HIDDEN_POWER", 4, "Slateport City: market"),
    ("TM_SECRET_POWER", 4, "Slateport City: market"),
    ("HM_STRENGTH", 4, "Rusturf Tunnel: break the boulder between the couple"),
    ("TM_ATTRACT", 4, "Verdanturf Town: Battle Tent lobby"),
    ("TM_DOUBLE_TEAM", 4, "Mauville City: Game Corner, 1,500 coins"),
    ("TM_FEINT_ATTACK", 4, "Mauville City: Game Corner, 1,500 coins"),
    ("TM_FLING", 4, "Mauville City: Game Corner, 1,500 coins"),
    ("TM_TORMENT", 4, "Mauville City: Game Corner, 1,500 coins"),
    ("TM_SNATCH", 4, "Mauville City: Game Corner, 1,500 coins"),
    ("TM_SHOCK_WAVE x2", 4, "Beat Wattson"),
    ("TM_TAUNT", 4, "Route 110: Trick House prize"),
    ("TM_TOXIC x2", 5, "Fiery Path"),
    ("TM_RETURN", 5, "Fallarbor Town: Prof. Cozmo's house"),
    ("TM_ROAR", 5, "Route 114: Gentleman"),
    ("TM_DIG", 5, "Route 114: Fossil Maniac's house"),
    ("TM_OVERHEAT x2", 5, "Beat Flannery"),
    ("HM_SURF", 5, "Beat Flannery"),
    ("TM_THUNDERBOLT", 6, "Wattson in Mauville City, after New Mauville"),
    ("HM_FLY", 6, "Route 119: beat your rival"),
    ("TM_HIDDEN_POWER", 6, "Fortree City: old woman in a tree house"),
    ("TM_AERIAL_ACE", 6, "Beat Winona"),
    ("TM_REST", 7, "Lilycove City: man in a house"),
    ("TM_GIGA_DRAIN", 7, "Route 123: girl"),
    ("TM_CALM_MIND", 7, "Beat Tate & Liza"),
    ("HM_DIVE", 8, "Mossdeep City: Steven's house, after the Space Center"),
    ("TM_FOCUS_PUNCH", 8, "Sootopolis City: Black Belt in a house"),
    ("HM_WATERFALL", 8, "Sootopolis City: Wallace"),
    ("TM_ICE_BEAM", 8, "Beat Juan"),
    ("TM_RETURN", 8, "Pacifidlog Town: man in a house, if your Pokemon is happy"),
    ("TM_FRUSTRATION", 8, "Pacifidlog Town: man in a house, if your Pokemon is unhappy"),
    ("TM_SNATCH", POST, "S.S. Tidal: sailor"),
    # Berries handed out
    ("PERSIM_BERRY x8", 1, "Oldale Town: woman in a house"),
    ("CHESTO_BERRY", 2, "Route 104 North: old woman"),
    ("OCCA_BERRY", 2, "Rustboro City: Hiker in the house next to the Gym"),
    ("PASSHO_BERRY", 2, "Rustboro City: Hiker in the house next to the Gym"),
    ("RINDO_BERRY", 2, "Rustboro City: Hiker in the house next to the Gym"),
    ("RAZZ_BERRY", 5, "Route 111: girl"),
    # Key items
    ("TOWN_MAP", 1, "Mom, after you get the Pokedex"),
    ("GOOD_ROD", 1, "Oldale Town: Fisherman"),
    ("WAILMER_PAIL", 2, "Route 104: Pretty Petal Flower Shop"),
    ("COIN_CASE", 4, "Mauville City: woman in a house"),
    ("DOWSING_MACHINE", 4, "Route 110: beat your rival"),
    ("POWDER_JAR", 4, "Slateport City: Berry Powder stall"),
    ("MACH_BIKE", 4, "Mauville City: Bike Shop"),
    ("ACRO_BIKE", 4, "Mauville City: Bike Shop"),
    ("SOOT_SACK", 5, "Route 113: Glass Workshop"),
    ("GO_GOGGLES", 5, "Lavaridge Town: your rival, after Flannery"),
    ("BASEMENT_KEY", 6, "Wattson in Mauville City (opens New Mauville)"),
    ("DEVON_SCOPE", 7, "Route 120: Steven"),
    ("MAGMA_EMBLEM", 7, "Mt. Pyre summit"),
    ("SUPER_ROD", 7, "Mossdeep City: Fisherman in a house"),
    # Other
    ("GREAT_BALL x5", 1, "Route 104 South: Norman, with the Everstone quest"),
    ("REPEAT_BALL", 2, "Route 116: Devon employee"),
    ("PREMIER_BALL", 2, "Rustboro City: boy in the flats"),
]

for _m, _n, _s, _t, *_, _x, _p in BOSSES:      # optional bosses
    GIFTS += [(_i, _s, f"{_t}: beat {_n} (optional boss)") for _i in REWARDS + _x]
SPLIT_OF = {b[0]: b[2] for b in BOSSES}
for _s, _names in {
    1: "LittlerootTown StarterRoom Route101 Route102 OldaleTown PetalburgCity PetalburgCoast TrainerGrove ViridianForest",
    2: "Route103 PetalburgWoods Route104 LostCave RustboroCity Route116",
    3: "RusturfTunnel WraithwoodForest Hollowbrook GraniteCave Route106 GraniteShore DewfordTown Route105",
    4: "Route107 Route108 Route109 SlateportCity Route110 MauvilleCity Route117 HoneywindMeadow VerdanturfTown",
    5: "Route111 Route112 FieryPath Route113 FallarborTown Route114 MeteorFalls MtChimney JaggedPass FrostveilCavern LavaridgeTown MirageTower",
    6: "Route115 GalecrestCliffs NewMauville AbandonedShip Route118 Route119 FortreeCity ScorchedSlab",
    7: "Route120 MoonfenMire Route121 SafariZone LilycoveCity MtPyre HollowbrookCemetery Route122 Route123 MagmaHideout AquaHideout Route124 MossdeepCity",
    8: "Underwater Route125 Route126 Route127 DragontideIsle Route128 Route129 Route130 Route131 Route132 Route133 Route134 PacifidlogTown "
       "ShoalCave AquaHideout_UnusedRubyMap SeafloorCavern SootopolisCity CaveOfOrigin SkyPillar",
    AFTER: "VictoryRoad EverGrandeCity",
    POST: "ArtisanCave NavelRock BattleFrontier SSTidal TrainerHill DesertUnderpass AlteringCave BirthIsland FarawayIsland SouthernIsland",
}.items():
    for _n in _names.split():
        SPLIT_OF[_n] = _s
# Spots that belong to a later visit than the rest of their map
SPOT_SPLIT = {("RusturfTunnel", 30, 2): 4, ("Route103", 4, 13): 1}
NEEDS_SPLIT = {"Cut": 2, "Strength": 5, "Surf": 6, "Dive": 8, "Waterfall": AFTER}


def split_of(mapname, x=None, y=None, needs=()):
    best = max((p for p in SPLIT_OF if mapname.startswith(p)), key=len, default=None)
    s = SPLIT_OF.get(best, POST)
    if mapname == "Route104" and y is not None and y >= 41:
        s = 1
    if mapname == "Route103" and x is not None and x >= 30:
        return 4        # the east side, walked into from Route 110
    s = SPOT_SPLIT.get((mapname, x, y), s)
    return max([s] + [NEEDS_SPLIT.get(n, 0) for n in needs])


# ---------------------------------------------------------------- map walking
_LAYOUTS = {l["id"]: l for l in json.loads(_read("data", "layouts", "layouts.json"))["layouts"] if l.get("id")}
_BEH = {}


def _behaviours():
    if not _BEH:
        v = -1
        for line in _read("include", "constants", "metatile_behaviors.h").split("\n"):
            m = re.match(r"\s+(MB_\w+)(?:\s*=\s*(\w+))?,", line) or re.match(r"#define (MB_\w+)\s+(0x\w+|\d+)", line)
            if m:
                v = int(m[2], 0) if m[2] else v + 1
                _BEH[v] = m[1]
    return _BEH


_ATTR = {}


def _tileset_attr(symbol):
    if symbol not in _ATTR:
        head = _read("src", "data", "tilesets", "headers.h")
        m = re.search(re.escape(symbol) + r"\s*=\s*\{(.*?)\};", head, re.S)
        sym = re.search(r"\.metatileAttributes = (\w+)", m[1])[1]
        p = re.search(re.escape(sym) + r"\[\] = INCBIN_U16\(\"(.*?)\"\)", _read("src", "data", "tilesets", "metatiles.h"))[1]
        with open(os.path.join(ROOT, p), "rb") as f:
            _ATTR[symbol] = f.read()
    return _ATTR[symbol]


def _grid(layout):
    w, h = layout["width"], layout["height"]
    with open(os.path.join(ROOT, layout["blockdata_filepath"]), "rb") as f:
        d = struct.unpack(f"<{w * h}H", f.read()[:w * h * 2])
    pri, sec, beh = _tileset_attr(layout["primary_tileset"]), _tileset_attr(layout["secondary_tileset"]), _behaviours()

    def b(i):
        a, o = (pri, i) if i < 512 else (sec, i - 512)
        return beh.get(struct.unpack_from("<H", a, o * 2)[0] & 255, "?") if o * 2 + 2 <= len(a) else "?"
    return w, h, [[((d[y * w + x] >> 10) & 3, d[y * w + x] >> 12, b(d[y * w + x] & 1023)) for x in range(w)] for y in range(h)]


WATER = re.compile(r"WATER|OCEAN|CURRENT|SEAWEED")
OBST = {"CUTTABLE": "Cut", "BREAKABLE": "Rock Smash", "BOULDER": "Strength"}


def reach(j):
    """{(x, y): (needs...)} for every item spot of a map; None when no walk reaches it."""
    w, h, g = _grid(_LAYOUTS[j["layout"]])
    block = {}
    for o in j.get("object_events") or []:
        k = next((v for s, v in OBST.items() if s in o.get("graphics_id", "")), None)
        if k:
            block[(o["x"], o["y"])] = k
    warps = {(o["x"], o["y"]) for o in j.get("warp_events") or []}
    edges = set()
    for c in j.get("connections") or []:
        d = c["direction"]
        edges |= {(x, 0) for x in range(w)} if d == "up" else {(x, h - 1) for x in range(w)} if d == "down" else \
            {(0, y) for y in range(h)} if d == "left" else {(w - 1, y) for y in range(h)} if d == "right" else set()

    def walk(can):
        ok = lambda x, y: 0 <= x < w and 0 <= y < h
        water = lambda x, y: bool(WATER.search(g[y][x][2])) and "SHALLOW" not in g[y][x][2] and "PUDDLE" not in g[y][x][2]
        seen = set()
        q = deque()
        for x, y in warps | edges:
            if ok(x, y) and (g[y][x][0] == 0 or (x, y) in warps) and ("Surf" in can or not water(x, y)):
                seen.add((x, y))
                q.append((x, y))
        while q:
            x, y = q.popleft()
            a = g[y][x]
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                X, Y = x + dx, y + dy
                if not ok(X, Y) or (X, Y) in seen:
                    continue
                b = g[Y][X]
                if "WATERFALL" in b[2] and "Waterfall" not in can:
                    continue
                if (b[0] and "WATERFALL" not in b[2] and "JUMP" not in b[2]) or ((X, Y) in block and block[(X, Y)] not in can):
                    continue
                if water(X, Y) and "Surf" not in can:
                    continue
                if not (a[1] == b[1] or 0 in (a[1], b[1]) or 15 in (a[1], b[1]) or {a[1], b[1]} == {1, 3} or "JUMP" in b[2]
                        or "WATERFALL" in a[2] + b[2]):
                    continue
                seen.add((X, Y))
                q.append((X, Y))
        return seen
    out = {}
    steps = [(), ("Cut",), ("Rock Smash",), ("Cut", "Rock Smash"), ("Strength", "Rock Smash"), ("Surf",),
             ("Surf", "Cut"), ("Surf", "Rock Smash"), ("Surf", "Strength", "Rock Smash"), ("Surf", "Waterfall"),
             ("Surf", "Waterfall", "Strength", "Rock Smash", "Cut")]
    got = [(s, None) for s in steps]
    spots = [(o["x"], o["y"]) for o in (j.get("object_events") or []) + (j.get("bg_events") or [])]
    left = set(spots)
    for s, _ in got:
        if not left:
            break
        r = walk(set(s))
        for p in list(left):
            if p in r or any((p[0] + dx, p[1] + dy) in r for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                out[p] = tuple("Waterfall" if z == "Waterfall" else z for z in s if not (z == "Surf" and "Waterfall" in s))
                left.discard(p)
    return out, w, h


def side(x, y, w, h):
    """'north-east', 'centre' ... for maps big enough for it to help."""
    if w * h < 900:
        return ""
    v = "north" if y < h / 3 else "south" if y >= 2 * h / 3 else ""
    e = "west" if x < w / 3 else "east" if x >= 2 * w / 3 else ""
    if w < 24:
        e = ""
    if h < 24:
        v = ""
    return "-".join(p for p in (v, e) if p) or ("middle")


# ---------------------------------------------------------------- items
def _items():
    src = _read("src", "data", "items.h")
    gfx = _read("src", "data", "graphics", "items.h")
    paths = {}
    for m in re.finditer(r"(gItemIcon\w+)\[\] = INCBIN_\w+\(\"(.*?)\"\)", gfx):
        paths[m[1]] = m[2]
    out = {}
    for m in re.finditer(r"^    \[ITEM_([A-Z0-9_]+)\] =\s*\{(.*?)^    \},", src, re.M | re.S):
        b = m[2]
        name = re.search(r'\.name = (?:_|ITEM_NAME)\("(.*?)"\)', b)
        pic, pal = re.search(r"\.iconPic = (\w+)", b), re.search(r"\.iconPalette = (\w+)", b)
        pocket = re.search(r"\.pocket = (\w+)", b)
        out[m[1]] = {"name": name[1] if name else m[1].replace("_", " ").title(), "pocket": pocket[1] if pocket else "",
                     "pic": paths.get(pic[1]) if pic else None, "pal": paths.get(pal[1]) if pal else None}
    return out


ITEMS = _items()
_tmh = _read("include", "constants", "tms_hms.h")
TMS = re.findall(r"F\((\w+)\)", re.search(r"FOREACH_TM\(F\)(.*?)\n\n", _tmh, re.S)[1])
HMS = re.findall(r"F\((\w+)\)", re.search(r"FOREACH_HM\(F\)(.*?)\n\n", _tmh, re.S)[1])
_mv = _read("src", "data", "moves_info.h")
MOVE_TYPE = {m[1]: m[2] for m in re.finditer(r"^    \[MOVE_(\w+)\] =\s*\{.*?\.type = TYPE_(\w+)", _mv, re.M | re.S)}


def label(item):
    if item.startswith("TM_") and item[3:] in TMS:
        return f"TM{TMS.index(item[3:]) + 1:02d} {item[3:].replace('_', ' ').title()}"
    if item.startswith("HM_") and item[3:] in HMS:
        return f"HM{HMS.index(item[3:]) + 1:02d} {item[3:].replace('_', ' ').title()}"
    return ITEMS.get(item, {}).get("name") or item.replace("_", " ").title()


def icon_png(item, scale=1):
    """PNG bytes of the in-game bag icon with its real palette (first colour see-through)."""
    from PIL import Image
    if item[:3] in ("TM_", "HM_"):
        kind = "hm" if item[0] == "H" else "tm"
        pic = f"graphics/items/icons/{kind}.png"
        pal = f"graphics/items/icon_palettes/{MOVE_TYPE.get(item[3:], 'NORMAL').lower()}_tm_hm.pal"
    else:
        i = ITEMS.get(item) or {}
        pic, pal = i.get("pic"), i.get("pal")
        pic = pic and re.sub(r"\.4bpp.*$", ".png", pic)
        pal = pal and re.sub(r"\.gbapal.*$", ".pal", pal)
    if not pic or not os.path.exists(os.path.join(ROOT, pic)):
        return None
    im = Image.open(os.path.join(ROOT, pic))
    if im.mode != "P":
        im = im.convert("P")
    colours = im.getpalette()
    if pal and os.path.exists(os.path.join(ROOT, pal)):
        lines = _read(pal).split()[3:]
        colours = [int(v) for v in lines[:48]]
    px = im.load()
    rgba = Image.new("RGBA", im.size)
    out = rgba.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            k = px[x, y] & 15
            out[x, y] = (0, 0, 0, 0) if k == 0 else tuple(colours[k * 3:k * 3 + 3]) + (255,)
    box = rgba.getbbox()
    if box:
        rgba = rgba.crop(box)
    rgba = rgba.resize((rgba.size[0] * scale, rgba.size[1] * scale), Image.NEAREST)
    buf = io.BytesIO()
    rgba.save(buf, "PNG")
    return buf.getvalue(), rgba.size


def rows(pretty):
    """[{item, qty, split, where, method, map, x, y, needs}] in play order."""
    out = []
    for g, s, where in GIFTS:
        it, _, q = g.partition(" x")
        out.append(dict(item=it, qty=int(q or 1), split=s, where=where, method="Gift", map=None, x=None, y=None, needs=()))
    trees = dict(re.findall(r"setberrytree (\w+),\s*ITEM_TO_BERRY\(ITEM_(\w+)\)", _read("data", "scripts", "new_game.inc")))
    for f in sorted(glob.glob(os.path.join(ROOT, "data", "maps", "*", "map.json"))):
        mp = os.path.basename(os.path.dirname(f))
        if "TrickHouse" in mp or mp.startswith(("Test", "Debug")):
            continue
        with open(f, encoding="utf-8") as fh:
            j = json.load(fh)
        got = []
        for o in j.get("object_events") or []:
            v = str(o.get("trainer_sight_or_berry_tree_id"))
            if "ITEM_BALL" in o.get("graphics_id", "") and v.startswith("ITEM_") and v != "ITEM_NONE":
                got.append((v[5:], max(1, int(o.get("movement_range_x") or 1)), "Item ball", o["x"], o["y"]))
            elif v in trees:
                got.append((trees[v], 1, "Berry tree", o["x"], o["y"]))
            elif o.get("script") == "MauvilleCity_EventScript_FindUltraBall":
                got.append(("ULTRA_BALL", 1, "Item ball", o["x"], o["y"]))
        for o in j.get("bg_events") or []:
            if o.get("type") == "hidden_item":
                got.append((o["item"][5:], 1, "Hidden", o["x"], o["y"]))
        if got:
            r, w, h = reach(j)
            for it, q, how, x, y in got:
                needs = ("Dive",) if mp.startswith("Underwater") else r.get((x, y))
                if needs is None and re.match(r"Route12[4-9]|Route13", mp):
                    needs = ("Surf",)
                sd = side(x, y, w, h)
                out.append(dict(item=it, qty=q, split=split_of(mp, x, y, needs or ()), map=mp, x=x, y=y, method=how,
                                needs=needs, where=pretty(mp) + (f", {sd}" if sd else "")))
        sc = os.path.join(os.path.dirname(f), "scripts.inc")
        if os.path.exists(sc):
            t = open(sc, encoding="utf-8").read()
            sold = {}
            for m in re.finditer(r"^\w*Pokemart\w*:+\n((?:\t\.2byte (?:ITEM_\w+|\w+)[^\n]*\n)+)", t, re.M):
                for it in re.findall(r"\.2byte ITEM_(\w+)", m[1]):
                    if it not in ("NONE", "LIST_END"):
                        sold[it] = 1
            for it in sold:
                out.append(dict(item=it, qty=1, split=split_of(mp), map=mp, x=None, y=None, method="Shop", needs=(),
                                where=pretty(mp) + ("" if re.search("Mart|Store|Shop", mp) else " shop")))
    order = {m: i for i, m in enumerate(SPLIT_OF)}
    key = lambda r: (r["split"], order.get(max((p for p in SPLIT_OF if (r["map"] or "").startswith(p)), key=len, default=""), -1),
                     r["map"] or "", r["y"] or 0)
    return sorted(out, key=key)


TYPE_ITEMS = ("SILK_SCARF MIRACLE_SEED MYSTIC_WATER CHARCOAL MAGNET SOFT_SAND HARD_STONE BLACK_BELT BLACK_GLASSES DRAGON_FANG "
              "NEVER_MELT_ICE POISON_BARB SHARP_BEAK SILVER_POWDER SPELL_TAG TWISTED_SPOON SEA_INCENSE LAX_INCENSE ROSE_INCENSE "
              "ODD_INCENSE ROCK_INCENSE WAVE_INCENSE PIXIE_PLATE").split()
EVO_ITEMS = ("FIRE_STONE WATER_STONE THUNDER_STONE LEAF_STONE MOON_STONE SUN_STONE SHINY_STONE DUSK_STONE DAWN_STONE METAL_COAT "
             "PROTECTOR DRAGON_SCALE UPGRADE DUBIOUS_DISC ELECTIRIZER MAGMARIZER PRISM_SCALE REAPER_CLOTH RAZOR_FANG LINKING_CORD "
             "SACHET WHIPPED_DREAM KINGS_ROCK DEEP_SEA_TOOTH DEEP_SEA_SCALE OVAL_STONE").split()
HELD_ITEMS = ("CHOICE_BAND CHOICE_SPECS CHOICE_SCARF LIFE_ORB LEFTOVERS BLACK_SLUDGE EXPERT_BELT MUSCLE_BAND WISE_GLASSES FOCUS_SASH "
              "FOCUS_BAND ASSAULT_VEST ROCKY_HELMET EVIOLITE WEAKNESS_POLICY AIR_BALLOON RED_CARD EJECT_BUTTON FLAME_ORB TOXIC_ORB "
              "SHELL_BELL BIG_ROOT LIGHT_CLAY HEAT_ROCK DAMP_ROCK ICY_ROCK SMOOTH_ROCK SCOPE_LENS RAZOR_CLAW WIDE_LENS ZOOM_LENS "
              "QUICK_CLAW METRONOME POWER_HERB WHITE_HERB MENTAL_HERB SHED_SHELL GRIP_CLAW IRON_BALL LAGGING_TAIL EVERSTONE SOOTHE_BELL "
              "CLEANSE_TAG SMOKE_BALL AMULET_COIN EXP_SHARE RAGE_CANDY_BAR OLD_GATEAU LAVA_COOKIE LUCKY_EGG BRIGHT_POWDER MACHO_BRACE").split()


def section(item):
    if item == "MEGA_RING" or (re.search(r"(ITE|ITE_[XY])$", item) and item not in ("EVIOLITE", "METEORITE")):
        return "Mega Stones"
    if item in HELD_ITEMS:
        return "Held Items"
    if item in TYPE_ITEMS or item.endswith("_GEM"):
        return "Type-Boosting Items & Gems"
    if item in EVO_ITEMS:
        return "Evolution Items"
    if item.startswith("TM_"):
        return "TMs"
    if item.startswith("HM_"):
        return "HMs"
    if item.endswith("_BERRY"):
        return "Berries"
    if ITEMS.get(item, {}).get("pocket") == "POCKET_KEY_ITEMS" and item != "ESCAPE_ROPE":
        return "Key Items"
    if ITEMS.get(item, {}).get("pocket") == "POCKET_POKE_BALLS":
        return "Poke Balls"
    return "Medicine, Vitamins & Other"


SECTIONS = ["Mega Stones", "Held Items", "Type-Boosting Items & Gems", "Evolution Items", "TMs", "HMs", "Berries", "Key Items",
            "Poke Balls", "Medicine, Vitamins & Other"]


def sheet(pretty):
    """{section: [(item, name, [(split, places), ...])]}; one row per item, one line per split, like Run & Bun's sheet."""
    by = {}
    for r in rows(pretty):
        by.setdefault({"X_SPECIAL": "X_SP_ATK"}.get(r["item"], r["item"]), []).append(r)
    out = {s: [] for s in SECTIONS}
    for it, rs in by.items():
        lines = {}
        for r in rs:
            extra = [x for x in (("hidden" if r["method"] == "Hidden" else "berry tree" if r["method"] == "Berry tree" else ""),
                                 ("needs " + " + ".join(r["needs"]) if r["needs"] else "")) if x]
            t = r["where"] + (f" x{r['qty']}" if r["qty"] > 1 else "") + (f" ({', '.join(extra)})" if extra else "")
            d = lines.setdefault(r["split"], {})
            d[t] = d.get(t, 0) + 1
        out[section(it)].append((it, label(it), [(s, "; ".join(t + (f" [{n} of them]" if n > 1 else "") for t, n in d.items()))
                                                 for s, d in sorted(lines.items())]))
    for s, l in out.items():
        l.sort(key=(lambda r: r[1]) if s in ("TMs", "HMs") else (lambda r: (r[2][0][0], r[1])))
    return out


if __name__ == "__main__":
    import sys
    sys.stdout.reconfigure(encoding="utf-8")
    pr = lambda m: re.sub(r"(?<=[a-z])(?=[A-Z0-9])", " ", m).replace("_", " - ")
    if "--rows" in sys.argv:
        for r in rows(pr):
            if r["method"] in ("Item ball", "Hidden"):
                print(r["split"], r["map"], r["x"], r["y"], r["item"], r["needs"], r["where"])
    else:
        for s, l in sheet(pr).items():
            print("##", s, len(l))
            for it, nm, wh in l:
                print(f"  {'' if icon_png(it) else '[NO ICON] '}{nm} | " + " | ".join(f"[{a}] {b}" for a, b in wh))
