"""Generate the original 240x160 title background in GBA 4bpp tile order."""
import math
from pathlib import Path
from random import Random

rng = Random(7)
screen = [bytearray(240) for _ in range(160)]


def box(x, y, w, h, color):
    for j in range(max(y, 0), min(y+h, 160)):
        for i in range(max(x, 0), min(x+w, 240)):
            screen[j][i] = color


def ellipse(x, y, a, b, color):
    for j in range(-b, b+1):
        radius = round(a*math.sqrt(1-(j/b)**2))
        box(x-radius, y+j, radius*2+1, 1, color)


for y,c in [(0,2),(14,3),(29,4),(48,5),(65,6),(78,7),(93,8),(100,9),(107,6),(111,5),(122,4),(129,3),(143,2),(154,1)]:
    box(0,y,240,160,c)
ellipse(165,84,21,21,10)
for x,y in [(17,55),(55,68),(207,52),(228,74),(91,83),(-4,78)]:
    for j in range(7):
        a,b = rng.randrange(6,16),rng.randrange(2,8)
        ellipse(x+rng.randrange(-23,23),y-b,a,b,7)
    box(x-36,y,72,2,8)
    box(x-12,y+4,29,1,7)
for i in range(225):
    y = rng.randrange(107,159)
    x = rng.randrange(240)
    box(x,y,rng.randrange(1,12),1, rng.choice([8,10,9]) if abs(x-165)<rng.randrange(7,29) else max(2,screen[y][x]+1))
for x,y in [(46,64),(55,61),(153,70),(182,63),(191,66)]:
    box(x-3,y,2,1,2)
    box(x+1,y,2,1,2)
    box(x-1,y+1,2,1,2)
for x in range(240):
    y=int(99+4*math.sin(x/12)+2*math.cos(x/5))
    box(x,y,1,107-y,4)
for x in range(14,230,4):
    ellipse(x,103,7,rng.randrange(3,10),3)
    ellipse(x,105,6,4,12)
box(0,105,240,2,10)
box(0,107,240,1,8)
# Arena and its stepped glass tower.
for x in (74,87,151,164):
    box(x,77,1,28,2)
    for i in range(8):
        box(x+1+i,77+i//5,1,5-i//3,13)
for y,w,h,c in [(66,13,39,2),(67,10,38,10),(70,8,35,3),(69,3,36,5),
                (63,15,4,2),(63,13,2,9),(60,11,3,2),(55,6,6,2),(56,4,4,6),
                (80,18,4,2),(80,16,2,10),(85,27,19,2),(86,25,15,8)]:
    box(120-w,y,w*2,h,c)
box(120,49,1,7,2)
box(121,49,8,4,13)
for x in (85,155):
    ellipse(x,98,25,12,2)
    ellipse(x,97,23,10,10)
    ellipse(x,98,23,6,4)
    box(x-24,98,49,8,2)
    box(x-24,99,49,2,9)
    for i in range(x-21,x+22,5):
        box(i,102,3,3,5)
box(97,89,46,16,2)
box(98,90,44,2,9)
for i in range(99,142,5):
    box(i,93,3,12,7)
box(111,95,18,11,2)
box(114,98,12,8,3)
for i in range(4):
    box(104-i*2,106+i*2,32+i*4,2,10 if i%2==0 else 4)
for x in (36,49,195,205):
    box(x,88,1,17,1)
    box(x+1,88,6,4,13)
# Palms frame the inlet.
for x,y,d in [(10,77,1),(32,94,1),(224,82,-1),(239,68,-1),(3,91,1)]:
    for i in range(56):
        box(x-d*i*i//180,y+i,3+i//19,1,1)
    for angle in (-165,-138,-99,-57,-25,8,165,32,134):
        for i in range(24):
            u,v = math.cos(math.radians(angle)),math.sin(math.radians(angle))
            h = int(4*math.sin(i*math.pi/24))
            box(int(x+i*u),int(y+i*v+i*i/34),2,h+1,1)
            if i%3==0:
                box(int(x+i*u),int(y+i*v+i*i/34),1,h+3,1)
for x in range(0,241,4):
    dist=min(x,240-x)
    if dist<66:
        ellipse(x,134+dist//2,8,12+rng.randrange(8),1)
        ellipse(x,155,8,13,1)
# Custom italic block lettering with separate outline, shade and highlights.
glyphs = [(31,16,16,30,16,16,31),(17,27,31,21,17,17,17),
          (31,16,16,30,16,16,31),(30,17,17,30,20,18,17),
          (14,17,17,31,17,17,17),(16,16,16,16,16,16,31),
          (30,17,17,17,17,17,30)]
for pad,dy,color in [(2,3,1),(2,0,1),(1,0,10),(0,0,6)]:
    for n,g in enumerate(glyphs):
        for y,bits in enumerate(g):
            for x in range(5):
                if bits & (16>>x):
                    box(36+n*24+x*4+(6-y)//2-pad,9+y*4+dy-pad,
                        4+2*pad,4+2*pad,color if pad else (10 if y<3 else 7 if y<5 else 6))
box(66,39,108,18,1)
box(69,57,102,2,9)
box(75,126,90,21,1)
box(77,128,86,17,2)
box(81,147,78,2,9)
for x,y in [(27,18),(211,36),(38,115),(202,123),(150,118)]:
    box(x-2,y,5,1,10)
    box(x,y-2,1,5,10)
dest=Path(__file__).resolve().parents[1]/'pokeemerald/graphics/ebt'
dest.mkdir(exist_ok=True)


def save_title(name):
    pixels=bytearray()
    for y in range(0,160,8):
        for x in range(0,240,8):
            for j in range(8):
                for i in range(0,8,2):
                    pixels.append(screen[y+j][x+i] | screen[y+j][x+i+1]<<4)
    (dest/(name+'.bin')).write_bytes(pixels)


save_title('title')
# Moon route. Clear sky between palms, a crescent above the bay, and
# scattered windows illuminated on the west and east spectator stands.
for j in range(39,93):
    for i in range(240):
        if screen[j][i] > 1 and (i < 66 or i > 174 or (j>59 and (i<100 or i>141))):
            screen[j][i] = 2 if j < 52 else 3 if j < 69 else 4 if j < 80 else 5
for _ in range(106):
    x,y=rng.randrange(240),rng.randrange(85)
    if screen[y][x] in (2,3,4):
        box(x,y,1,1,rng.choice([7,9,10]))
for y in range(56,89):
    for x in range(155,188):
        if (x-171)**2+(y-72)**2 <= 16**2 and (x-177)**2+(y-67)**2 > 14**2:
            screen[y][x] = 10
box(181,62,1,7,10)
box(178,65,7,1,10)
for i in range(5):
    box(146+i,58-i,2,1,7)
for x in (74,87,151,164):
    box(x,77,1,20,2)
    for i in range(8):
        box(x+1+i,77+i//5,1,5-i//3,13)
for x in (85,155):
    ellipse(x,98,25,12,2)
    ellipse(x,97,23,10,7)
    ellipse(x,98,23,6,4)
    box(x-24,98,49,8,2)
    box(x-24,99,49,2,9)
    for i in range(x-21,x+22,5):
        box(i,102,3,3,rng.choice([5,8,9]))
box(97,89,46,16,2)
box(98,90,44,2,9)
for i in range(99,142,5):
    box(i,93,3,12,7)
box(111,95,18,11,2)
box(114,98,12,8,3)
save_title('moon')
