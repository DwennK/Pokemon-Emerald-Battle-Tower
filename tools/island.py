"""Build the island from native 16x16 map blocks. No original layout is changed."""
from pathlib import Path
import struct

root = Path(__file__).resolve().parents[1] / 'pokeemerald/data/layouts'
src = struct.unpack('<4032H', (root/'BattleFrontier_OutsideWest/map.bin').read_bytes())
rows = [[0x570]*53 for _ in range(34)]


def rect(x, y, w, h, tile):
    for j in range(y, y+h):
        for i in range(x, x+w):
            rows[j][i] = tile


def stamp(x, y, sx, sy, w, h, building=False):
    for j in range(h):
        for i in range(w):
            t = src[(sy+j)*56+sx+i]
            if not building or (t & 1023) >= 512:
                rows[y+j][x+i] = t


# Flag-lined promenade, gardens and paved quays.
rect(19, 2, 33, 22, 1)
rect(19, 2, 33, 1, 0x43e)
for x, edge in [(19, 0x445), (51, 0x447)]:
    rect(x, 3, 1, 20, edge)
rect(19, 23, 33, 1, 0x466)
for x in range(21, 49, 3):
    stamp(x, 0, 9, 1, 2, 2)
    rows[2][x] = 0x7d6
    if x > 32:
        stamp(x, 22, 21, 50, 2, 2)
for x in range(20, 50, 2):
    stamp(x, 3, 43, 42, 1, 2)
    rows[3][x+1] = 0x404
    rows[4][x+1] = 0x40f
for x in (34, 50):
    rect(x, 6, 1, 11, 0x4c6)
    rows[5][x] = 0x40e
for x in (34, 41):
    stamp(x, 19, 17, 45, 5, 3)
rect(19, 16, 31, 3, 0x5e)
rect(14, 15, 5, 4, 0x5e)
rect(39, 15, 7, 4, 0x5e)
for y in range(15, 23):
    for x in range(19, 34):
        rows[y][x] = 0x268 + ((x+y)&1)
# The Pike keeps its original entrance, steps, garden and water channel.
stamp(0, 0, 34, 16, 15, 23)
rect(15, 0, 4, 12, 0x570)
rect(19, 2, 1, 10, 0x445)
rect(7, 23, 12, 1, 0x466)
rect(7, 22, 12, 1, 0x5e)
rect(9, 21, 10, 1, 0x5e)
rect(14, 16, 5, 6, 0x5e)
rect(14, 12, 6, 4, 1)
for y in range(12,21):
    rows[y][13] |= 0x400
# The west channel is surrounded by sea. Prevent walking along the outer rim.
for j in range(23):
    for i in range(15):
        if rows[j][i] & 1023 in (0x170, 0x192, 0x190, 0x198, 0x19a, 0x189):
            rows[j][i] |= 0x400
rect(0, 0, 1, 17, 0x570)
rows[0][0] = 0x570
rect(15, 11, 4, 1, 0x456)
rect(14, 16, 1, 5, 0x45d)
rect(9, 20, 5, 1, 0x456)
rect(7, 21, 1, 2, 0x45d)
rect(8, 21, 1, 2, 0x5e)
# Keep the edge along the stairs free of generic field interactions.
for y in range(4, 13):
    rows[y][19] = 0x445

# Three façades. Preserve door behaviour and the native overhead layers.
stamp(20, 2, 13, 4, 13, 14, True)
stamp(14, 12, 44, 41, 6, 4, True)
stamp(35, 7, 4, 30, 15, 9, True)
for x in (15, 26, 42):
    rows[16][x+3 if x == 15 else x-2] = 0x403
# Arch and landing. Collision on both edges prevents a step out to sea.
stamp(23, 20, 23, 46, 7, 5)
rect(23, 24, 7, 7, 0x305e)
for x, t in [(23, 0x45d), (29, 0x45f)]:
    rect(x, 24, 1, 4, t)
for x in (16, 19, 22, 30, 33, 36):
    stamp(x, 26, 11, 63, 2, 3)
rect(15, 28, 23, 3, 0x305e)
rect(15, 28, 9, 1, 0x456)
rect(29, 28, 9, 1, 0x456)
for x in (16, 19, 22, 30, 33, 36):
    rows[28][x] = 0x7cd
rect(15, 29, 1, 2, 0x45d)
rect(37, 29, 1, 2, 0x45f)
stamp(15, 31, 10, 68, 1, 2)
stamp(37, 31, 30, 68, 1, 2)
rect(16, 31, 21, 1, 0x61c)
rect(16, 32, 21, 1, 0x624)
for x,y in [(4,26),(8,30),(42,28),(46,25),(49,31),(11,24)]:
    stamp(x, y, 42, 65, 2, 2)

assert [rows[15][x] & 1023 for x in (15,26,42)] == [0x3fc,0x28a,0x263]
assert rows[11][8] & 1023 == 0x3ea
# Leave water above the northern rim so the cliff closes behind the garden.
rows[:0] = [[0x570]*53 for _ in range(2)]
stamp(2, 1, 36, 15, 12, 1)
for x in range(2,14):
    rows[1][x] |= 0x400
stamp(16, 1, 42, 65, 2, 2)
stamp(46, 0, 42, 65, 2, 2)
# A short, walkable bridge. Leave seven columns of the shared primary tiles
# around the seam visible from both sides of the map connection.
rect(49, 18, 4, 4, 0x305e)
rect(51, 17, 2, 1, 0x456)
rect(51, 22, 2, 1, 0x466)
rect(46, 21, 5, 1, 0x305e)
rect(46, 22, 5, 1, 0x3001)
for x in range(46, 50):
    rows[23][x] = rows[24][x] = 0x3001
rows[18][49] = 0x403
# The seven-tile viewport margin on each side must contain common tiles only.
for y, row in enumerate(rows):
    row.extend([0x305e if 18 <= y <= 21 else 0x456 if y == 17 else 0x466 if y == 22 else 0x570]*5)
target = root/'EbtIsland'
target.mkdir(exist_ok=True)
(target/'map.bin').write_bytes(struct.pack('<2088H', *(t for r in rows for t in r)))
(target/'border.bin').write_bytes(struct.pack('<4H', *([0x170]*4)))

# The eastern shore uses the second group of building tiles. Only the native
# façades are stamped. Grounds, entrances, routes and services are EBT's.
src = struct.unpack('<5184H', (root/'BattleFrontier_OutsideEast/map.bin').read_bytes())
rows = [[0x570]*47 for _ in range(36)]


def east(x, y, sx, sy, w, h):
    for j in range(h):
        for i in range(w):
            rows[y+j][x+i] = src[(sy+j)*72+sx+i]


def planter(x, y, w):
    for j, middle in enumerate((0x6cb, 0x6cc, 0x6cd)):
        rect(x+1, y+j, w-2, 1, middle)
        rows[y+j][x] = (0x6c8, 0x6d0, 0x6c9)[j]
        rows[y+j][x+w-1] = (0x6f7, 0x6ff, 0x707)[j]


# Quay, railings and waterfront.
rect(6, 4, 39, 28, 0x3001)
rect(6, 3, 39, 1, 0x43e)
rect(6, 4, 1, 28, 0x445)
rect(44, 4, 1, 28, 0x447)
rect(6, 32, 39, 1, 0x466)
rect(0, 18, 44, 4, 0x305e)
rect(0, 17, 7, 1, 0x456)
rect(0, 22, 7, 1, 0x466)
for y in (5,11,24,29):
    east(2,y,42,0,2,2)
for x in (9,18,29,39):
    east(x,34,42,0,2,2)

# Tower plaza. The original upper floors extend beyond the camera.
east(10,0,8,0,17,18)
for x in (9,27):
    rect(x, 4, 1, 13, 0x602)
for x in (7,8,28,29,42,43):
    rect(x, 4, 1, 13, 0x40f if x%2 else 0x404)
for x in range(8,44,3):
    if 9 <= x <= 27:
        continue
    east(x,1,40,2,2,2)
    rows[3][x] = 0x7f9
for x in range(10,27):
    if not 16 <= x <= 20:
        rows[17][x] = 0x33b5 + (x&1)
rows[16][15] = 0x403

# Wooden platform and sparring hall.
rect(29, 5, 14, 11, 0x570)
east(29, 9, 33, 23, 13, 9)
for i in range(6):
    east(30+i*2, 7, 42, 0, 2, 2)
rows[17][32] = 0x403
rect(34, 17, 3, 1, 0x305e)

# Archive and terrace south of the avenue.
rect(8, 22, 13, 9, 0x305e)
east(9, 23, 32, 8, 7, 6)
for x in (9,10,14,15):
    rows[23][x] = 0x305e
rows[28][9] = 0x403
planter(16, 23, 4)
rect(23, 23, 20, 8, 0x3121)
rect(25, 24, 16, 6, 0x570)
rect(28, 25, 10, 4, 0x305e)
rect(31, 22, 4, 4, 0x305e)
rect(28, 25, 1, 4, 0x45d)
rect(37, 25, 1, 4, 0x45f)
rect(29, 28, 8, 1, 0x466)
east(25, 25, 42, 0, 2, 2)
east(39, 27, 42, 0, 2, 2)
for x in (8, 11, 14, 17, 20, 23, 26, 29, 32, 35, 38, 41):
    east(x,30,40,2,2,2)
    rows[32][x] = 0x7f9
for x,y in [(18,14),(35,15),(12,27)]:
    assert not rows[y+1][x]&0x400
target = root/'EbtEast'
target.mkdir(exist_ok=True)
(target/'map.bin').write_bytes(struct.pack('<1692H', *(t for r in rows for t in r)))
(target/'border.bin').write_bytes(struct.pack('<4H', *([0x170]*4)))
