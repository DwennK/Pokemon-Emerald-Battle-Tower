"""Draw the animated far side of each arena as a GBA BG3 tile bank."""
import math
import struct
import sys
from pathlib import Path
from random import Random

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'pokeemerald/data/ebt/arena'
W, H = 256, 32
FRAMES = 8
# Colours 1..5 sky, 6..9 landscape, 10..12 trim, 13 ink, 14 light,
# 15 atmospheric perspective. Reserve the middle ground for native sprites.
COLORS = [
    '223d71 305994 477bb5 69a7d5 94cae7 253263 384c92 5874a8 829fd6 ff7973 45e3cb ffcd63 1c2851 fffbda c0e7f3',
    '4aa6e4 66c9ed 92daf5 bfebfa e0fcff 2b6ab1 2387cc 38b8dc 76e7ed e35d51 89b9ca ffd783 38486e fffff3 e6f8fd',
    '69b6db 93d9ed afebef d4fbed fffce3 367369 419965 7ec96c b3e684 f28463 48b6a7 ffdf7c 345965 ffffee e8f9c3',
    'fa8171 fba463 fbbb6d ffd896 fce8b0 a9585c c07851 e3965e f2bf6e eb6541 84525b ffe87a 603a52 ffffcd fff6b2',
    '5367b3 768fc9 98b3d8 cad5f4 e0f9ff 5269a5 798fc4 94bddd aedcf4 f58161 397785 ffd78b 35457a ffffff ecf3ff',
    '1e1e3e 26284a 483549 5f414e 875659 4a283e 7c4749 99605b bd8864 f9807e 56d9c4 ffc763 211a39 b3fff4 d5b578',
    '37b2ce 63cadd 91e7e9 caf8ed edffdd 208a98 29afbd 62dbcd 90f6ea ff836e 236a71 fbd563 254867 fffff3 d5f4f8',
    'a36493 c582a1 e8a0a4 fcb884 ffdf9c 235766 408475 6caa74 b8cf7a f17d70 38797b ffe497 293b59 fff4c6 caf4bb',
    '123678 194f97 2367ae 3684c6 6595df 215386 266d9b 3e9fc5 62d3e6 f88092 b577c7 ffd46f 253561 abfbec aacaff',
    '7d3548 984555 b25e57 cd8262 edb988 593541 89444c bb6956 df9664 eb5149 477486 f8c764 472536 fff5cb f8e7c1',
    '44295a 574179 886195 b88cbb e7a9b1 44264d 685088 a86aa0 e492ab fa5864 42c2c5 f6bf68 2d2042 fff4cf f5dbe2',
    '281e3e 46355c 673f68 9b5058 d35c4b 2f2949 433660 645580 9987ab f45553 42ac96 ffc049 1c1c38 fff5a2 f8ceb3',
]


class Strip:
    def __init__(self, frame):
        self.p = [bytearray(W) for _ in range(H)]
        self.t = frame
        self.rng = Random(533)
        for y,c in [(0,1),(3,2),(7,3),(11,4),(16,5)]:
            self.box(0,y,W,H,c)

    def box(self,x,y,w,h,c):
        x1,x2 = max(0,x),min(W,x+w)
        if x2>x1:
            for j in range(max(0,y),min(H,y+h)):
                self.p[j][x1:x2] = bytes([c])*(x2-x1)

    def oval(self,x,y,a,b,c):
        for j in range(-b,b+1):
            r = round(a*math.sqrt(1-(j/b)**2))
            self.box(x-r,y+j,2*r+1,1,c)

    def line(self,x,y,u,v,c):
        n = max(abs(x-u),abs(y-v),1)
        for i in range(n+1):
            self.box(x+round((u-x)*i/n),y+round((v-y)*i/n),1,1,c)

    def flash(self,x,y,offset=0):
        phase = (self.t+offset)%8
        if phase<4:
            r = (0,1,2,1)[phase]
            self.box(x-r,y,r*2+1,1,14)
            self.box(x,y-r,1,r*2+1,14)

    def clouds(self):
        for x,y in [(14,10),(72,6),(115,13),(175,8),(232,12)]:
            for i in range(5):
                r=self.rng.randint(2,5)
                self.oval(x+self.rng.randint(-14,14),y-r//2,2*r,r,5)
            self.box(x-24,y+2,48,1,14)
            self.box(x-12,y+4,14,1,5)

    def sky(self,night):
        self.oval(140,10,8,8,14 if night else 12)
        if night:
            self.oval(143,7,7,7,2)
            for _ in range(32):
                self.box(self.rng.randrange(W),self.rng.randrange(14),1,1,5)
            for x in (20,64,120,215):
                self.flash(x,5+x%8,x//3)
        else:
            self.clouds()

    def water(self,top):
        self.box(0,top,W,32,6)
        for i in range(3):
            y=top+1+i*3
            self.box(0,y,W,3,i+7)
            self.box(0,y+1,W,1,i+6)
        for _ in range(42):
            x=self.rng.randrange(W)
            self.box(x,self.rng.randrange(top,29),self.rng.randrange(2,10),1,9)
        for i,x in enumerate((22,54,104,132,149,191,216)):
            self.flash(x,top+3+i%4,i*3)

    def palm(self,x,y,lean):
        self.line(x-lean,y+12,x,y,13)
        self.line(x-lean+1,y+12,x+1,y,11)
        for k in (-1,1):
            for i in range(10):
                d=(i-5)**2//5
                self.box(x+k*i,y+d-5,1,3,11)
                self.box(x+k*i,y+d-6,1,1,8)
                self.box(x+k*i,y+d-1,1,2,11)
                if i%3:
                    self.box(x+k*i,y+d,1,2,11)

    def sea(self,lagoon):
        self.water(16)
        for x,w,y in [(12,35,16),(81,24,16),(202,41,17)]:
            self.oval(x,y,w,4,7)
            self.oval(x,y-1,w-8,5,6)
            self.box(x-w,y,2*w,2,8)
        if lagoon:
            for x,y,d in [(28,9,3),(57,14,-2),(198,13,3),(225,11,-2)]:
                self.palm(x,y,d)
            for x in [18,42,205,233]:
                self.oval(x,21,22,2,12)
                self.box(x-21,23,44,1,14)
        else:
            for x,y in [(49,21),(127,19),(169,24)]:
                self.box(x-6,y,13,1,13)
                self.box(x-4,y+1,9,1,10)
                self.box(x,y-10,1,10,13)
                for i in range(7):
                    self.box(x-i//2-1,y-9+i,i//2+1,1,14)
                    self.box(x+1,y-8+i,i//2+1,1,12)
            self.box(84,4,4,12,14)
            self.box(84,8,4,3,10)
            self.box(83,3,6,2,10)
            self.box(84,2,4,1,13)
            self.flash(85,5,2)

    def meadow(self,reeds):
        for x,y,w in [(10,21,58),(86,19,48),(152,22,65),(228,22,44)]:
            self.oval(x,y,w,8,7)
            self.oval(x,y+3,w,7,8)
        self.box(0,19,W,12,7)
        if reeds:
            self.water(21)
            for x in range(0,W,3):
                y=self.rng.randrange(8,22)
                self.line(x,21,x-3,y,6)
                self.box(x-4,y,2,4,13)
                self.box(x-4,y,1,2,12)
                self.line(x,23,x+2,y+4,9)
        else:
            for x in range(-3,260,10):
                y=self.rng.randrange(9,17)
                self.box(x,y,2,20-y,6)
                self.oval(x,y,7,6,6)
                self.oval(x-1,y-2,6,4,7)
                self.oval(x-3,y-4,3,3,8)
            self.box(0,20,W,12,8)
            for x in range(0,W,6):
                y=self.rng.randrange(19,26)
                self.box(x,y,3,1,9)
                self.box(x+1,y-1,1,2,self.rng.choice((10,12,14)))
        for x in (15,57,118,156,207):
            self.flash(x,17+x%6,x//5)

    def dunes(self):
        for cx,h in [(10,7),(58,12),(79,7),(119,18),(186,10),(219,14)]:
            for i in range(h):
                self.box(cx-i,22-h+i,i,1,9)
                self.box(cx+i//3,22-h+i,1+i-i//3,1,6)
            self.line(cx,22-h,cx+h//3,22,8)
        for x in range(W):
            y=18+round(2*math.sin(x/16))
            self.box(x,y,1,13,8)
            self.box(x,y,1,1,12)
            self.box(x,23+round(2*math.cos(x/21)),1,9,9)
        for i in range(7):
            x=i*38+(self.t+i)%8
            self.box(x,16+i%9,6,1,14)
            self.box(x+8,15+i%9,3,1,12)

    def peaks(self):
        for x0,h in [(0,18),(48,14),(103,19),(145,14),(203,18),(234,13),(24,22),(178,23),(87,16),(133,24)]:
            for i in range(h):
                w=i*5//4
                self.box(x0-w,24-h+i,w+1,1,8)
                self.box(x0+i//3,24-h+i,w+1-i//3,1,6)
                self.box(x0-w,24-h+i,2,1,9)
                if i<h//3:
                    self.box(x0-w,24-h+i,w+1,1,14)
                    self.box(x0+i//3,24-h+i,w+1-i//3,1,9)
            for j in (0,2,5):
                self.line(x0-j,24-h*2//3,x0-j-4,27-h*2//3,14)
        for x in range(0,W,8):
            y=21+(x//3)%4
            self.box(x,y,6,2,8)
            self.box(x+4,y+2,7,1,9)
        for x in (13,68,131,193,237):
            self.flash(x,7+x%8,x//2)

    def cave(self):
        for i in range(40):
            x = self.rng.randrange(256)
            h = self.rng.randrange(2,18)
            for j in range(h):
                w=(h-j)//3
                self.box(x-w,j,w+1,1,1)
                self.box(x+1,j,w,1,6)
        for i in range(28):
            x = self.rng.randrange(256)
            h = self.rng.randrange(6,16)
            for j in range(h):
                v = 24-h+j
                self.box(x-j//4,v,j//2+2,1,7)
                self.box(x-j//4,v,2,1,8)
        self.box(0,24,W,6,8)
        for x,h in [(27,13),(32,8),(87,11),(116,15),(122,9),(173,8),(219,16),(226,7)]:
            self.box(x-1,23-h,3,h,11)
            self.box(x-2,26-h,1,h-4,6)
            self.box(x,22-h,1,h-2,14)
            self.flash(x,22-h,x)

    def deep(self):
        for x in (12,90,178,240):
            for y in range(29):
                self.box(x-y,y,8+y//4,1,4)
                self.box(x-y+12,y,3,1,4)
        for x in range(1,256,5):
            y=self.rng.randrange(11,25)
            self.line(x,26,x-3,y,6)
            self.line(x-1,22,x+3,y+2,7)
            if x%3:
                self.box(x-4,y-2,2,5,10 if x%2 else 11)
                self.box(x-3,y-3,2,2,12)
        for x in (13,89,123,165,227):
            y=5+(self.t+x)%8
            self.box(x,y,3,3,9)
            self.box(x+1,y+1,2,2,5)
            self.box(x-2,y-3,1,2,14)
        for x,y in [(47,5),(57,10),(38,11),(184,6),(193,10)]:
            self.oval(x,y,3,1,12)
            self.line(x-4,y-1,x-4,y+1,10)
            self.box(x+1,y,1,1,13)

    def seats(self,league):
        # Curved terraces. Each spectator follows one of eight wave phases.
        self.box(0,0,W,H,6)
        for x in range(W):
            y=3-((x%64)-32)**2//340
            self.box(x,y,1,1,9)
            self.box(x,y+1,1,1,7)
        for j in range(2):
            for i,x in enumerate(range(j*4+2,W+3,8)):
                y=9+j*10
                phase=(i//2+j+self.t)%8
                cheer=phase in (2,3,4)
                head=y-(2 if cheer else 0)
                hair=(1,7,13,8,6)[(i*3+j)%5]
                coat=(10,9,11,8,12,7,11)[(i+j)%7]
                self.box(x-3,head,6,4+y-head,coat)
                self.box(x-2,head-4,4,4,hair)
                self.box(x-2,head-2,4,2,5 if not j else 12)
                self.box(x-1,head,2,1,5)
                if i%4==0:
                    self.box(x-2,head-4,5,1,10)
                if cheer:
                    for d in (-1,1):
                        self.box(x+3*d,head-2,1,4,coat)
                        self.box(x+3*d,head-3,1,1,14)
                if phase==1 and i%5==1:
                    self.box(x-2,head-6,5,1,14)
                    self.box(x,head-7,1,3,14)
            self.box(0,12+10*j,W,1,13)
            self.box(0,13+10*j,W,1,9)
        for x in range(0,W,48):
            self.box(x,0,6,23,1)
            self.box(x+1,0,1,23,8)
            self.box(x+3,0,2,23,7)
            self.box(x+2,1,2,5,12 if league else 14)
        self.box(0,23,W,6,6)
        self.box(0,23,W,1,14)
        self.box(0,27,W,1,8)
        for x in range(0,W,8):
            self.box(x,25,6,1,12 if league else 11)
        for cx in range(25,W,48):
            self.box(cx-9,19,18,8,13)
            self.box(cx-8,19,16,7,10 if league else 2)
            if league:
                self.box(cx-3,20,7,2,12)
                self.box(cx-2,22,5,1,12)
                self.box(cx,23,1,2,12)
                self.box(cx-2,25,5,1,12)
            else:
                self.oval(cx,22,3,3,14)
                self.box(cx-3,21,7,2,10)
                self.box(cx-4,22,9,1,13)
                self.box(cx-1,21,3,3,13)
                self.box(cx,22,1,1,14)

    def temple(self,final):
        for x in range(0,W,32):
            self.box(x,0,32,27,6)
            self.box(x+4,0,24,22,4)
            for y in range(0,22,5):
                self.box(x+4,y,24,1,7)
            for i in (10,16,22):
                self.box(x+i,0,1,22,7)
            self.box(x,0,3,26,8)
            self.box(x,20,4,2,12)
            self.box(x,3,4,1,12)
            self.box(x+12,0,8,15,13)
            self.box(x+13,0,6,14,10 if not final else 7)
            if final:
                self.line(x+13,10,x+18,5,12)
                self.line(x+13,9,x+18,4,12)
            else:
                self.box(x+14,4,4,4,12)
                self.box(x+15,3,2,6,12)
            self.box(x+4,24,24,1,8)
            self.oval(x+2,8,3,4,10)
            self.box(x+1,5,2,7,12)
            self.box(x,3,5,1,13)
            self.box(x,12,5,1,13)
            self.flash(x+2,8,x//32)
        self.box(0,27,W,2,8)
        if final:
            # Carved central crest and twin fangs of the pavilion.
            self.oval(120,7,31,15,13)
            self.oval(120,4,28,14,7)
            self.oval(120,4,11,8,12)
            self.oval(120,4,7,4,13)
            self.oval(120,4,5,2,10)
            for d in (-1,1):
                for y in range(8):
                    self.box(119+d*(10+y),y+4,4+y//2,1,13)
                    self.box(119+d*(10+y),y+4,3+y//3,1,10)
                    self.box(118+d*(12-y//4),17+y,5-y//2,1,14)
                self.flash(120+d*14,9,2)

    def draw(self,scene,night):
        if scene in (1,2,3,4,6,7):
            self.sky(night)
        if scene in (0,10):
            self.seats(scene==10)
        elif scene in (1,6):
            self.sea(scene==6)
        elif scene in (2,7):
            self.meadow(scene==7)
        elif scene==3:
            self.dunes()
        elif scene==4:
            self.peaks()
        elif scene==5:
            self.cave()
        elif scene==8:
            self.deep()
        elif scene in (9,11):
            self.temple(scene==11)
        # The field edge stays behind the native interface.
        for y,c in [(28,9),(29,15),(30,9),(31,15)]:
            self.box(0,y,W,1,c)
        assert all(0<min(row) and max(row)<16 for row in self.p)

    def tiles(self):
        for y in range(0,H,8):
            for x in range(0,W,8):
                yield bytes(row[i] + (row[i+1]<<4) for row in self.p[y:y+8] for i in range(x,x+8,2))


def palette(scene,night):
    pal=[(0,0,0)]
    for i,color in enumerate(COLORS[scene].split(),1):
        r,g,b=bytes.fromhex(color)
        if night:
            if i in (10,11,12,14):
                r,g,b=min(255,r+18),min(255,g+6),min(255,b+9)
            elif i==15:
                r,g,b=(r*4//5,g*4//5,min(255,b*4//5+36))
            else:
                r,g,b=(r*4//9,g*5//9,min(255,b*2//3+28))
        pal.append((r,g,b))
    assert len(pal)==16
    return pal


def write(path,raw):
    if not path.exists() or path.read_bytes()!=raw:
        path.parent.mkdir(parents=True,exist_ok=True)
        path.write_bytes(raw)


def build():
    assets=bytearray()
    tables=[]
    previews=bytearray()
    for night in range(2):
        for scene in range(len(COLORS)):
            dictionary,frames={},bytearray()
            pal=palette(scene,night)
            for tick in range(FRAMES):
                view=Strip(tick)
                view.draw(scene,night)
                if tick==0 and '--preview' in sys.argv:
                    for row in view.p:
                        previews.extend(bytes(channel for i in row for channel in pal[i]))
                for tile in view.tiles():
                    value=dictionary.setdefault(tile,len(dictionary))
                    frames.extend(struct.pack('<H',0x4000+128+value))
            assert 0<len(dictionary)<=384,(scene,night,len(dictionary))
            assert len(frames)==FRAMES*256 and len(set(bytes(frames[i:i+256]) for i in range(0,len(frames),256)))>=4
            tables.append((len(assets)//4,len(dictionary)))
            for r,g,b in pal:
                assets.extend(struct.pack('<H',(r>>3)|((g>>3)<<5)|((b>>3)<<10)))
            assets.extend(frames)
            assets.extend(b''.join(dictionary))
    write(OUT/'backgrounds.bin',assets)
    write(OUT/'scenes.h',''.join('    {%d, %d},\n'%r for r in tables).encode())
    if previews:
        write(ROOT/'build/arenas.ppm',f'P6\n{W} {H*len(tables)}\n255\n'.encode()+previews)
    print(f'Arenas: {len(tables)} backgrounds x {FRAMES}, peak {max(n for _,n in tables)} / 384 character tiles')


if __name__=='__main__':
    build()
