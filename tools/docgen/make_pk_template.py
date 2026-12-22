"""Extract the Platinum Kaizo docs' formatting into tools/docgen/pk_template.xlsx + pk_colors.json.

One-off helper: build_pk_format.py copies every font, fill, border, alignment, row height and
column width from pk_template.xlsx, so the BOFA docs look exactly like the PK docs without
needing the 6 MB PK workbook at build time.

    python tools/docgen/make_pk_template.py "path/to/Platinum Kaizo Docs.xlsx"
"""
import json
import os
import sys
from copy import copy

import openpyxl
from openpyxl.utils import get_column_letter, column_index_from_string

HERE = os.path.dirname(os.path.abspath(__file__))
PK = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser(r"~\Downloads\Copy of Platinum Kaizo Docs.xlsx")

src = openpyxl.load_workbook(PK)
vals = openpyxl.load_workbook(PK, data_only=True)
out = openpyxl.Workbook()
out.remove(out.active)


def copy_cell(s, d, value=True):
    if value:
        v = s.value
        d.value = v
    if s.has_style:
        d.font, d.fill, d.border = copy(s.font), copy(s.fill), copy(s.border)
        d.alignment, d.number_format, d.protection = copy(s.alignment), s.number_format, copy(s.protection)


def take(sheet, rows, last_col, name=None, value=True):
    """Copy the listed source rows (in order) of `sheet`, columns A..last_col, into a new sheet."""
    ws_s = src[sheet]
    ws_d = out.create_sheet(name or sheet)
    ncol = column_index_from_string(last_col)
    for k, letter in [(k, get_column_letter(k)) for k in range(1, ncol + 1)]:
        dim = ws_s.column_dimensions.get(letter)
        if dim is not None and dim.width:
            ws_d.column_dimensions[letter].width = dim.width
    ws_d.sheet_format.defaultColWidth = ws_s.sheet_format.defaultColWidth
    ws_d.sheet_format.defaultRowHeight = ws_s.sheet_format.defaultRowHeight
    rowmap = {}
    for i, r in enumerate(rows, 1):
        rowmap[r] = i
        h = ws_s.row_dimensions[r].height
        if h:
            ws_d.row_dimensions[i].height = h
        for c in range(1, ncol + 1):
            copy_cell(ws_s.cell(r, c), ws_d.cell(i, c), value)
    for m in ws_s.merged_cells.ranges:
        if m.min_row in rowmap and m.max_row in rowmap and m.max_col <= ncol \
                and rowmap[m.max_row] - rowmap[m.min_row] == m.max_row - m.min_row:
            ws_d.merge_cells(start_row=rowmap[m.min_row], start_column=m.min_col,
                             end_row=rowmap[m.max_row], end_column=m.max_col)
    ws_d.freeze_panes = ws_s.freeze_panes
    if ws_s.sheet_properties.tabColor is not None:
        ws_d.sheet_properties.tabColor = copy(ws_s.sheet_properties.tabColor)
    return ws_d


# Trainer split: title rows 1-3, spacer 4, location 5, spacer 6, one 4-Pokemon trainer card 27-36
# (rows 7-16 in the template), and a second location header (row 37) for spacing reference.
take("Roark Split", [1, 2, 3, 4, 5, 6] + list(range(27, 37)), "R", "Split")
take("Personal", [1, 2, 3, 4, 5, 11, 20], "Y")
take("Ability Changes", [1, 2], "C")
take("Evolutions", [1, 3], "W")
take("Level-Up Learnsets", [1, 3], "AR")
take("Moves", [1, 3], "U")
take("Move Changes", [1, 2, 5], "B")
take("TM Learnsets", [1, 2, 4], "CZ")
take("Items", [1, 3], "BI")
take("Encounters", list(range(1, 44)), "C")
take("Non-Wild Encounters", list(range(1, 20)), "L")
take("Universal Encounters", list(range(1, 9)), "H")
take("AI Changes", [1], "A")
take("Item Changes", [1], "A")

# ---- colours that depend on data, read from the PK sheets themselves
def rgb(c):
    return c.rgb[2:] if c is not None and c.type == "rgb" and isinstance(c.rgb, str) else None

colors = {"type_fill": {}, "type_font": {}, "move_type_fill": {}, "stat_up": {}, "stat_down": {},
          "ability_changed": None}
per = src["Personal"]
for r in range(3, per.max_row + 1):
    for c in (10, 11):
        cell = per.cell(r, c)
        t = cell.value
        if isinstance(t, str) and cell.fill.fill_type and t not in colors["type_fill"]:
            colors["type_fill"][t] = rgb(cell.fill.fgColor)
            colors["type_font"][t] = rgb(cell.font.color) or "000000"
    for c in range(3, 10):
        cell = per.cell(r, c)
        v = cell.value
        if isinstance(v, str) and "(" in v and cell.fill.fill_type:
            key = "stat_up" if "(+" in v else "stat_down"
            colors[key].setdefault(get_column_letter(c), rgb(cell.fill.fgColor))
    v = per.cell(r, 22)
    if colors["ability_changed"] is None and isinstance(v.value, str) and not v.value.startswith("="):
        colors["ability_changed"] = {"fill": rgb(v.fill.fgColor) if v.fill.fill_type else None,
                                     "bold": bool(v.font.b), "row": r}

move_type = {}
mv = vals["Moves"]
for r in range(2, mv.max_row + 1):
    n, t = mv.cell(r, 2).value, mv.cell(r, 6).value
    if n and t:
        move_type[str(n).lower()] = str(t)
for name in src.sheetnames:
    if not name.endswith("Split"):
        continue
    ws = src[name]
    for row in ws.iter_rows(min_row=4, max_col=17):
        for cell in row:
            if isinstance(cell.value, str) and cell.fill.fill_type and cell.column >= 5:
                t = move_type.get(cell.value.lower())
                if t and t not in colors["move_type_fill"]:
                    colors["move_type_fill"][t] = rgb(cell.fill.fgColor)

out.save(os.path.join(HERE, "pk_template.xlsx"))
with open(os.path.join(HERE, "pk_colors.json"), "w", encoding="utf-8") as fh:
    json.dump(colors, fh, indent=1, ensure_ascii=False)
print(json.dumps(colors, indent=1, ensure_ascii=False))
