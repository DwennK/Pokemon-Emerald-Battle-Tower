"""Pack both existing coastal landscapes into 240x112 GBA overview tiles."""
from collections import Counter
import struct

if __package__:
    from .atlas import ROOT, raster
else:
    from atlas import ROOT, raster

OUT = ROOT / 'game/data/ebt/stage'
W, H = 240, 112
# One independent 16-colour ramp per facade, in the order used by island_map.c.
# Each row of a silhouette gives y, left edge and right edge, inclusive.
FACADES = [
    [(13, 66, 72), (19, 60, 78), (25, 56, 82), (40, 56, 82)],  # stadium
    [(25, 94, 103), (30, 91, 114), (40, 87, 120)],             # Steelix
    [(4, 178, 182), (10, 165, 180), (15, 166, 185),
     (22, 167, 185), (29, 163, 185), (35, 163, 185)],         # Rayquaza
    [(46, 192, 216), (49, 183, 220), (56, 184, 220), (62, 187, 217)],
    [(48, 157, 174), (52, 155, 179), (60, 154, 179)],         # gallery
    [(82, 105, 113), (86, 94, 120), (89, 91, 125), (93, 97, 118)],
    [(34, 42, 53), (36, 41, 54), (41, 41, 54)],               # reception
    [(22, 18, 20), (27, 15, 23), (36, 14, 23), (41, 17, 21)]
]


def region(x, y):
    for i, shape in enumerate(FACADES):
        if shape[0][0] <= y <= shape[-1][0]:
            for (top, a, b), (bottom, c, d) in zip(shape, shape[1:]):
                if top <= y <= bottom:
                    t = (y - top) / (bottom - top)
                    if round(a + t*(c-a)) <= x <= round(b + t*(d-b)):
                        return i + 1
    return 0


def reduce_coast(route):
    raw = raster(route)
    # Average each 7 by 8 patch, then restore contrast at pixel-art edges.
    pixels = []
    for y in range(H):
        for x in range(W):
            origin = (y * 8 * W + x) * 21
            patch = b''.join(raw[p:p+21] for p in range(origin, origin+W*21*8, W*21))
            pixels.append(tuple(sum(patch[k::3]) // 56 for k in range(3)))
    for i, rgb in enumerate(pixels):
        x, y = i % W, i // W
        neighbours = (pixels[i-1 if x else i], pixels[i+1 if x+1 < W else i],
                      pixels[i-W if y else i], pixels[i+W if y+1 < H else i])
        yield tuple(max(0, min(31, (8*c - sum(p[k] for p in neighbours)+16)//32))
                    for k, c in enumerate(rgb))


def quantize(colors, count):
    """Weighted median cut in RGB555. Pin colours live in the UI palette."""
    freq = Counter(colors)
    boxes = [list(freq)]
    while len(boxes) < count:
        choices = []
        for i, box in enumerate(boxes):
            if len(box) > 1:
                span, axis = max((max(channel)-min(channel), k)
                                 for k, channel in enumerate(zip(*box)))
                choices.append((span*span*sum(freq[c] for c in box), axis, i))
        if not choices:
            break
        _, axis, i = max(choices)
        box = sorted(boxes.pop(i), key=lambda c: c[axis])
        remaining = sum(freq[c] for c in box)
        for cut, c in enumerate(box[:-1], 1):
            remaining -= 2*freq[c]
            if remaining <= 0:
                break
        boxes.extend((box[:cut], box[cut:]))
    palette = []
    for box in boxes:
        total = sum(freq[c] for c in box)
        palette.append(tuple((sum(c[k]*freq[c] for c in box)+total//2)//total
                             for k in range(3)))
    indices = {}
    for r, g, b in freq:
        _, indices[r,g,b] = min(((r-x)**2 + (g-y)**2 + (b-z)**2, i)
                                for i,(x,y,z) in enumerate(palette))
    palette = [r | g << 5 | b << 10 for r,g,b in palette]
    return palette + [0]*(count-len(boxes)), indices


def pack(route):
    colors = list(reduce_coast(route))
    areas = [region(i % W, i // W) for i in range(W*H)]
    pixels = bytearray(W*H)
    palette = []
    for area in range(1 + len(FACADES)):
        points = [i for i, value in enumerate(areas) if area == value]
        ramp, indices = quantize([colors[i] for i in points], 16 if area else 112)
        for i in points:
            pixels[i] = 16 + len(palette) + indices[colors[i]]
        palette.extend(ramp)
    tiles = bytes(pixels[(y+r)*W+x+c] for y in range(0,H,8) for x in range(0,W,8)
                  for r in range(8) for c in range(8))
    return struct.pack('<240H', *palette) + tiles


def build():
    # 32 entries per GBA screen row, 30 visible.
    layout = struct.pack('<448H', *(30*y+x for y in range(14) for x in range(32)))
    return layout + b''.join(pack(route) for route in ('sun', 'moon'))


if __name__ == '__main__':
    path = OUT / 'island_map.bin'
    data = build()
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)
