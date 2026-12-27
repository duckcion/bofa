"""Species, families and tiers for the encounter tools, read from the project's own source files."""
import json, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "docgen"))
import extract as E

SP = E.species_current()
DEX = E.national_dex_numbers()
ALIAS = dict(re.findall(r"#define (SPECIES_\w+)\s+(SPECIES_\w+)", E.read_current("include/constants/species.h")))
FORMS = ("_ALOLA", "_GALAR", "_HISUI", "_PALDEA", "_MEGA_X", "_MEGA_Y", "_GMAX", "_PRIMAL", "_TOTEM")
_calc = json.load(open(os.path.join(ROOT, "tools", "damage_calc", "data.json"), encoding="utf-8"))
_abil = {int(k): "ABILITY_" + re.sub(r"\W+", "_", v.upper()).strip("_") for k, v in _calc["abilities"].items()}
# Species whose data sits behind C macros, which extract.py can't read: stats from the calculator, evolutions by hand.
_MACRO = {"SPECIES_UNOWN": [], "SPECIES_MOTHIM": [], "SPECIES_FURFROU": [],
          "SPECIES_SCATTERBUG": [("EVO_LEVEL", "9", "SPECIES_SPEWPA")], "SPECIES_SPEWPA": [("EVO_LEVEL", "12", "SPECIES_VIVILLON")], "SPECIES_VIVILLON": [],
          "SPECIES_FLABEBE": [("EVO_LEVEL", "19", "SPECIES_FLOETTE")], "SPECIES_FLOETTE": [("EVO_ITEM", "ITEM_SHINY_STONE", "SPECIES_FLORGES")], "SPECIES_FLORGES": []}
_MOTHIM = dict(name="Mothim", types=['Bug', 'Flying'], abilities=[], bs=[70, 94, 50, 66, 94, 50])     # MOTHIM_SPECIES_INFO in gen_4_families.h
_MDEX = {"UNOWN": 201, "SCATTERBUG": 664, "SPEWPA": 665, "VIVILLON": 666, "FLABEBE": 669, "FLOETTE": 670, "FLORGES": 671, "FURFROU": 676, "MOTHIM_PLANT": 414, "MOTHIM": 414}
BASE = {}            # dex number -> species constant
for _c, _e in SP.items():
    _n = DEX.get(_e["natDexNum"], 9999)
    if _e["natDexNum"] and _n <= 721 and not (any(f in _c for f in FORMS) or _c.endswith("_MEGA")) and _n not in BASE:
        BASE[_n] = _c
for _s, _ev in _MACRO.items():
    _n = _MDEX[_s[8:]]
    if _n in BASE:
        continue
    _d = next((x for x in _calc["species"] if x["dex"] == _n), _MOTHIM)
    SP[_s] = dict(const=_s, name=_d["name"].split("-")[0], types=["TYPE_" + t.upper() for t in _d["types"]], evolutions=_ev, learnsetSymbol="s%sLevelUpLearnset" % _s[8:].title(),
                  abilities=[_abil.get(a, "ABILITY_NONE") if a else "ABILITY_NONE" for a in _d["abilities"]], **dict(zip(E.STAT_KEYS[:3] + ["baseSpeed", "baseSpAttack", "baseSpDefense"], _d["bs"])))
    BASE[_n] = _s

for _n, _s, _ty in ((493, "ARCEUS", "NORMAL"), (649, "GENESECT", "BUG")):       # macro-built legendaries, only needed by name
    if _n not in BASE:
        BASE[_n] = "SPECIES_" + _s
        _MDEX[_s] = _n
        SP.setdefault(BASE[_n], dict(const=BASE[_n], name=_s.title(), types=["TYPE_" + _ty], abilities=["ABILITY_NONE"], evolutions=[], learnsetSymbol=None, **{k: 120 for k in E.STAT_KEYS}))


def dexnum(const):
    const = ALIAS.get(const, const) if const not in SP else const
    if const in SP and SP[const].get("natDexNum"):
        return DEX.get(SP[const]["natDexNum"], 9999)
    return _MDEX.get(const[8:].split("_ICY")[0].split("_RED")[0].split("_NATURAL")[0], 9999)


PARENT = {}          # dex number -> (previous stage, its first evolution method)
METHODS = {}         # dex number -> every method that gives it
for _n, _c in BASE.items():
    for _ev in SP[_c]["evolutions"]:
        if _ev[0] == "EVO_NONE" or any(f in _ev[2] for f in FORMS):
            continue
        _m = dexnum(_ev[2])
        if _m <= 721 and _m != _n:
            PARENT.setdefault(_m, (_n, _ev))
            METHODS.setdefault(_m, []).append(_ev)


def root(n):
    while n in PARENT:
        n = PARENT[n][0]
    return n


FAM = {}
for _n in sorted(BASE):
    FAM.setdefault(root(_n), []).append(_n)
LEGEND = {144, 145, 146, 150, 151, 243, 244, 245, 249, 250, 251, *range(377, 387), *range(480, 495), *range(638, 650), *range(716, 722)}
FINAL3 = {1, 4, 7, 152, 155, 158, 252, 255, 258, 387, 390, 393, 495, 498, 501, 650, 653, 656}     # starters
FOSSIL = {138, 140, 142, 345, 347, 408, 410, 564, 566, 696, 698}
PSEUDO = {147, 246, 371, 374, 443, 633, 704}


def const_of(name):
    c = "SPECIES_" + name.upper()
    if c in SP or c in ALIAS:
        return c
    raise ValueError("unknown species " + name)


def name_of(n):
    s = SP[BASE[n]].get("name") or BASE[n][8:].title()
    return s


def stage(const, level, margin=6):
    """The stage a wild Pokemon of this level is: the named one, or what it has grown into by level-up evolution."""
    n = dexnum(const)
    while True:
        nxt = [m for m, (p, ev) in PARENT.items() if p == n and ev[0] in ("EVO_LEVEL", "EVO_LEVEL_FEMALE", "EVO_LEVEL_DAY", "EVO_LEVEL_NIGHT", "EVO_LEVEL_NINJASK")
               and level >= int(ev[1]) + margin and not (E.bst(SP[BASE[m]]) >= 600)]
        if not nxt:
            break
        n = min(nxt)
    c = BASE[n]
    short = next((a for a, b in ALIAS.items() if b == c and a + "_" == c[:len(a) + 1]), None)
    return short or c


# ------------------------------------------------------------------ tiers
_BONUS = {"HUGE_POWER": 95, "PURE_POWER": 95, "INTIMIDATE": 22, "MAGIC_GUARD": 25, "SPEED_BOOST": 30, "REGENERATOR": 25, "TECHNICIAN": 18, "LEVITATE": 10,
          "ADAPTABILITY": 22, "SHEER_FORCE": 22, "SWIFT_SWIM": 8, "CHLOROPHYLL": 8, "SAND_RUSH": 10, "PRANKSTER": 22, "MOXIE": 18, "CONTRARY": 15, "GUTS": 12,
          "TINTED_LENS": 12, "SOLID_ROCK": 12, "FILTER": 12, "SERENE_GRACE": 12, "SKILL_LINK": 25, "TRUANT": -200, "DEFEATIST": -25, "WONDER_GUARD": 90, "UNAWARE": 10,
          "ILLUSION": 12, "STURDY": 10, "SHADOW_TAG": 45, "ARENA_TRAP": 30, "WATER_ABSORB": 10, "VOLT_ABSORB": 10, "FLASH_FIRE": 10, "DRY_SKIN": 8, "SAP_SIPPER": 8,
          "THICK_FAT": 12, "RECKLESS": 8, "IRON_FIST": 8, "NO_GUARD": 15, "MOLD_BREAKER": 6, "TOUGH_CLAWS": 18, "MEGA_LAUNCHER": 15, "STANCE_CHANGE": 60, "FLOWER_GIFT": 5}
# Hand corrections, where stats and abilities alone mislead (movepool, typing, how late the family comes online).
_FIX = {"Smeargle": "D", "Ditto": "D", "Unown": "D", "Luvdisc": "D", "Kricketot": "D", "Delibird": "D", "Plusle": "D", "Minun": "D", "Volbeat": "D", "Illumise": "D",
        "Sunkern": "D", "Caterpie": "C", "Weedle": "C", "Scatterbug": "C", "Wurmple": "D", "Happiny": "A", "Wynaut": "C", "Shuckle": "C", "Nincada": "C", "Slakoth": "B",
        "Larvesta": "S", "Munchlax": "A", "Staryu": "A", "Archen": "A", "Aerodactyl": "A", "Togepi": "A", "Eevee": "A", "Magikarp": "A", "Mawile": "B", "Alomomola": "C",
        "Phantump": "B", "Bergmite": "C", "Cryogonal": "C", "Maractus": "C", "Carbink": "C", "Bronzor": "B", "Dedenne": "B", "Vespiquen": "B", "Combee": "C", "Kecleon": "C",
        "Druddigon": "B", "Dunsparce": "C", "Furfrou": "C", "Tropius": "C", "Wailmer": "C", "Lickitung": "B", "Castform_Normal": "C", "Shroomish": "A", "Ferroseed": "A", "Spiritomb": "A",
        "Stunfisk": "C", "Skrelp": "B", "Corsola": "C", "Snorunt": "B", "Honedge": "A", "Meditite": "A", "Abra": "A", "Gastly": "A", "Scyther": "A", "Rotom": "A", "Sewaddle": "B",
        "Vanillite": "B", "Audino": "B", "Beldum": "S", "Azurill": "A", "Zubat": "B", "Tentacool": "B", "Nosepass": "B", "Klefki": "B", "Heatmor": "C", "Solrock": "C",
        "Lunatone": "C", "Shelmet": "B", "Pidove": "C", "Patrat": "C", "Cherubi": "C", "Skiddo": "B", "Amaura": "B", "Shieldon": "B", "Emolga": "B", "Lapras": "A", "Relicanth": "C",
        "Phanpy": "B", "Pumpkaboo": "B", "Throh": "B", "Sawk": "B", "Druddigon ": "B", "Farfetchd": "C", "Slugma": "B", "Torkoal": "C", "Dwebble": "B", "Tangela": "B", "Qwilfish": "B",
        "Girafarig": "B", "Miltank": "B", "Swirlix": "B", "Spritzee": "C", "Cubchoo": "B", "Snover": "B", "Stantler": "B", "Onix": "B", "Sableye": "B", "Bouffalant": "B", "Panpour": "B",
        "Pansear": "B", "Pansage": "B", "Durant": "B", "Exeggcute": "B", "Seel": "C", "Roggenrola": "B", "Geodude": "B", "Shellder": "B", "Mantyke": "C", "Smoochum": "C", "Drowzee": "B"}


def _score(n):
    best = -999
    for m in FAM[n]:
        e = SP[BASE[m]]
        ab = [a[8:] for a in e["abilities"][:2] if a != "ABILITY_NONE"] or [""]
        bonus = sum(_BONUS.get(a, 0) for a in ab) / len(ab)
        off = max(e["baseAttack"], e["baseSpAttack"])
        best = max(best, E.bst(e) + bonus + (off - 95) * 0.4 + (e["baseSpeed"] - 80) * 0.2)
    return best


SCORE = {n: _score(n) for n in FAM}


def _tier(n):
    nm = BASE[n][8:].title()
    if n in LEGEND:
        return "L"
    for k in (nm, nm.replace("_Plant", "").replace("_Average", "").replace("_Normal", "")):
        if k in _FIX:
            return _FIX[k]
    s = SCORE[n]
    if n in PSEUDO or s >= 580:
        return "S"
    return "A" if s >= 540 or n in FINAL3 else "B" if s >= 487 else "C" if s >= 425 else "D"


TIER = {n: _tier(n) for n in FAM}
VALUE = {"S": 5, "A": 4, "B": 3, "C": 2, "D": 1}
