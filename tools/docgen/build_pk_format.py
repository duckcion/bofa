"""Rebuild BOFA_Documentation.xlsx in the exact Platinum Kaizo docs layout.

Run after tools/docgen/generate_workbook.py:  python tools/docgen/build_pk_format.py [out.xlsx]
Writes development_reports/BOFA_Docs_PK_Format.xlsx.

Every font, fill, border, alignment, row height and column width is copied from
tools/docgen/pk_template.xlsx (made from the Platinum Kaizo docs by make_pk_template.py),
and the data-dependent colours (type colours, changed-stat colours) come from pk_colors.json,
so the sheets look exactly like Platinum Kaizo's. The PK docs' Excel tables use custom table
styles; their header colour and row stripes are applied here as direct cell fills.

Sheet order follows the PK docs; BOFA-only tabs (Item Locations, Gift Pokemon, TM & HM Locations,
Pokemon Availability, Progression, Balance Issues, Change Log) follow, in the same style.
"""
import glob
import json
import os
import re
import subprocess
import sys
from copy import copy

import pandas as pd
from openpyxl import Workbook, load_workbook
from openpyxl.comments import Comment
from openpyxl.formatting.rule import FormulaRule
from openpyxl.styles import Alignment, Font
from openpyxl.styles import PatternFill as _PatternFill
from openpyxl.utils import get_column_letter as L


def PatternFill(*args, fgColor=None, bgColor=None, **kw):
    """PatternFill with opaque ARGB colours, like the PK workbook (FFrrggbb, not 00rrggbb)."""
    def argb(c):
        return "FF" + c if isinstance(c, str) and len(c) == 6 else c
    if fgColor is not None:
        kw["fgColor"] = argb(fgColor)
    if bgColor is not None:
        kw["bgColor"] = argb(bgColor)
    return _PatternFill(*args, **kw)

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import extract as X  # noqa: E402
import split1_plan as plan  # noqa: E402

DECOMP = os.path.abspath(os.path.join(HERE, "..", ".."))
SRC = os.environ.get("BOFA_SRC") or os.path.join(DECOMP, "development_reports", "BOFA_Documentation.xlsx")
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(DECOMP, "development_reports", "BOFA_Docs_PK_Format.xlsx")

TPL = load_workbook(os.path.join(HERE, "pk_template.xlsx"))
with open(os.path.join(HERE, "pk_colors.json"), encoding="utf-8") as _fh:
    COLORS = json.load(_fh)
# Fairy is not in Platinum; give it the PK palette's pink.
COLORS["type_fill"].setdefault("Fairy", "FFC0CB")
COLORS["type_font"].setdefault("Fairy", "000000")
COLORS["move_type_fill"].setdefault("Fairy", "F4C2D7")
COLORS["move_type_fill"].setdefault("Stellar", "D5A6BD")


_SRC_SHEETS = None


def rd(sheet):
    global _SRC_SHEETS
    if _SRC_SHEETS is None:
        _SRC_SHEETS = pd.read_excel(SRC, sheet_name=None, header=2)
    return _SRC_SHEETS[sheet].copy()


def blank(v):
    return v is None or (isinstance(v, float) and pd.isna(v)) or str(v).strip() in ("", "nan")


def num(v):
    try:
        f = float(v)
        return int(f) if f == int(f) else f
    except (TypeError, ValueError):
        return v


def mkey(name):
    return re.sub(r"[^a-z0-9]", "", str(name).lower())


# ================================================================ style copying
_STYLE = {}


def S(sheet, coord):
    """Style of a template cell: (font, fill, border, alignment, number_format)."""
    key = (sheet, coord)
    if key not in _STYLE:
        c = TPL[sheet][coord]
        _STYLE[key] = (c.font, c.fill, c.border, c.alignment, c.number_format)
    return _STYLE[key]


def font_with(f, **kw):
    args = dict(name=f.name, sz=f.sz, b=f.b, i=f.i, u=f.u, strike=f.strike, color=f.color,
                vertAlign=f.vertAlign, charset=f.charset, family=f.family, scheme=f.scheme)
    args.update(kw)
    return Font(**args)


_RESOLVED = {}   # template style tuple -> style array already registered in the output workbook


def put(ws, r, c, v=None, st=None, fill=None, bold=None, color=None, wrap=None, halign=None):
    cell = ws.cell(r, c)
    if v is not None:
        cell.value = v
    if st is not None:
        cached = _RESOLVED.get(id(st))
        if cached is not None:
            cell._style = copy(cached)
        else:
            f, fl, b, a, nf = st
            cell.font, cell.fill, cell.border, cell.alignment = copy(f), copy(fl), copy(b), copy(a)
            cell.number_format = nf
            _RESOLVED[id(st)] = copy(cell._style)
    if fill:
        cell.fill = PatternFill("solid", fgColor=fill)
    if bold is not None or color is not None:
        kw = {}
        if bold is not None:
            kw["b"] = bold
        if color is not None:
            kw["color"] = color
        cell.font = font_with(cell.font, **kw)
    if wrap is not None or halign is not None:
        a = cell.alignment
        cell.alignment = Alignment(horizontal=halign or a.horizontal, vertical=a.vertical,
                                   wrap_text=wrap if wrap is not None else a.wrap_text)
    return cell


def setup_sheet(ws, tsheet):
    t = TPL[tsheet]
    ws.sheet_format.defaultColWidth = t.sheet_format.defaultColWidth
    ws.sheet_format.defaultRowHeight = t.sheet_format.defaultRowHeight
    ws.freeze_panes = t.freeze_panes


def copy_widths(ws, tsheet, upto=None):
    for letter, dim in TPL[tsheet].column_dimensions.items():
        if dim.width and (upto is None or dim.min <= upto):
            ws.column_dimensions[letter].width = dim.width


# PK's Excel tables use custom table styles (header colour + white / tinted row stripes).
TABLE_STYLE = {
    "Personal": ("5B95F9", "E8F0FE"), "Items": ("5B95F9", "E8F0FE"),
    "Evolutions": ("F46524", "FFE6DD"), "Level-Up Learnsets": ("4DD0E1", "E0F7FA"),
    "Ability Changes": ("BDBDBD", "D6D2D2"), "Moves": ("C4C3F7", "E8E7FC"),
    "TM Learnsets": ("999999", "F3F3F3"),
}


def table(ws, tsheet, headers, rows, tpl_header_row=1, tpl_body_row=2, start_row=1, style=None,
          cell_hook=None, header_cols=None):
    """Write a PK table: header row + body rows, styles from the template, stripes from the table style.

    cell_hook(cell, row_index, col_index, value) may override per-cell formatting.
    """
    hdr_fill, stripe = TABLE_STYLE[style or tsheet]
    t = TPL[tsheet]
    tmax = t.max_column
    for c, h in enumerate(headers, 1):
        tc = min(c, tmax) if header_cols is None else header_cols(c)
        cell = put(ws, start_row, c, h, S(tsheet, f"{L(tc)}{tpl_header_row}"))
        if not cell.fill.fill_type:
            cell.fill = PatternFill("solid", fgColor=hdr_fill)
    for i, row in enumerate(rows):
        r = start_row + 1 + i
        for c, v in enumerate(row, 1):
            tc = min(c, tmax) if header_cols is None else header_cols(c)
            cell = put(ws, r, c, None if blank(v) else v, S(tsheet, f"{L(tc)}{tpl_body_row}"))
            cell.fill = PatternFill(fill_type=None)
            if i % 2 == 1:
                cell.fill = PatternFill("solid", fgColor=stripe)
            if cell_hook:
                cell_hook(cell, i, c, v)
    return start_row + len(rows)


# ================================================================ names
FORM_WORDS = {"Alola", "Galar", "Hisui", "Paldea", "Mega", "Gmax", "Primal"}


def form_label(species, const):
    base = "SPECIES_" + re.sub(r"[^A-Z0-9]", "_", species.upper())
    suffix = const[len(base):].strip("_") if const.startswith(base) else ""
    return f"{species} ({suffix.replace('_', ' ').title()})" if suffix else species


def showdown_id(species):
    words = species.replace("♀", "-F").replace("♂", "-M").split()
    if len(words) > 1 and words[-1] in FORM_WORDS:
        return re.sub(r"[^a-z0-9]", "", "".join(words[:-1]).lower()) + "-" + words[-1].lower()
    return re.sub(r"[^a-z0-9\-]", "", species.lower().replace(" ", ""))


def sprite_formula(species, size=None):
    url = f"https://play.pokemonshowdown.com/sprites/gen5/{showdown_id(species)}.png"
    return f'=IFERROR(_xlfn.IMAGE("{url}","{species}"),"")'


def pretty_loc(loc):
    if blank(loc) or str(loc).startswith("UNVERIFIED"):
        return "Unknown Location (no script reference)"
    parts = []
    for piece in str(loc).split(", "):
        segs = []
        for s in piece.split("_"):
            s = re.sub(r"(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z])", " ", s)
            s = re.sub(r"(\d) ([FR])\b", r"\1\2", s)
            s = re.sub(r"^SS ?", "S.S. ", s)
            segs.append(s)
        parts.append(" - ".join(segs))
    return " / ".join(parts)


MAP_ORDER = [
    "Route101", "OldaleTown", "Route103", "Route102", "PetalburgCity", "PetalburgCoast", "Route104",
    "PetalburgWoods", "RustboroCity", "Route116", "RusturfTunnel", "Hollowbrook", "GraniteShore",
    "Route105", "DewfordTown", "Route106", "GraniteCave", "Route107", "Route108", "Route109",
    "SlateportCity", "Route110", "MauvilleCity", "Route117", "VerdanturfTown", "TrainerGrove",
    "Route111", "Route112", "FieryPath", "Route113", "FallarborTown", "Route114", "MeteorFalls",
    "Route115", "MtChimney", "JaggedPass", "LavaridgeTown", "WraithwoodForest", "Route118",
    "Route119", "FortreeCity", "Route120", "Route121", "SafariZone", "LilycoveCity", "MtPyre",
    "Route122", "Route123", "MagmaHideout", "AquaHideout", "Route124", "MossdeepCity", "Route125",
    "ShoalCave", "Route126", "Route127", "Route128", "SeafloorCavern", "SootopolisCity",
    "CaveOfOrigin", "Route129", "Route130", "Route131", "PacifidlogTown", "Route132", "Route133",
    "Route134", "AbandonedShip", "SSTidal", "VictoryRoad", "EverGrandeCity", "BattleFrontier",
]
E4_ORDER = ["SidneysRoom", "PhoebesRoom", "GlaciasRoom", "DrakesRoom", "ChampionsRoom"]


def loc_key(loc):
    loc = "" if blank(loc) else str(loc)
    first = loc.split(", ")[0]
    base = first.split("_")[0]
    is_gym = "_Gym" in loc
    idx = next((i for i, m in enumerate(MAP_ORDER) if base.startswith(m)), len(MAP_ORDER))
    e4 = next((i for i, m in enumerate(E4_ORDER) if m in loc), -1)
    if loc.startswith("UNVERIFIED"):
        idx = 999
    nums = [int(n) for n in re.findall(r"\d+", first)]
    return (is_gym, idx, e4, nums, first)


# ================================================================ load
stats = rd("Pokemon Stats").dropna(subset=["Species"])
abil = rd("Ability Changes").dropna(subset=["Species"])
evo = rd("Evolution Changes").dropna(subset=["Species"])
learn = rd("Level-Up Learnsets").dropna(subset=["Species", "Level"])
moves = rd("Move Changes")

move_type = {mkey(k): v for k, v in zip(moves["Move"], moves["New Type"])}
for _c in ["Orig Ability 1", "Orig Ability 2", "Orig Hidden", "New Ability 1", "New Ability 2", "New Hidden"]:
    abil[_c] = abil[_c].apply(lambda v: "-" if blank(v) or str(v).strip() == "None" else v)
abil_by_const = abil.set_index("Const")

# ---------------------------------------------------------------- Gen 1-6 scope
LAST_GEN6_DEX = 721
LAST_GEN6_MOVE = 621
LATER_FORMS = re.compile(
    r"ALOLA|GALAR|HISUI|PALDEA|GMAX|TOTEM|PIKACHU_(HOENN|KALOS|ORIGINAL|PARTNER|SINNOH|STARTER|UNOVA|WORLD)"
    r"|EEVEE_STARTER|DIALGA_ORIGIN|PALKIA_ORIGIN|BASCULIN_WHITE|GRENINJA_(ASH|BATTLE_BOND)|POWER_CONSTRUCT"
    r"|ZYGARDE_COMPLETE")


def gen6_species(dex, const):
    return not blank(dex) and float(dex) <= LAST_GEN6_DEX and not LATER_FORMS.search(str(const))


GEN6_CONSTS = {c for d, c in zip(stats["Nat Dex #"], stats["Form/Const"]) if gen6_species(d, c)}
GEN6_NAMES = {form_label(sp, c).upper() for sp, c in zip(stats["Species"], stats["Form/Const"]) if c in GEN6_CONSTS}
stats = stats[stats["Form/Const"].isin(GEN6_CONSTS)]
abil = abil[abil["Const"].isin(GEN6_CONSTS)]
evo = evo[evo["Const"].isin(GEN6_CONSTS)]

move_ids = {}
with open(os.path.join(DECOMP, "include", "constants", "moves.h"), encoding="utf-8") as fh:
    for m in re.finditer(r"#define (MOVE_[A-Z0-9_]+)\s+(\d+)\b", fh.read()):
        move_ids[m.group(1)] = int(m.group(2))
# Later-gen moves are kept only if Platinum Kaizo also uses them (list saved in pk_colors.json's sibling).
PK_MOVES_FILE = os.path.join(HERE, "pk_moves.json")
PK_MOVES = set(json.load(open(PK_MOVES_FILE, encoding="utf-8"))) if os.path.exists(PK_MOVES_FILE) else set()
moves = moves[(moves["Const"].map(lambda c: move_ids.get(c, 9999)) <= LAST_GEN6_MOVE)
              | moves["Move"].map(mkey).isin(PK_MOVES)]
GEN6_MOVES = {mkey(m) for m in moves["Move"]}
MOVE_NAME = dict(zip(moves["Const"], moves["Move"]))
ALL_MOVE_NAME = dict(zip(rd("Move Changes")["Const"], rd("Move Changes")["Move"]))

learnsets, const_symbol, sym_owner = {}, {}, {}
for _, r in learn.iterrows():
    sym = r["Learnset Symbol"]
    const_symbol.setdefault(r["Const"], sym)
    if sym_owner.setdefault(sym, r["Const"]) == r["Const"]:
        learnsets.setdefault(sym, []).append((int(r["Level"]), r["Move"]))


def species_const(name):
    return "SPECIES_" + re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_")


def default_moves(species, level):
    """Expansion fills empty trainer movesets with the last 4 distinct level-up moves <= level."""
    sym = const_symbol.get(species_const(species))
    if sym is None:
        return []
    known = []
    for lv, mv in learnsets[sym]:
        if lv <= level and mv not in known:
            if len(known) == 4:
                known.pop(0)
            known.append(mv)
    return known


def default_ability(species):
    c = species_const(species)
    if c in abil_by_const.index:
        return abil_by_const.loc[c, "New Ability 1"]
    return ""


# ---------------------------------------------------------------- extra species fields (Personal sheet)
def _item_names():
    out = {}
    text = X.read_current("src/data/items.h") or ""
    for m in re.finditer(r"^    \[(ITEM_[A-Z0-9_]+)\] =\s*\{(.*?)^    \},", text, re.M | re.S):
        n = re.search(r'\.name = (?:_|ITEM_NAME)\("(.*?)"\)', m.group(2))
        if n:
            out[m.group(1)] = n.group(1)
    return out


ITEM_NAME = _item_names()
_POKEMON_H = X.read_current("include/constants/pokemon.h") or ""


def _const_int(token):
    token = token.strip()
    m = re.search(r"#define\s+" + re.escape(token) + r"\s+(.+)", _POKEMON_H)
    if not m:
        return X._eval_expr(token, None)
    expr = m.group(1).strip()
    while expr.startswith("(") and expr.endswith(")"):
        expr = expr[1:-1].strip()
    expr = expr.replace("(", "").replace(")", "")
    return X._eval_expr(expr, None)


def _gender(expr):
    expr = expr.strip()
    m = re.match(r"PERCENT_FEMALE\(([\d.]+)\)", expr)
    if m:
        return min(254, int(float(m.group(1)) * 255 / 100))
    return {"MON_MALE": 0, "MON_FEMALE": 254, "MON_GENDERLESS": 255}.get(expr, expr)


def _words(const, prefix):
    s = const.replace(prefix, "").replace("_", " ").title()
    return re.sub(r"(\D) (\d)$", r"\1 \2", s)


EGG_NAMES = {"NO_EGGS_DISCOVERED": "Undiscovered", "HUMAN_LIKE": "Human-Like", "WATER_1": "Water 1",
             "WATER_2": "Water 2", "WATER_3": "Water 3"}

PERSONAL = {}
for rel in X.SPECIES_FILES:
    for const, block in X._iter_species_blocks(X.read_current(rel) or ""):
        def field(name):
            m = re.search(r"\." + name + r"\s*=\s*([^\n]+?),\s*\n", block)
            return m.group(1).strip() if m else None
        e = {}
        for k in ("catchRate", "expYield", "eggCycles", "safariZoneFleeRate"):
            e[k] = X._resolve_int(block, k)
        fr = field("friendship")
        e["friendship"] = None if fr is None else (int(fr) if fr.isdigit() else _const_int(fr))
        g = field("genderRatio")
        e["genderRatio"] = None if g is None else _gender(g)
        gr = field("growthRate")
        e["growthRate"] = None if gr is None else _words(gr, "GROWTH_")
        eg = re.search(r"\.eggGroups\s*=\s*MON_EGG_GROUPS\(([^)]*)\)", block)
        groups = [x.strip().replace("EGG_GROUP_", "") for x in eg.group(1).split(",")] if eg else []
        groups = [EGG_NAMES.get(x, x.replace("_", " ").title()) for x in groups]
        e["eggGroups"] = (groups + groups[:1])[:2] if groups else [None, None]
        for k in ("itemCommon", "itemRare"):
            v = field(k)
            e[k] = ITEM_NAME.get(v, v) if v else None
        tl = field("teachableLearnset")
        e["teachable"] = tl
        PERSONAL[const] = e

# ---------------------------------------------------------------- move flags (Moves sheet)
MOVE_INFO = X.moves_current()
MOVE_FLAGS = {}
_mtext = X.read_current(X.MOVES_FILE) or ""
for m in re.finditer(r"\[(MOVE_[A-Z0-9_]+)\]\s*=\s*\n\s*\{", _mtext):
    start, depth, i = m.end(), 1, m.end()
    while depth > 0 and i < len(_mtext):
        depth += {"{": 1, "}": -1}.get(_mtext[i], 0)
        i += 1
    block = _mtext[start:i]
    MOVE_FLAGS[m.group(1)] = {f for f in re.findall(r"\.(\w+)\s*=\s*TRUE", block)}

TARGETS = {
    "MOVE_TARGET_SELECTED": "One opponent", "MOVE_TARGET_DEPENDS": "Automatic",
    "MOVE_TARGET_USER_OR_SELECTED": "User or ally", "MOVE_TARGET_RANDOM": "Random",
    "MOVE_TARGET_BOTH": "Both opponents", "MOVE_TARGET_USER": "User",
    "MOVE_TARGET_FOES_AND_ALLY": "Both opponents and ally", "MOVE_TARGET_OPPONENTS_FIELD": "Opponent's side of field",
    "MOVE_TARGET_ALLY": "Ally", "MOVE_TARGET_ALL_BATTLERS": "Entire field",
}

# ---------------------------------------------------------------- trainer pictures
REPO_URL = "https://raw.githubusercontent.com/duckcion/bofa/garett2"
try:
    _git = os.environ.get("GIT", "git")
    _remote = subprocess.run([_git, "remote", "get-url", "origin"], cwd=DECOMP, capture_output=True, text=True).stdout.strip()
    _branch = subprocess.run([_git, "rev-parse", "--abbrev-ref", "HEAD"], cwd=DECOMP, capture_output=True, text=True).stdout.strip()
    _m = re.search(r"github\.com[/:]([^/]+/[^/.]+)", _remote)
    if _m and _branch:
        REPO_URL = f"https://raw.githubusercontent.com/{_m.group(1)}/{_branch}"
except OSError:
    pass

TRAINER_PIC = {}        # trainer ID -> raw GitHub URL (IMAGE() fallback)
TRAINER_PIC_FILE = {}   # trainer ID -> local png
_tp = X.read_current("src/data/trainers.party") or ""
for m in re.finditer(r"^=== (TRAINER_\w+) ===\r?\n(.*?)(?=^=== |\Z)", _tp, re.M | re.S):
    pm = re.search(r"^Pic:\s*(.+?)\s*$", m.group(2), re.M)
    if pm:
        fn = re.sub(r"[^a-z0-9]+", "_", pm.group(1).strip().lower()).strip("_") + ".png"
        path = os.path.join(DECOMP, "graphics", "trainers", "front_pics", fn)
        if os.path.exists(path):
            TRAINER_PIC[m.group(1)] = f"{REPO_URL}/graphics/trainers/front_pics/{fn}"
            TRAINER_PIC_FILE[m.group(1)] = path

# ---------------------------------------------------------------- embedded sprites (show in any Excel)
# The game's own front sprites, embedded as pictures over the cells (IMAGE() formulas only render in
# Excel 365 / Google Sheets). First animation frame, palette colour 0 made transparent, scaled up with
# nearest-neighbour so the pixel art stays sharp.
import io  # noqa: E402
from openpyxl.drawing.image import Image as XLImage  # noqa: E402
from openpyxl.drawing.spreadsheet_drawing import AnchorMarker, OneCellAnchor  # noqa: E402
from openpyxl.drawing.xdr import XDRPositiveSize2D  # noqa: E402
from openpyxl.utils.units import pixels_to_EMU  # noqa: E402
from PIL import Image as PILImage  # noqa: E402

_FRONT_FILE = {}
for _m in re.finditer(r"const u32 (gMonFrontPic_\w+)\[\] = INCBIN_U32\(\"(graphics/[^\"]+?)\.4bpp\.lz\"\)",
                      X.read_current("src/data/graphics/pokemon.h") or ""):
    _FRONT_FILE.setdefault(_m.group(1), _m.group(2) + ".png")     # first INCBIN = the non-GBA sprite
SPECIES_SPRITE, _NAME_TO_CONST = {}, {}
for _rel in X.SPECIES_FILES:
    for _c, _b in X._iter_species_blocks(X.read_current(_rel) or ""):
        _fp = re.search(r"\.frontPic\s*=\s*(gMonFrontPic_\w+)", _b)
        if _fp and _fp.group(1) in _FRONT_FILE:
            SPECIES_SPRITE[_c] = os.path.join(DECOMP, _FRONT_FILE[_fp.group(1)])
        _nm = re.search(r'\.speciesName\s*=\s*_\("([^"]+)"\)', _b)
        if _nm:
            _NAME_TO_CONST.setdefault(_nm.group(1).upper(), _c)
_PNG_CACHE = {}


def sprite_png(path, scale=2):
    """PNG bytes of the first 64x64 frame of a GBA sprite sheet, transparent background, scaled up."""
    key = (path, scale)
    if key not in _PNG_CACHE:
        im = PILImage.open(path)
        w = im.width
        frame = im.crop((0, 0, w, w))                      # anim_front sheets stack frames vertically
        rgba = frame.convert("RGBA")
        if frame.mode == "P":
            px, a = frame.load(), rgba.load()
            for y in range(w):
                for x in range(w):
                    if px[x, y] == 0:
                        a[x, y] = (0, 0, 0, 0)
        rgba = rgba.resize((w * scale, w * scale), PILImage.NEAREST)
        buf = io.BytesIO()
        rgba.save(buf, "PNG")
        _PNG_CACHE[key] = buf.getvalue()
    return _PNG_CACHE[key]


def species_sprite_path(name):
    n = str(name).strip()
    c = n if n.startswith("SPECIES_") else "SPECIES_" + re.sub(r"[^A-Z0-9]+", "_", n.upper().replace(".", "")).strip("_")
    c = c if c in SPECIES_SPRITE else _NAME_TO_CONST.get(n.upper(), c)
    for cand in (c, c + "_M", c + "_SPRING", c + "_EAST", c + "_NORMAL", c + "_PLANT", c + "_INCARNATE"):
        if cand in SPECIES_SPRITE:
            return SPECIES_SPRITE[cand]
    return None


def embed(ws, path, row, col, size, box_w, box_h):
    """Place a sprite centred in a box (px) whose top-left is cell (row, col)."""
    if not path or not os.path.exists(path):
        return False
    img = XLImage(io.BytesIO(sprite_png(path)))
    img.width = img.height = size
    off_x, off_y = max(0, (box_w - size) // 2), max(0, (box_h - size) // 2)
    img.anchor = OneCellAnchor(_from=AnchorMarker(col=col - 1, colOff=pixels_to_EMU(off_x), row=row - 1,
                                                  rowOff=pixels_to_EMU(off_y)),
                               ext=XDRPositiveSize2D(pixels_to_EMU(size), pixels_to_EMU(size)))
    ws.add_image(img)
    return True


def col_px(ws, letters):
    """Pixel width of a run of columns (Excel: about 7 px per character + 5 px padding)."""
    w = 0
    for letter in letters:
        cw = ws.column_dimensions[letter].width or ws.sheet_format.defaultColWidth or 12.63
        w += int(cw * 7 + 5)
    return w

wb = Workbook()
wb.remove(wb.active)

# ================================================================ Personal
ws = wb.create_sheet("Personal")
setup_sheet(ws, "Personal")
copy_widths(ws, "Personal")
P_HEAD = [" ", "Name", "HP", "Attack", "Defense", "Sp. Atk", "Sp. Def", "Speed", "BST", "Type 1", "Type 2",
          "Catch Rate", "Exp Drop", "Uncommon Held Item", "Rare Held Item", "Gender Ratio", "Hatch Multiplier",
          "Base Happiness", "Growth Rate", "Egg Group 1", "Egg Group 2", "Ability 1", "Ability 2",
          "Safari Zone Run Chance", "Hidden Ability"]
STAT_COLS = [("HP", 3), ("Atk", 4), ("Def", 5), ("SpA", 6), ("SpD", 7), ("Spe", 8), ("BST", 9)]
rows = [[0, "-----", 0, 0, 0, 0, 0, 0, 0, "Normal", "Normal", 0, 0, None, None, 0, 0, 0, "Medium Fast", "~", "~",
         "-", "-", 0, "-"]]
changed_cells = {}
for _, s in stats.iterrows():
    const = s["Form/Const"]
    pe = PERSONAL.get(const, {})
    row = [num(s["Nat Dex #"]), form_label(s["Species"], const).upper()]
    for key, col in STAT_COLS:
        old, new = num(s[f"Orig {key}"]), num(s[f"New {key}"])
        if not blank(old) and not blank(new) and old != new:
            d = new - old
            row.append(f"{new} ({'+' if d > 0 else ''}{d})")
            changed_cells[(len(rows), col)] = "up" if d > 0 else "down"
        else:
            row.append(new)
    t = [x.strip() for x in str(s["New Typing"]).split("/")]
    t += t[:1] * (2 - len(t))
    row += t[:2]
    a = abil_by_const.loc[const] if const in abil_by_const.index else None
    eg = pe.get("eggGroups", [None, None])
    row += [pe.get("catchRate"), pe.get("expYield"), pe.get("itemCommon"), pe.get("itemRare"), pe.get("genderRatio"),
            pe.get("eggCycles"), pe.get("friendship"), pe.get("growthRate"), eg[0], eg[1],
            None if a is None else a["New Ability 1"], None if a is None else a["New Ability 2"],
            pe.get("safariZoneFleeRate") or 0, None if a is None else a["New Hidden"]]
    rows.append(row)

# template row 3 (BULBASAUR) holds the plain body styles; row 2 the dummy row.
_P_BODY_FILLS = {c: S("Personal", f"{L(c)}3")[1] for c in range(3, 10)}


def personal_hook(cell, i, c, v):
    if 3 <= c <= 9:
        cell.fill = copy(_P_BODY_FILLS[c])
        kind = changed_cells.get((i, c))
        if kind:
            cell.fill = PatternFill("solid", fgColor=COLORS["stat_" + kind][L(c)])
            cell.font = font_with(cell.font, b=True)
    elif c in (10, 11) and isinstance(v, str):
        cell.fill = PatternFill("solid", fgColor=COLORS["type_fill"].get(v, "D9D9D9"))
        cell.font = font_with(cell.font, color=COLORS["type_font"].get(v, "000000"))


table(ws, "Personal", P_HEAD, rows, tpl_body_row=3, cell_hook=personal_hook,
      header_cols=lambda c: min(c, 24))

# ================================================================ Ability Changes
ws = wb.create_sheet("Ability Changes")
setup_sheet(ws, "Ability Changes")
copy_widths(ws, "Ability Changes")
ws.column_dimensions["D"].width = TPL["Ability Changes"].column_dimensions["C"].width
rows = [[form_label(a["Species"], a["Const"]).upper(), a["New Ability 1"], a["New Ability 2"], a["New Hidden"]]
        for _, a in abil[abil["Changed?"].notna()].iterrows()]
table(ws, "Ability Changes", ["Pokémon Name", "Ability 1", "Ability 2", "Hidden Ability"], rows,
      header_cols=lambda c: min(c, 3))


# ================================================================ Evolutions
def split_evos(text):
    out = []
    if blank(text) or str(text).strip() == "None":
        return out
    for part in str(text).split("; "):
        how, res = part.rsplit(" -> ", 1) if " -> " in part else (part, "")
        if how == "None":
            continue
        m = re.match(r"Lv (\d+)$", how)
        if m:
            out.append(("Level Up", int(m.group(1)), res))
            continue
        m = re.match(r"(.+?) \((.+)\)$", how)
        if m:
            out.append((m.group(1), m.group(2), res))
            continue
        m = re.match(r"(Specific Map|Friendship Move Type|Move|Level Female|Level Male|Party|Item Hold Day|Item Hold Night) (.+)", how)
        if m:
            out.append((m.group(1), m.group(2).replace("MAP_", "").replace("TYPE_", "").replace("_", " ").title(), res))
            continue
        out.append((how, "", res))
    return out


ws = wb.create_sheet("Evolutions")
setup_sheet(ws, "Evolutions")
copy_widths(ws, "Evolutions")
max_e = max(7, max(len(split_evos(v)) for v in evo["New Evolution"]))
heads = ["ID Number", "Name"]
for i in range(max_e):
    sfx = "" if i == 0 else f" {i + 1}"
    heads += [f"Method{sfx}", f"Required{sfx}", f"Result{sfx}"]
dex_of = dict(zip(stats["Form/Const"], stats["Nat Dex #"]))
rows = [[0, "-----"] + ["None", None, "-----"] * max_e]
for _, e in evo.iterrows():
    ev = split_evos(e["New Evolution"])
    row = [num(dex_of.get(e["Const"])), form_label(e["Species"], e["Const"]).upper()]
    for k in range(max_e):
        if k < len(ev):
            m, req, res = ev[k]
            row += [m, num(req) if req != "" else None, str(res).upper()]
        else:
            row += ["None", None, "-----"]
    rows.append(row)
table(ws, "Evolutions", heads, rows, header_cols=lambda c: min(c, 23))

# ================================================================ Level-Up Learnsets
ws = wb.create_sheet("Level-Up Learnsets")
setup_sheet(ws, "Level-Up Learnsets")
copy_widths(ws, "Level-Up Learnsets")
seen_sym, sym_name = [], {}
for _, l in learn.iterrows():
    sym = l["Learnset Symbol"]
    if sym not in sym_name and sym_owner[sym] in GEN6_CONSTS:
        sym_name[sym] = (form_label(l["Species"], l["Const"]), dex_of.get(l["Const"]))
        seen_sym.append(sym)
g6_sets = {s: [(lv, mv) for lv, mv in learnsets[s] if mkey(mv) in GEN6_MOVES] for s in seen_sym}
later = {s: [mv for lv, mv in learnsets[s] if mkey(mv) not in GEN6_MOVES] for s in seen_sym}
max_m = max(21, max(len(v) for v in g6_sets.values()))
heads = [" ", "Name"]
for i in range(max_m):
    if i == 20:
        heads += ["Move", "Level"]
    else:
        sfx = "" if i == 0 else f" {i + 1}"
        heads += [f"Move{sfx}", f"Level{sfx}"]
heads += ["Other Gen 7+ moves still in learnset"]
rows = [[0, "-----"]]
for sym in seen_sym:
    name, dex = sym_name[sym]
    row = [num(dex), name.upper()]
    for lv, mv in g6_sets[sym]:
        row += [mv, "Evo" if lv == 0 else lv]
    row += [None] * (2 + max_m * 2 - len(row))
    row.append(", ".join(later[sym]) or None)
    rows.append(row)
table(ws, "Level-Up Learnsets", heads, rows, header_cols=lambda c: min(c, 30) if c > 2 else c)
ws.column_dimensions[L(len(heads))].width = 60

# ================================================================ Moves
ws = wb.create_sheet("Moves")
setup_sheet(ws, "Moves")
copy_widths(ws, "Moves")
M_HEAD = ["ID Number", "Name", "Additional Effect", "Category", "Power", "Type", "Accuracy", "PP",
          "Additional Effect Chance (%)", "Target(s)", "Priority", "Contact Move", "Blocked by Protect",
          "Reflected by Magic Coat", "Affected by Snatch", "Affected by Mirror Move"]
rows = []
for _, m in moves.sort_values("Const", key=lambda s: s.map(lambda c: move_ids.get(c, 9999))).iterrows():
    const = m["Const"]
    info = MOVE_INFO.get(const, {})
    fl = MOVE_FLAGS.get(const, set())
    chance = 0 if blank(m["Secondary Chance"]) else num(str(m["Secondary Chance"]).split(",")[0])
    rows.append([move_ids.get(const), m["Move"], info.get("description") or "None", m["New Category"],
                 num(m["New Power"]) if not blank(m["New Power"]) else 0, m["New Type"],
                 num(m["New Acc"]) if not blank(m["New Acc"]) else 0, num(m["New PP"]), chance,
                 TARGETS.get(info.get("target"), str(info.get("target") or "").replace("MOVE_TARGET_", "").title()),
                 num(m["New Priority"]) if not blank(m["New Priority"]) else 0,
                 "makesContact" in fl, "ignoresProtect" not in fl, "magicCoatAffected" in fl,
                 "snatchAffected" in fl, "mirrorMoveBanned" not in fl])
end = table(ws, "Moves", M_HEAD, rows)
ws.conditional_formatting.add(f"A1:{L(len(M_HEAD))}{end}", FormulaRule(
    formula=['NOT(ISERROR(SEARCH("TRUE",A1)))'], fill=PatternFill("solid", fgColor="C8E2BB", bgColor="C8E2BB")))


# ================================================================ AI Changes
def git_log(grep):
    git = os.environ.get("GIT", "git")
    try:
        out = subprocess.run([git, "log", "--reverse", "-i", f"--grep={grep}", "--format=%ad|%s", "--date=short"],
                             cwd=DECOMP, capture_output=True, text=True, encoding="utf-8").stdout
    except OSError:
        return []
    return [ln.split("|", 1) for ln in out.splitlines() if "|" in ln]


ws = wb.create_sheet("AI Changes")
lines = ["BOFA AI CHANGES:", ""]
for date, subj in git_log(r"\bAI\b"):
    lines.append(f"-{subj} ({date})")
flags = sorted({f for s in ["Split 1", "Split 2", "Split 3", "Split 4", "Split 5", "Split 6", "Split 7", "Split 8",
                            "Elite Four & Champion", "Postgame", "Unassigned"]
                for v in rd(s)["AI Flags"].dropna().astype(str) for f in v.split(" / ") if f != "UNVERIFIED"})
lines += ["", "AI flags used by trainers: " + ", ".join(flags)]
put(ws, 1, 1, "\n".join(lines), S("AI Changes", "A1"))

# ================================================================ Move Changes
ws = wb.create_sheet("Move Changes")
copy_widths(ws, "Move Changes")
put(ws, 1, 2, "Move Changes                  ", S("Move Changes", "B1"))
ws.row_dimensions[1].height = TPL["Move Changes"].row_dimensions[1].height
FIELDS = [("Power", " bp"), ("Acc", " acc"), ("PP", " PP"), ("Type", " type"), ("Category", ""),
          ("Priority", " priority"), ("Target", "")]
r = 2
for _, m in moves[moves["Changed?"].notna()].iterrows():
    diffs = []
    for f, unit in FIELDS:
        o, n = num(m[f"Orig {f}"]), num(m[f"New {f}"])
        if not blank(o) and o != n:
            diffs.append(f"{o}{unit} -> {n}{unit}")
    new_sec = ", ".join(str(x) for x in (m["Secondary Effects"], m["Secondary Chance"]) if not blank(x))
    mech = (m["Orig Effect"] != m["New Effect"]
            or str(m["Orig Secondary"] if not blank(m["Orig Secondary"]) else "") != new_sec
            or not blank(m["Recoil %"]))
    if not diffs and not mech:
        continue
    head = f"{m['Move']} ({m['Description']})" if mech and not blank(m["Description"]) else f"{m['Move']}"
    c = put(ws, r, 2, head + (": " + ", ".join(diffs) if diffs else ""), S("Move Changes", "B2"))
    put(ws, r, 1, None, None, fill="EFEFEF" if r % 2 == 0 else "B7B7B7")
    if r % 2 == 1:
        c.fill = PatternFill("solid", fgColor="EBEFF1")
    r += 1

# ================================================================ Encounters (PK horizontal grid)
wild = rd("Wild Encounters")
wild["Map"] = wild["Map"].fillna("MAP_NO_MAP_ASSIGNED")
for mp, sp in plan.ENCOUNTER_SPLIT.items():
    wild.loc[wild["Map"] == mp, "Split"] = sp
CUSTOM_LAND = {m.group(1): [int(v) for v in m.group(2).split(",")]
               for m in re.finditer(r"\{\s*(MAP_\w+),\s*\{([\d,\s]+)\}\s*\}",
                                    X.read_current("src/data/wild_encounters_custom_rates.h") or "")}
# (section, template header row, template body row, slots, % per slot)
SECTIONS = [
    ("Grass", 3, 4, [("Land", s) for s in range(12)], [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1]),
    ("Surf", 20, 21, [("Water", s) for s in range(5)], [60, 30, 5, 4, 1]),
    ("Old Rod", 26, 27, [("Fishing", s) for s in range(2)], [70, 30]),
    ("Good Rod", 32, 33, [("Fishing", s) for s in range(2, 5)], [60, 20, 20]),
    ("Super Rod", 38, 39, [("Fishing", s) for s in range(5, 10)], [40, 40, 15, 4, 1]),
    ("Rock Smash", 26, 27, [("Rock Smash", s) for s in range(5)], [60, 30, 5, 4, 1]),
]
# CF colours PK uses to shade every other location column (header, body), per section.
SECTION_CF = {"Grass": ("00FF00", "3A4139"), "Surf": ("3C78D8", "2E3A40"), "Old Rod": ("CFE2F3", "5A5E5D"),
              "Good Rod": ("9FC5E8", "475150"), "Super Rod": ("6FA8DC", "3F474A"), "Rock Smash": ("CFE2F3", "5A5E5D")}
slots = {}
seen = set()
map_split, map_order = {}, []
for _, w in wild.iterrows():
    mp = w["Map"]
    if mp == "MAP_NO_MAP_ASSIGNED":
        continue
    key = (mp, w["Method"], int(w["Slot"]))
    if key in seen:          # only the first table for a map is live
        continue
    seen.add(key)
    slots[key] = (w["Species"], int(w["Min Level"]), int(w["Max Level"]))
    if mp not in map_split:
        map_split[mp] = w["Split"]
        map_order.append(mp)
_rank = lambda sp: int(re.search(r"\d+", str(sp)).group()) if re.search(r"\d+", str(sp)) else 99
_first = {mp: i for i, mp in enumerate(map_order)}
map_order.sort(key=lambda mp: (_rank(map_split[mp]), _first[mp]))
present = [sec for sec in SECTIONS if any((mp,) + sl in slots for mp in map_order for sl in sec[3])]

ws = wb.create_sheet("Encounters")
ws.sheet_format.defaultColWidth = TPL["Encounters"].sheet_format.defaultColWidth
ws.freeze_panes = TPL["Encounters"].freeze_panes or "B3"
ws.column_dimensions["A"].width = TPL["Encounters"].column_dimensions["A"].width
put(ws, 1, 1, None, S("Encounters", "A1"))
put(ws, 2, 1, None, S("Encounters", "A2"))
for k, mp in enumerate(map_order):
    c = 2 + 2 * k
    ws.column_dimensions[L(c)].width = 15.75
    ws.column_dimensions[L(c + 1)].width = 6.5
    put(ws, 1, c, map_split[mp], S("Encounters", "B1"))
    put(ws, 1, c + 1, None, S("Encounters", "C1"))
    name = pretty_loc(mp.replace("MAP_", "").title().replace("_", ""))
    cell = put(ws, 2, c, name, S("Encounters", "B2"))
    put(ws, 2, c + 1, None, S("Encounters", "C2"))
    if mp in CUSTOM_LAND:
        cell.comment = Comment("Custom grass rates on this map: " + ", ".join(f"{v}%" for v in CUSTOM_LAND[mp]), "BOFA")
r = 3
last_col = 1 + 2 * len(map_order)
for name, thr, tbr, sec_slots, pcts in present:
    hdr_row = r
    put(ws, r, 1, name, S("Encounters", f"A{thr}"))
    for c in range(2, last_col + 1):
        put(ws, r, c, None, S("Encounters", f"{'B' if c % 2 == 0 else 'C'}{thr}"))
    r += 1
    for (method, slot), pct in zip(sec_slots, pcts):
        put(ws, r, 1, pct / 100, S("Encounters", f"A{tbr}"))
        for k, mp in enumerate(map_order):
            c = 2 + 2 * k
            hit = slots.get((mp, method, slot))
            put(ws, r, c, hit[0] if hit else None, S("Encounters", f"B{tbr}"))
            lv = None if not hit else (str(hit[1]) if hit[1] == hit[2] else f"{hit[1]}-{hit[2]}")
            put(ws, r, c + 1, lv, S("Encounters", f"C{tbr}"))
        r += 1
    hdr_c, body_c = SECTION_CF[name]
    ws.conditional_formatting.add(f"B{hdr_row}:{L(last_col)}{hdr_row}", FormulaRule(
        formula=["ISEVEN(COLUMN())"], fill=PatternFill("solid", fgColor=hdr_c, bgColor=hdr_c)))
    ws.conditional_formatting.add(f"A{hdr_row + 1}:{L(last_col)}{r - 1}", FormulaRule(
        formula=["ISEVEN(COLUMN())"], fill=PatternFill("solid", fgColor=body_c, bgColor=body_c)))
ws.conditional_formatting.add(f"A2:{L(last_col)}2", FormulaRule(
    formula=["LEN(TRIM(A2))>0"], fill=PatternFill("solid", fgColor="FCE8B2", bgColor="FCE8B2")))

# ================================================================ Non-Wild Encounters (Trades | Gifts)
ws = wb.create_sheet("Non-Wild Encounters")
copy_widths(ws, "Non-Wild Encounters", upto=6)
NW = "Non-Wild Encounters"
TRADE_FILLS = ["EA9999", "FFE599", "B4A7D6", "F9CB9C"]
GIFT_FILLS = ["EFEFEF", "F9CB9C", "FFF2CC", "9FC5E8", "EA9999"]
trades = [g for g in plan.GIFT_POKEMON if "trade" in str(g[2]).lower()]
gifts = [g for g in plan.GIFT_POKEMON if g not in trades]
for c, v, st in [(1, "Trades", "A1"), (4, "Gifts", "D1")]:
    put(ws, 1, c, v, S(NW, st))
    put(ws, 1, c + 1, None, S(NW, st))
    ws.merge_cells(start_row=1, start_column=c, end_row=1, end_column=c + 1)
for c, v in [(1, "Pokémon"), (2, "Requirement"), (4, "Gift Name"), (5, "Pokémon")]:
    put(ws, 2, c, v, S(NW, "A2"))
height = max(len(trades), len(gifts))
for i in range(height):
    r = 3 + 2 * i
    ws.row_dimensions[r + 1].height = TPL[NW].row_dimensions[4].height
    if i < len(trades):
        split, loc, how, give, mon, lv, nature, ab, ivs, item, mvs, note = trades[i]
        put(ws, r, 1, loc, S(NW, "A3"))
        put(ws, r, 2, None, S(NW, "A3"))
        ws.merge_cells(start_row=r, start_column=1, end_row=r, end_column=2)
        put(ws, r + 1, 1, "\n".join(str(x) for x in (mon, (f"Lv {lv}" if isinstance(lv, int) else lv) if not blank(lv) else None, nature, ab)
                                    if not blank(x)), S(NW, "A4"), fill=TRADE_FILLS[i % len(TRADE_FILLS)], wrap=True)
        put(ws, r + 1, 2, give, S(NW, "B4"), wrap=True)
    if i < len(gifts):
        split, loc, how, give, mon, lv, nature, ab, ivs, item, mvs, note = gifts[i]
        put(ws, r, 4, loc, S(NW, "A3"))
        put(ws, r, 5, None, S(NW, "A3"))
        ws.merge_cells(start_row=r, start_column=4, end_row=r, end_column=5)
        put(ws, r + 1, 4, f"{how}\nLv {lv}" if isinstance(lv, int) else how, S(NW, "A4"),
            fill=GIFT_FILLS[i % len(GIFT_FILLS)], wrap=True)
        put(ws, r + 1, 5, mon, S(NW, "B4"), wrap=True)
    for rr in (r, r + 1):
        for c in (3, 6):
            put(ws, rr, c, None, S(NW, "C4"))
for c in (3, 6):
    put(ws, 1, c, None, S(NW, "C1"))
    put(ws, 2, c, None, S(NW, "C2"))

# ================================================================ TM Learnsets
ws = wb.create_sheet("TM Learnsets")
setup_sheet(ws, "TM Learnsets")
copy_widths(ws, "TM Learnsets", upto=2)
_tm_text = X.read_current("include/constants/tms_hms.h") or ""
_tm_block = re.search(r"#define FOREACH_TM\(F\)(.*?)(?:\n\n|#define FOREACH_HM)", _tm_text, re.S)
_hm_block = re.search(r"#define FOREACH_HM\(F\)(.*?)(?:\n\n|$)", _tm_text, re.S)
TMS = re.findall(r"F\((\w+)\)", _tm_block.group(1)) if _tm_block else []
HMS = re.findall(r"F\((\w+)\)", _hm_block.group(1)) if _hm_block else []
_teach = {}
for m in re.finditer(r"static const u16 (\w+)\[\]\s*=\s*\{(.*?)\};", X.read_current("src/data/pokemon/teachable_learnsets.h") or "", re.S):
    _teach[m.group(1)] = set(re.findall(r"MOVE_(\w+)", m.group(2)))
tm_cols = [(f"TM{i + 1:02d}", mv) for i, mv in enumerate(TMS)] + [(f"HM{i + 1:02d}", mv) for i, mv in enumerate(HMS)]
heads = ["ID Number", "Name"] + [h for h, _ in tm_cols]
move_names_row = [None, None] + [ALL_MOVE_NAME.get("MOVE_" + mv, mv.replace("_", " ").title()) for _, mv in tm_cols]
rows = [move_names_row, [0, "-----"] + [False] * len(tm_cols)]
for _, s in stats.iterrows():
    const = s["Form/Const"]
    tl = _teach.get(PERSONAL.get(const, {}).get("teachable") or "", set())
    rows.append([num(s["Nat Dex #"]), form_label(s["Species"], const).upper()] + [mv in tl for _, mv in tm_cols])


def tm_hook(cell, i, c, v):
    if i == 0 and c > 2:
        f, fl, b, a, nf = S("TM Learnsets", "C2")
        cell.font = copy(f)
        cell.fill = PatternFill(fill_type=None)


end = table(ws, "TM Learnsets", heads, rows, tpl_body_row=3, cell_hook=tm_hook, header_cols=lambda c: min(c, 30))
ws.conditional_formatting.add(f"A3:{L(len(heads))}{end}", FormulaRule(
    formula=['NOT(ISERROR(SEARCH("TRUE",A3)))'], fill=PatternFill("solid", fgColor="C4E2D4", bgColor="C4E2D4")))

# ================================================================ Items
LATER_ITEMS = re.compile(
    r"^(STRANGE_BALL|BEAST_BALL|MAX_HONEY|PEWTER_CRUNCHIES|BIG_MALASADA|ABILITY_PATCH|.*_MINT|EXP_CANDY_.*"
    r"|DYNAMAX_CANDY|LURE|SUPER_LURE|MAX_LURE|MAX_MUSHROOMS|BOTTLE_CAP|GOLD_BOTTLE_CAP|FOSSILIZED_.*"
    r"|GALARICA_.*|ARMORITE_ORE|DYNITE_ORE|ICE_STONE|SWEET_APPLE|TART_APPLE|CRACKED_POT|CHIPPED_POT"
    r"|STRAWBERRY_SWEET|LOVE_SWEET|BERRY_SWEET|CLOVER_SWEET|FLOWER_SWEET|STAR_SWEET|RIBBON_SWEET"
    r"|.*_NECTAR|.*_MEMORY|RUSTED_SWORD|RUSTED_SHIELD|.*IUM_Z|ELECTRIC_SEED|PSYCHIC_SEED|MISTY_SEED"
    r"|GRASSY_SEED|ADRENALINE_ORB|TERRAIN_EXTENDER|PROTECTIVE_PADS|THROAT_SPRAY|EJECT_PACK"
    r"|HEAVY_DUTY_BOOTS|BLUNDER_POLICY|ROOM_SERVICE|UTILITY_UMBRELLA|CATCHING_CHARM|EXP_CHARM"
    r"|ROTOM_CATALOG|ZYGARDE_CUBE|N_SOLARIZER|N_LUNARIZER|REINS_OF_UNITY|Z_POWER_RING|DYNAMAX_BAND"
    r"|ABILITY_SHIELD|CLEAR_AMULET|PUNCHING_GLOVE|COVERT_CLOAK|LOADED_DICE|AUSPICIOUS_ARMOR"
    r"|BOOSTER_ENERGY|BIG_BAMBOO_SHOOT|GIMMIGHOUL_COIN|LEADERS_CREST|MALICIOUS_ARMOR|MIRROR_HERB"
    r"|SCROLL_OF_.*|TERA_ORB|TINY_BAMBOO_SHOOT|.*_TERA_SHARD|ADAMANT_CRYSTAL|GRISEOUS_CORE"
    r"|LUSTROUS_GLOBE|BLACK_AUGURITE|LINKING_CORD|PEAT_BLOCK|BERSERK_GENE|FAIRY_FEATHER|SYRUPY_APPLE"
    r"|UNREMARKABLE_TEACUP|MASTERPIECE_TEACUP|.*_MASK|.*_MOCHI|GLIMMERING_CHARM|METAL_ALLOY"
    r"|JUBILIFE_MUFFIN|REMEDY|FINE_REMEDY|SUPERB_REMEDY|AUX_.*|CHOICE_DUMPLING|SWAP_SNACK"
    r"|TWICE_SPICED_RADISH|POKESHI_DOLL|TM\d+|NONE)$")
POCKETS = {"POCKET_ITEMS": "Items", "POCKET_POKE_BALLS": "Pokeballs", "POCKET_TM_HM": "TMs & HMs",
           "POCKET_BERRIES": "Berries", "POCKET_KEY_ITEMS": "Key Items"}
GEN_LATEST = 9


def eval_config(expr):
    expr = expr.strip()
    if "?" not in expr:
        return num(expr.strip("() "))
    cond, rest = expr.split("?", 1)
    a, b = rest.split(":", 1)
    cond = re.sub(r"\bI_\w+\b", str(GEN_LATEST), cond)
    cond = re.sub(r"\bGEN_LATEST\b", str(GEN_LATEST), cond)
    cond = re.sub(r"\bGEN_(\d+)\b", r"\1", cond).replace("&&", " and ").replace("||", " or ")
    try:
        ok = eval(cond, {"__builtins__": {}})
    except Exception:
        ok = True
    return eval_config(a) if ok else eval_config(b)


item_ids = {}
for m in re.finditer(r"#define (ITEM_[A-Z0-9_]+)\s+(\d+)\b", X.read_current("include/constants/items.h") or ""):
    item_ids[m.group(1)] = int(m.group(2))
items = []
for m in re.finditer(r"^    \[ITEM_([A-Z0-9_]+)\] =\s*\{(.*?)^    \},", X.read_current("src/data/items.h") or "", re.M | re.S):
    const, body = m.group(1), m.group(2)
    if LATER_ITEMS.match(const):
        continue
    name = re.search(r'\.name = (?:_|ITEM_NAME)\("(.*?)"\)', body)
    if not name:
        continue
    price = re.search(r"\.price = (.*?),\n", body)
    pocket = re.search(r"\.pocket = (\w+)", body)
    fling = re.search(r"\.flingPower = (\d+)", body)
    param = re.search(r"\.holdEffectParam = (\d+)", body)
    hold = re.search(r"\.holdEffect = HOLD_EFFECT_(\w+)", body)
    desc = re.search(r"\.description = COMPOUND_STRING\((.*?)\),\n", body, re.S)
    desc = " ".join(re.findall(r'"(.*?)"', desc.group(1))).replace("\\n", " ").replace("  ", " ") if desc else ""
    items.append({"id": item_ids.get("ITEM_" + const), "name": name.group(1),
                  "pocket": POCKETS.get(pocket.group(1) if pocket else "", ""),
                  "price": eval_config(price.group(1)) if price else 0,
                  "hold": hold.group(1).replace("_", " ").title() if hold else "None",
                  "param": int(param.group(1)) if param else 0,
                  "fling": int(fling.group(1)) if fling else 0, "desc": desc})
items.sort(key=lambda it: (it["id"] is None, it["id"] or 0))

# ---- shared with Item Locations: where each item is found
SPLIT_RANK = {**{f"Split {i}": i for i in range(1, 9)}, "Elite Four & Champion": 9, "Postgame": 10, "Unassigned": 11}
METHOD_RANK = {"Item Ball": 0, "Hidden": 1, "Mart": 3, "Purchased": 3}


def clean_method(m):
    return "Mart" if str(m).startswith("Purchased") else str(m).replace(" (visible)", "")


def split_fixups(df):
    if "Coords" in df.columns:
        ys = df["Coords"].astype(str).str.extract(r"\(\s*\d+,\s*(\d+)\)")[0].astype(float)
        south = (df["Map"] == "Route104") & (ys >= 41)
        df.loc[south, "Split"] = "Split 1"
        xs = df["Coords"].astype(str).str.extract(r"\(\s*(\d+),")[0].astype(float)
        df = df.assign(Note=df["Note"] if "Note" in df.columns else "")
        cut = (df["Map"] == "PetalburgWoods") & (((xs == 35) & (ys == 20)) | ((xs == 42) & (ys == 20)) | ((xs == 45) & (ys == 7)))
        df.loc[cut, "Note"] = "Behind Cut trees - not reachable in Split 2"
        later_ = ((df["Map"] == "Route116") & (xs >= 60)) | ((df["Map"] == "RusturfTunnel") & (ys >= 10))
        df.loc[later_, "Note"] = "Past Rusturf Tunnel - not reachable in Split 2"
        surf = (df["Map"] == "Route103") & (xs >= 30)
        df.loc[surf, "Note"] = "Across the water - needs Surf"
    if "Item" in df.columns and "Method" in df.columns:
        late = df["Method"].astype(str).str.startswith("Purchased") & df["Item"].isin(["Great Ball", "Timer Ball"])
        df = df.assign(Note=df.get("Note", ""))
        df.loc[late, "Note"] = "Only sold after Badge 2"
    return df


def chrono_sort(df):
    def map_rank(split, mp):
        order = plan.CHRONO_MAPS.get(split, [])
        mp = str(mp)
        if split in ("Split 2",) and mp.startswith("RustboroCity_Gym"):
            return 90
        hits = [(len(prefix), i) for i, prefix in enumerate(order) if mp.startswith(prefix)]
        if hits:
            return max(hits)[1]
        return 100 + loc_key(mp)[1]
    keys = [(SPLIT_RANK.get(str(r["Split"]), 12), map_rank(str(r["Split"]), r["Map"]),
             METHOD_RANK.get(str(r["Method"]).split(" (")[0], 2), str(r.get("Item", r.get("TM/HM", ""))))
            for _, r in df.iterrows()]
    df = df.assign(_k=keys).sort_values("_k", kind="stable").drop(columns="_k")
    return df.reset_index(drop=True)


def planned_item_locs():
    df = split_fixups(rd("Item Locations"))
    for item, mp in plan.REMOVED_ITEMS:
        df = df[~((df["Item"] == item) & (df["Map"] == mp))]
    add = pd.DataFrame([{"Item": it, "Method": me, "Map": mp, "Split": sp, "Note": note}
                        for it, me, mp, sp, note in plan.NEW_ITEMS])
    return chrono_sort(pd.concat([add, df], ignore_index=True))


def planned_tm_locs():
    df = split_fixups(rd("TM & HM Locations").assign(Note=""))
    add = pd.DataFrame([{"TM/HM": t, "Move Taught": mv, "Method": how, "Map": mp, "Split": sp, "Note": note}
                        for t, mv, how, mp, sp, note in (
        ("HM06", "Rock Smash", "NPC gift (end of forest)", "ViridianForest", "Split 1", "Shares its flag with the Mauville gift"),
        ("TM17", "Protect", "Gym reward (Norman), x1", "PetalburgCity_Gym", "Split 1", "Only single-copy TM"),
        ("TM09", "Bullet Seed", "NPC gift (boy), x2", "Route104", "Split 1", "North end of Route 104 South"),
        ("HM01", "Cut", "NPC gift (the Cutter, in his house)", "RustboroCity_CuttersHouse", "Split 2", "Usable with Badge 1"),
        ("TM68", "Wing Attack", "NPC gift (Trainer School student), x2", "RustboroCity_PokemonSchool", "Split 2", "New BOFA TM"),
        ("TM39", "Rock Tomb", "Gym reward (Roxanne), x2", "RustboroCity_Gym", "Split 2", ""))])
    return chrono_sort(pd.concat([add, df], ignore_index=True))


locs = planned_item_locs()
found = {}
for _, l in locs.iterrows():
    if blank(l["Item"]):
        continue
    key = "HM06" if str(l["Item"]) == "HM Rock Smash" else str(l["Item"])
    found.setdefault(key, []).append(f"{pretty_loc(l['Map'])} ({l['Split']}, {clean_method(l['Method'])})")

ws = wb.create_sheet("Items")
setup_sheet(ws, "Items")
copy_widths(ws, "Items", upto=8)
I_HEAD = ["ID Number", "Name", "Price", "Battle Script", "Power", "Fling Power", "Field Bag", "Description", "Where to Find"]
_ITEM_TPL_COL = {1: 1, 2: 2, 3: 3, 4: 4, 5: 5, 6: 8, 7: 13, 8: 4, 9: 4}
rows = [[0, "None", 0, "None", 0, 0, "Items", None, None]]
rows += [[it["id"], it["name"], it["price"], it["hold"], it["param"], it["fling"], it["pocket"], it["desc"],
          "; ".join(found.get(it["name"], [])) or None] for it in items if it["id"]]
table(ws, "Items", I_HEAD, rows, header_cols=lambda c: _ITEM_TPL_COL[c])
ws.column_dimensions["D"].width = 18
ws.column_dimensions["H"].width = 70
ws.column_dimensions["I"].width = 80

# ================================================================ Item Changes
ws = wb.create_sheet("Item Changes")
copy_widths(ws, "Item Changes")
chg = rd("Change Log")
item_rows = chg[chg["Area"].astype(str).str.contains("Item", case=False, na=False)]
text = "\n".join(f"-{r_['Subject']}: {r_['Previous Value']} -> {r_['New Value']}" for _, r_ in item_rows.iterrows())
put(ws, 1, 1, text or None, S("Item Changes", "A1"), wrap=True)
ws.row_dimensions[1].height = TPL["Item Changes"].row_dimensions[1].height

# ================================================================ Trainer split sheets (PK battle cards)
split_sheets = ["Split 1", "Split 2", "Split 3", "Split 4", "Split 5", "Split 6", "Split 7",
                "Split 8", "Elite Four & Champion", "Postgame", "Unassigned", "Boss Battles"]
SPLIT_TITLE = {"Split 1": "Norman Split", "Split 2": "Roxanne Split", "Split 3": "Brawly Split",
               "Split 4": "Wattson Split", "Split 5": "Flannery Split", "Split 6": "Winona Split",
               "Split 7": "Tate & Liza Split", "Split 8": "Juan Split", "Elite Four & Champion": "Elite Four Split",
               "Postgame": "Postgame Split", "Unassigned": "Unassigned Trainers", "Boss Battles": "Boss Battles"}
SPLIT_TAB = {"Split 1": "D9D9D9", "Split 2": "964B00", "Split 3": "CC0000", "Split 4": "FFFF00",
             "Split 5": "FF6D01", "Split 6": "96DADF", "Split 7": "C375F7", "Split 8": "4DD0E1",
             "Elite Four & Champion": "FF9900", "Postgame": "B600B6", "Unassigned": "666666", "Boss Battles": "38761D"}


def load_trainers(sheet):
    df = rd(sheet)
    trainers, cur = [], None
    for _, row in df.iterrows():
        if not blank(row["Trainer"]):
            cur = {k: row[k] for k in ["Trainer", "Class", "Trainer ID", "Location", "Split",
                                       "Mandatory?", "Format", "AI Flags", "Trainer Items"]}
            cur["mons"] = []
            trainers.append(cur)
        cur["mons"].append(row)
    return trainers


_REMATCH_TIER = {}
for _m in re.finditer(r"REMATCH\(([^)]*)\)", X.read_current("src/battle_setup.c") or ""):
    _ids = [x.strip() for x in _m.group(1).split(",")][:-1]
    for _k, _tid in enumerate(_ids[1:], 1):
        if _tid != _ids[0]:
            _REMATCH_TIER.setdefault(_tid, _k)


# Story fights started by a cutscene (no sight range), so the map data reads them as optional.
STORY_FIGHTS = {"TRAINER_MATT_MUSEUM", "TRAINER_GRUNT_MT_CHIMNEY_2", "TRAINER_GRUNT_MT_CHIMNEY_3",
                "TRAINER_TABITHA_MT_CHIMNEY", "TRAINER_MAXIE_MT_CHIMNEY"}

def trainer_title(t):
    name = str(t["Trainer"]).title()
    cls = "" if blank(t["Class"]) else str(t["Class"])
    title = f"{cls} {name}".strip()
    tid = str(t["Trainer ID"])
    if tid in _REMATCH_TIER:
        title += f" (Rematch {_REMATCH_TIER[tid]})"
    fmt = str(t["Format"])
    if fmt == "Double":
        title += " (Double)"
    elif fmt.startswith("Tag"):
        title += " (Tag)"
    if t.get("Weather"):
        title += " - " + str(t["Weather"]).replace("Map weather: ", "")
    if str(t["Mandatory?"]).startswith("Opt-in") and tid not in STORY_FIGHTS:
        title += " (Optional)"
    return title


# AI flag key: one coloured symbol per flag in row 2 (PK shows an icon there), its name in row 3.
FLAG_ICONS = [("★", "F1C232"), ("◆", "E06666"), ("●", "6D9EEB"), ("▲", "93C47D"), ("■", "C27BA0"), ("✚", "F6B26B"),
              ("♠", "B4A7D6"), ("♣", "76A5AF"), ("♥", "EA9999"), ("✦", "FFE599"), ("⬟", "A4C2F4"), ("☀", "FF9900")]
ALL_FLAGS = []
for _s in split_sheets:
    for v in rd(_s)["AI Flags"].dropna().astype(str):
        for f in v.split(" / "):
            if f not in ALL_FLAGS and f != "UNVERIFIED":
                ALL_FLAGS.append(f)
ALL_FLAGS = ALL_FLAGS[:12]
FLAG_COL = {f: 6 + i for i, f in enumerate(ALL_FLAGS)}

T = "Split"            # template sheet
CARD0, CARD_ROWS = 7, 10   # template card rows 7..16


def card_style(dr, col):
    return S(T, f"{L(col)}{CARD0 + dr}")


def mon_col_style(dr, slot, side, has_mon):
    """Style for a Pokémon column: the template's first slot (E/F) when filled, M/N when empty."""
    col = (5 if has_mon else 13) + side
    return card_style(dr, col)


def write_split(key, trainers):
    title = SPLIT_TITLE[key]
    ws = wb.create_sheet(title[:31])
    ws.sheet_properties.tabColor = SPLIT_TAB[key]
    setup_sheet(ws, T)
    for letter, dim in TPL[T].column_dimensions.items():
        if dim.width:
            ws.column_dimensions[letter].width = dim.width
    # ---- header rows 1-3
    for r in range(1, 4):
        if TPL[T].row_dimensions[r].height:
            ws.row_dimensions[r].height = TPL[T].row_dimensions[r].height
        for c in range(1, 19):
            put(ws, r, c, None, S(T, f"{L(c)}{r}"))
    for m in TPL[T].merged_cells.ranges:
        if m.max_row <= 3:
            ws.merge_cells(str(m))
    hdr_h = int(sum((TPL[T].row_dimensions[k].height or 15.75) for k in (1, 2, 3)) * 4 / 3)
    if not embed(ws, species_sprite_path("Rayquaza"), 1, 1, min(128, hdr_h), col_px(ws, "ABCD"), hdr_h):
        ws["A1"] = '=IFERROR(_xlfn.IMAGE("https://play.pokemonshowdown.com/sprites/gen3/rayquaza.png","Rayquaza",3,140,140),"")'
    ws["E1"] = f"  BOFA - {title.upper()}"
    ws["E2"] = "AI Flag Key:"
    for f, col in FLAG_COL.items():
        sym, colr = FLAG_ICONS[col - 6]
        put(ws, 2, col, sym, color=colr)
        ws.cell(3, col).value = f.replace(" Trainer", "")
    # ---- trainers
    r = 5
    last_loc = None
    for t in trainers:
        loc = pretty_loc(t["Location"]) + (f"   ({t['Split']})" if key == "Boss Battles" else "")
        if loc != last_loc:
            for c in range(1, 19):
                put(ws, r, c, None, S(T, f"{L(c)}5"))
            ws.row_dimensions[r].height = TPL[T].row_dimensions[5].height
            ws.merge_cells(start_row=r, start_column=5, end_row=r, end_column=17)
            ws.cell(r, 5).value = loc
            r += 2
            last_loc = loc
        mons = t["mons"][:6]
        for dr in range(CARD_ROWS):
            h = TPL[T].row_dimensions[CARD0 + dr].height
            if h:
                ws.row_dimensions[r + dr].height = h
            for c in range(1, 19):
                if 5 <= c <= 16:
                    slot, side = (c - 5) // 2, (c - 5) % 2
                    st = mon_col_style(dr, slot, side, slot < len(mons))
                else:
                    st = card_style(dr, c)
                put(ws, r + dr, c, None, st)
        # merges (same shape as the PK card)
        ws.merge_cells(start_row=r, start_column=2, end_row=r + 1, end_column=4)
        ws.merge_cells(start_row=r, start_column=5, end_row=r, end_column=17)
        ws.merge_cells(start_row=r + 2, start_column=2, end_row=r + 2, end_column=4)
        ws.merge_cells(start_row=r + 4, start_column=2, end_row=r + 4, end_column=4)
        for slot in range(6):
            c = 5 + slot * 2
            for dr in (1, 2, 4, 5, 6, 7, 8):
                ws.merge_cells(start_row=r + dr, start_column=c, end_row=r + dr, end_column=c + 1)
        tid = str(t["Trainer ID"])
        card_h = int(((TPL[T].row_dimensions[CARD0].height or 18.75) + (TPL[T].row_dimensions[CARD0 + 1].height or 69)) * 4 / 3)
        mon_h = int((TPL[T].row_dimensions[CARD0 + 1].height or 69) * 4 / 3)
        if not embed(ws, TRAINER_PIC_FILE.get(tid), r, 2, min(96, card_h - 4), col_px(ws, "BCD"), card_h):
            pic = TRAINER_PIC.get(tid)
            if pic:
                ws.cell(r, 2).value = f'=IFERROR(_xlfn.IMAGE("{pic}","{t["Class"]}"),"")'
        name_cell = ws.cell(r, 5)
        name_cell.value = trainer_title(t)
        if t.get("Note"):
            name_cell.comment = Comment(str(t["Note"]), "BOFA")
        for lbl_r, lbl in ((2, "Pokémon"), (3, "Nature/Abillity"), (4, "Item"), (5, "Moves")):
            ws.cell(r + lbl_r, 17).value = lbl
        ws.cell(r + 4, 2).value = "AI Flags:"
        tflags = [f for f in str(t["AI Flags"]).split(" / ") if f in FLAG_COL]
        for k, f in enumerate(tflags[:12]):
            cell = ws.cell(r + 5 + k // 3, 2 + k % 3)
            put(ws, cell.row, cell.column, None, card_style(5, 2))
            cell.value = f"={L(FLAG_COL[f])}$2"
            cell.font = font_with(cell.font, color=FLAG_ICONS[FLAG_COL[f] - 6][1])
        for slot, m in enumerate(mons):
            c = 5 + slot * 2
            sp = str(m["Species"])
            if sp.startswith("SPECIES_"):     # form constants written into trainers.party, e.g. SPECIES_ROTOM_WASH
                sp = {"SPECIES_MR_MIME": "Mr. Mime", "SPECIES_MIME_JR": "Mime Jr."}.get(
                    sp, "-".join(w.title() for w in sp[8:].split("_")))
            lv = num(m["Level"])
            if not embed(ws, species_sprite_path(sp), r + 1, c, min(88, mon_h - 2),
                         col_px(ws, L(c) + L(c + 1)), mon_h):
                ws.cell(r + 1, c).value = sprite_formula(sp)
            ws.cell(r + 2, c).value = f"Lv {lv} {sp}"
            nat = str(m["Nature"])
            nat = "Hardy" if blank(m["Nature"]) or "default" in nat else nat
            ab = str(m["Ability"])
            ab = default_ability(sp) if blank(m["Ability"]) or "default" in ab else ab
            ws.cell(r + 3, c).value = nat
            ws.cell(r + 3, c + 1).value = ab
            ws.cell(r + 4, c).value = "(None)" if blank(m["Held Item"]) else str(m["Held Item"])
            mv_list = [m[f"Move {k}"] for k in range(1, 5) if not blank(m[f"Move {k}"])]
            if not mv_list:
                mv_list = default_moves(sp, int(lv) if isinstance(lv, (int, float)) else 100)
            for k in range(4):
                cell = ws.cell(r + 5 + k, c)
                if k < len(mv_list):
                    cell.value = mv_list[k]
                    fill = COLORS["move_type_fill"].get(move_type.get(mkey(mv_list[k]), "Normal"), "EFEFEF")
                    for cc in (c, c + 1):
                        ws.cell(r + 5 + k, cc).fill = PatternFill("solid", fgColor=fill)
                else:
                    cell.value = ""
                    for cc in (c, c + 1):
                        put(ws, r + 5 + k, cc, None, card_style(8, 5 + (cc - c)))
                        ws.cell(r + 5 + k, cc).fill = PatternFill("solid", fgColor="FFF2CC")
        r += CARD_ROWS
    return ws


loaded = {s: load_trainers(s) for s in split_sheets}
by_id = {}
for s in split_sheets:
    if s != "Boss Battles":
        for t in loaded[s]:
            by_id.setdefault(str(t["Trainer ID"]), t)


def plan_mon(m):
    row = {"Species": m["species"], "Level": m["level"], "Ability": m["ability"] or "(default slot 1)",
           "Nature": m["nature"] or "(Hardy default)", "Held Item": m["item"]}
    for k in range(4):
        row[f"Move {k + 1}"] = m["moves"][k] if k < len(m["moves"]) else None
    return row


def plan_trainer(p):
    if "from_id" in p:
        src = by_id[p["from_id"]]
        t = dict(src)
        mons = [dict(m) for m in src["mons"]]
        for m, lv in zip(mons, p.get("levels", [])):
            m["Level"] = lv
        t["mons"] = mons
    else:
        t = {"Trainer": p["name"], "Class": p["cls"], "Trainer ID": p["id"], "Format": "Single",
             "AI Flags": "Smart Trainer", "Trainer Items": None, "mons": [plan_mon(m) for m in p["mons"]]}
    t.update({"Location": p["loc"], "Split": "Split 1", "Order": p["order"], "Note": p.get("note")})
    t["Mandatory?"] = {"REQUIRED": "REQUIRED", "Opt-in": "Opt-in"}.get(p["status"], t.get("Mandatory?", p["status"]))
    return t


split1 = [plan_trainer(p) for p in plan.SPLIT1_TRAINERS]
moved_ids = {p["from_id"] for p in plan.SPLIT1_TRAINERS if "from_id" in p} | set(plan.REMOVED_FROM_MAP)
route103 = []
for t in loaded["Split 1"]:
    if str(t["Trainer ID"]) in plan.ROUTE_103_IDS:
        t = dict(t)
        t["Split"] = "Unassigned"
        t["Note"] = "Moved out of Split 1 (Route 103, across the water). Assign to a later split."
        route103.append(t)
loaded["Split 1"] = split1
for s in split_sheets:
    if s not in ("Split 1", "Boss Battles"):
        loaded[s] = [t for t in loaded[s] if str(t["Trainer ID"]) not in moved_ids]
loaded["Unassigned"] = route103 + loaded["Unassigned"]
for t in loaded["Split 2"]:
    if str(t["Trainer ID"]) in plan.SPLIT2_ORDER:
        t["Note"] = plan.SPLIT2_NOTES.get(str(t["Trainer ID"]))
loaded["Split 2"] = sorted(loaded["Split 2"], key=lambda t: (plan.SPLIT2_ORDER.get(str(t["Trainer ID"]), 99),
                                                            loc_key(t["Location"]), str(t["Trainer ID"])))


def map_battle_weather(folder):
    try:
        w = json.load(open(os.path.join(DECOMP, "data", "maps", folder, "map.json"), encoding="utf-8")).get("weather", "")
    except OSError:
        return None
    if "FOG" in w:
        return None
    if "RAIN" in w or "THUNDER" in w:
        return "Map weather: Rain"
    if "DROUGHT" in w:
        return "Map weather: Harsh sunlight"
    if "SANDSTORM" in w:
        return "Map weather: Sandstorm"
    if "SNOW" in w:
        return "Map weather: Snow"
    return None


placed = set()
for sname, order in plan.FIGHT_ORDER.items():
    out = []
    for i, (tid, folder, status, fmt, note) in enumerate(order):
        src = by_id.get(tid)
        if src is None:
            print("FIGHT_ORDER: no data for", tid)
            continue
        t = dict(src)
        t.update({"Location": folder, "Split": sname, "Order": i, "Note": note, "Format": fmt,
                  "Mandatory?": status, "Weather": map_battle_weather(folder), "Trainer Items": None})
        out.append(t)
        placed.add(tid)
    loaded[sname] = out
for sname in split_sheets:
    if sname not in plan.FIGHT_ORDER and sname != "Boss Battles":
        loaded[sname] = [t for t in loaded[sname]
                         if str(t["Trainer ID"]) not in placed and str(t["Trainer ID"]) not in plan.REMOVED_FROM_MAP]
for sname in split_sheets:
    if sname in plan.FIGHT_ORDER:
        continue
    if sname == "Boss Battles":
        loaded[sname] = sorted(loaded[sname], key=lambda t: (int(re.sub(r"\D", "", str(t["Split"])) or 99)
                                                             if str(t["Split"]).startswith("Split") else 98,
                                                             loc_key(t["Location"]), str(t["Trainer ID"])))
    elif sname != "Split 2":
        loaded[sname] = sorted(loaded[sname], key=lambda t: (loc_key(t["Location"]),
                                                             "Leader" in str(t["Class"]) or "Champion" in str(t["Class"]),
                                                             str(t["Trainer ID"])))
def merge_rival_variants(trainers):
    """The game keeps one rival fight per gender x starter; BOFA gives them all one team. Show one card."""
    out, seen = [], {}
    for t in trainers:
        if str(t.get("Class")) != "Rival" or "WALLY" in str(t.get("Trainer ID")):
            out.append(t)
            continue
        key = tuple((str(m["Species"]), str(m["Level"]), str(m.get("Held Item"))) for m in t["mons"])
        if key in seen:
            continue
        t = dict(t)
        t["Trainer"] = "Brendan / May"
        note = "Same team for Brendan or May, whichever starter you picked."
        t["Note"] = f"{t['Note']} {note}" if t.get("Note") and str(t["Note"]) != "nan" else note
        seen[key] = t
        out.append(t)
    return out


for s in split_sheets:
    write_split(s, merge_rival_variants(loaded[s]))

# ================================================================ BOFA-only tabs (PK table look: Items style)
def plain_sheet(title, df, widths=None):
    ws = wb.create_sheet(title)
    ws.sheet_format.defaultColWidth = TPL["Items"].sheet_format.defaultColWidth
    ws.freeze_panes = "B2"
    df = df[[c for c in df.columns if not str(c).startswith("Unnamed")]]
    rows_ = [[None if blank(v) else num(v) for v in row] for row in df.itertuples(index=False)]
    table(ws, "Items", list(df.columns), rows_, header_cols=lambda c: 2 if c == 2 else 1)
    for i, c in enumerate(df.columns, 1):
        w = widths[i - 1] if widths else max(12.63, min(60, max([len(str(v)) for v in df[c].head(300)] + [len(str(c))]) + 2))
        ws.column_dimensions[L(i)].width = w
    ws.auto_filter.ref = f"A1:{L(len(df.columns))}{len(df) + 1}"
    return ws


# ---- Item Locations: PK checklist format (Item | Location | Requirements | Obtained?)
def ball_quantities():
    q = {}
    for f in glob.glob(os.path.join(DECOMP, "data", "maps", "*", "map.json")):
        mp = os.path.basename(os.path.dirname(f))
        try:
            j = json.load(open(f, encoding="utf-8"))
        except Exception:
            continue
        for o in j.get("object_events", []):
            if o.get("script") == "Common_EventScript_FindItem":
                q[(mp, o["x"], o["y"])] = max(1, int(o.get("movement_range_x") or 1))
    return q


def requirement_from_note(note):
    note = "" if pd.isna(note) else str(note)
    low = note.lower()
    if "surf" in low:
        return "Surf"
    if "cut tree" in low:
        return "Cut"
    if "rusturf tunnel" in low:
        return "After Rusturf Tunnel"
    if "badge" in low:
        return note.replace("Only sold after ", "")
    return ""


def location_text(method, coords, note):
    method = str(method)
    coords = "" if pd.isna(coords) or str(coords) in ("-", "nan") else str(coords)
    note = "" if pd.isna(note) else str(note)
    if method.startswith("Item Ball"):
        text = f"Item ball at {coords}" if coords else "Item ball"
    elif method.startswith("Hidden"):
        text = f"At {coords} (hidden)" if coords else "(hidden)"
    elif method.startswith("NPC gift"):
        text = "From " + method[len("NPC gift"):].strip(" ()")
    elif method.startswith("Gym reward"):
        text = "From " + method[len("Gym reward"):].strip(" ()")
    elif method.startswith("NPC choice"):
        text = "NPC choice " + method[len("NPC choice"):].strip()
    elif method.startswith("Berry"):
        text = f"Berry tree at {coords}" if coords else "Berry tree"
    else:
        text = method + (f" at {coords}" if coords else "")
    if note and not requirement_from_note(note) and note not in text and "flag" not in note.lower():
        text += f" ({note})"
    return text


_TM_ORDER = TMS + HMS
_HM_START = len(TMS)


def tm_name(name):
    m = re.match(r"^(TM|HM)(\d*)\s+(?!-)(.+?)(\s+x\d+)?$", name)
    if not m:
        return name
    kind, n, move, qty = m.group(1), m.group(2), m.group(3), m.group(4) or ""
    key = re.sub(r"[^A-Z0-9]+", "_", move.upper()).strip("_")
    if not n and key in _TM_ORDER:
        i = _TM_ORDER.index(key)
        n = f"{i + 1:02d}" if i < _HM_START else f"{i - _HM_START + 1:02d}"
        kind = "TM" if i < _HM_START else "HM"
    return f"{kind}{n} - {move}{qty}"


il = planned_item_locs()
il = il[il["Item"].astype(str) != "0"]
tms = planned_tm_locs()
tms = tms[~tms["Method"].astype(str).str.startswith(("NPC gift", "Gym reward"))]
tms = tms.assign(Item=tms["TM/HM"].astype(str) + " - " + tms["Move Taught"].astype(str))[["Item", "Method", "Map", "Split", "Note", "Coords"]]
allrows = chrono_sort(pd.concat([il, tms], ignore_index=True))
qty = ball_quantities()
irows, marts = [], {}
cur_split = cur_area = None
for _, r_ in allrows.iterrows():
    split, mp = str(r_["Split"]), r_["Map"]
    area = pretty_loc(str(mp)).split(" - ")[0]
    if split != cur_split:
        irows.append(("split", split))
        cur_split, cur_area = split, None
    if area != cur_area:
        irows.append(("area", area))
        cur_area = area
    method = str(r_["Method"])
    if method.startswith(("Mart", "Purchased")):
        key = (split, area, pretty_loc(str(mp)))
        if key not in marts:
            marts[key] = []
            irows.append(("mart", key))
        marts[key].append(str(r_["Item"]) + (" (after Badge 2)" if "Badge 2" in str(r_.get("Note", "")) else ""))
        continue
    name = tm_name(str(r_["Item"]))
    m = re.match(r"\((\d+),\s*(\d+)\)", str(r_.get("Coords", "")))
    if m and method.startswith("Item Ball"):
        n = qty.get((str(mp), int(m.group(1)), int(m.group(2))), 1)
        if n > 1 and not re.search(r"x\d+$", name):
            name += f" x{n}"
    irows.append(("item", [name, location_text(method, r_.get("Coords"), r_.get("Note")), requirement_from_note(r_.get("Note")), "☐"]))

ws = wb.create_sheet("Item Locations")
ws.freeze_panes = "A2"
for c, (h, w) in enumerate([("Item", 30), ("Location", 62), ("Requirements", 24), ("Obtained?", 11)], 1):
    cell = put(ws, 1, c, h, S("Items", "B1"))
    cell.fill = PatternFill("solid", fgColor="5B95F9")
    ws.column_dimensions[L(c)].width = w
rr = 2
for kind, v in irows:
    if kind in ("split", "area"):
        for c in range(1, 5):
            put(ws, rr, c, v if c == 1 else None, S("Items", "B2"), fill="C9DAF8" if kind == "split" else "E8F0FE",
                bold=(kind == "split"), halign="left")
    elif kind == "mart":
        split, area, where = v
        put(ws, rr, 1, "Mart stock", S("Items", "A2"))
        put(ws, rr, 2, f"{where}: " + ", ".join(marts[v]), S("Items", "A2"))
    else:
        for c, val in enumerate(v, 1):
            put(ws, rr, c, val, S("Items", "A2"), halign="center" if c == 4 else None)
    rr += 1

# ---- Gift Pokemon (BOFA detail list behind Non-Wild Encounters)
gift_df = pd.DataFrame([g for g in plan.GIFT_POKEMON], columns=["Split", "Location", "How you get it", "You give",
                                                                 "Pokemon", "Lv", "Nature", "Ability", "IVs",
                                                                 "Held Item", "Moves", "Notes"])
gift_df = gift_df[["Split", "Location", "Pokemon", "How you get it", "You give", "Lv", "Nature", "Ability", "IVs",
                   "Held Item", "Moves", "Notes"]]
plain_sheet("Gift Pokemon", gift_df)

tm_df = planned_tm_locs()
tm_df = tm_df[[c for c in tm_df.columns if c not in ("Status", "Item Const", "Flag")]]
tm_df = tm_df.assign(Method=tm_df["Method"].map(clean_method), Map=tm_df["Map"].map(pretty_loc))
plain_sheet("TM & HM Locations", tm_df)

pa = rd("Pokemon Availability")
pa = pa[pa["Species"].astype(str).str.upper().isin(GEN6_NAMES)].drop(columns=["Status"], errors="ignore")
plain_sheet("Pokemon Availability", pa)

plain_sheet("Progression", rd("Progression").drop(columns=["Status"], errors="ignore"))
for nm, data, w in (("Split 1 Progression", plan.PROGRESSION, [6, 34, 60, 46, 60, 34]),
                    ("Split 2 Progression", plan.SPLIT2_PROGRESSION, [6, 30, 60, 60, 70, 28]),
                    ("Split 3 Progression", plan.SPLIT3_PROGRESSION, [6, 30, 60, 52, 56, 40])):
    plain_sheet(nm, pd.DataFrame(data, columns=["Step", "Area", "What Happens", "Trainers", "Gate / Event", "Status"]), w)

# Split 1 plan check
req = [t for t in split1 if t["Mandatory?"] == "REQUIRED"]
rival_variants = [t for t in split1 if t["Class"] == "Rival"]
by_loc = {}
for t in split1:
    by_loc.setdefault(pretty_loc(t["Location"]), []).append(t)
check = [
    ("Mandatory battles a player fights", f"{len(req) - len(rival_variants) + 1} (approved: 16) "
     f"(rival counted once; {len(rival_variants)} rival variants for Brendan/May x 3 starters)"),
    ("Optional trainers", ", ".join(trainer_title(t) for t in split1 if t["Mandatory?"] == "Opt-in")),
] + [(f"Trainers at {loc}", f"{len(ts)}: " + ", ".join(trainer_title(t) for t in ts)) for loc, ts in by_loc.items()] + [
    ("Route 103 trainers moved out", f"{len(route103)} moved to the Unassigned sheet; Route 103 rival battle removed"),
    ("Gen 2 starter", "Gift in the Littleroot lab kept; Viridian Forest starter trades removed (Gifts & Trades)"),
    ("Items", "Everstone added at Petalburg Coast (replaces Oval Stone); HM06 Rock Smash added at Viridian Forest"),
] + [("FLAG: " + k, v) for k, v in plan.FLAGS]
plain_sheet("Split 1 Plan Check", pd.DataFrame(check, columns=["Check", "Result"]), [36, 120])

plain_sheet("Balance Issues", rd("Balance Issues"))
plain_sheet("Change Log", rd("Change Log").drop(columns=["Implementation Status"], errors="ignore"))

wb.calculation.fullCalcOnLoad = True
wb.save(OUT)
print("saved", OUT)
