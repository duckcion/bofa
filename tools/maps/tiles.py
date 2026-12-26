"""Extra tiles for Petalburg Coast, copied into the Slateport tileset: Dewford's palm trees and wooden dock, and a
lighthouse top on grass. Run once (safe to run again): python tools/maps/tiles.py
Slateport City and Route 109 use the same tileset; nothing they use is changed, only empty slots are filled."""
import os
import struct

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SEC = os.path.join(ROOT, "data", "tilesets", "secondary")
FIRST = 918          # first free metatile of the Slateport tileset
FREE = [16, 17, 31, 34, 35, 47, 51, 63, 64, 67, 79]                  # empty 8x8 tiles in Slateport
MOVE = [0x248, 0x258, 0x268, 0x278, 0x20A, 0x21A, 0x246, 0x256, 0x266, 0x257]   # Dewford tiles to copy


def palette(d, i):
    rows = open(os.path.join(d, "palettes", f"{i:02d}.pal")).read().split("\n")[3:19]
    return [tuple(map(int, r.split())) for r in rows]


def main():
    dew, sla, gen = os.path.join(SEC, "dewford"), os.path.join(SEC, "slateport"), os.path.join(ROOT, "data", "tilesets", "primary", "general")
    src, dst = Image.open(os.path.join(dew, "tiles.png")), Image.open(os.path.join(sla, "tiles.png"))
    pal = [palette(gen if i < 6 else sla, i) for i in range(13)]
    where = {}
    for t, slot in zip(MOVE, FREE):
        k = t - 512
        box = (k % 16 * 8, k // 16 * 8, k % 16 * 8 + 8, k // 16 * 8 + 8)
        px = [v % 16 for v in src.crop(box).getdata()]
        if t in (0x246, 0x256, 0x266):      # dock: palette 5 is shared, copy as it is
            use = 5
        elif t == 0x257:
            use = 2
        else:                               # palm: Dewford's own palette 8 -> closest shared one
            old = palette(dew, 8)
            err = lambda a, b: sum((x - y) ** 2 for x, y in zip(a, b))
            use = min((2, 10), key=lambda p: sum(min(err(old[v], c) for c in pal[p][1:]) for v in px if v))
            px = [min(range(1, 16), key=lambda c: err(old[v], pal[use][c])) if v else 0 for v in px]
        tile = Image.new("P", (8, 8))
        tile.putdata(px)
        dst.paste(tile, (slot % 16 * 8, slot // 16 * 8))
        where[t] = (slot + 512, use)
    dst.save(os.path.join(sla, "tiles.png"), bits=4)

    dm, da = (open(os.path.join(dew, f), "rb").read() for f in ("metatiles.bin", "metatile_attributes.bin"))
    pm, pa = os.path.join(sla, "metatiles.bin"), os.path.join(sla, "metatile_attributes.bin")
    sm, sa = open(pm, "rb").read()[:(FIRST - 512) * 16], open(pa, "rb").read()[:(FIRST - 512) * 2]

    def conv(v):
        t = v & 1023
        if t in where:
            return where[t][0] | (v & 0x0C00) | where[t][1] << 12
        assert t < 512 or v == 0, hex(v)
        return v
    for k in (553, 561, 569, 570, 579, 537, 568, 581):   # deck, posts, palm: sand crown/trunk/stacked, water, grass crown/trunk
        o = (k - 512) * 16
        sm += struct.pack("<8H", *(conv(v) for v in struct.unpack_from("<8H", dm, o)))
        sa += da[(k - 512) * 2:(k - 512) * 2 + 2]
    grass = open(os.path.join(gen, "metatiles.bin"), "rb").read()[16:24]
    for k in (582, 583):                    # lighthouse top on grass
        o = (k - 512) * 16
        sm += grass + sm[o + 8:o + 16]
        sa += sa[(k - 512) * 2:(k - 512) * 2 + 2]
    top = struct.unpack_from("<8H", sm, (FIRST - 512) * 16)   # deck again, without the gap at its top edge
    sm += struct.pack("<8H", *top[:4], *(top[6:8] * 2))
    sa += sa[(FIRST - 512) * 2:(FIRST - 512) * 2 + 2]
    open(pm, "wb").write(sm)
    open(pa, "wb").write(sa)
    print("metatiles", FIRST, "to", 511 + len(sm) // 16)


if __name__ == "__main__":
    main()
