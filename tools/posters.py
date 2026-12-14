"""Original 4 bpp intermission art. Only changed, text-free tiles animate."""
from pathlib import Path
from random import Random
import math
import struct
import sys

from arenas import write

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'pokeemerald/data/ebt/stage'
CLEAR, INK, DARK, ROW, CYAN, TEAL, MINT, ICE, SAND, GOLD, WHITE, BLUE, BAY, RED, SHADE, GRAY = range(16)
PAL = [(0,2,6),(1,4,9),(2,7,13),(3,10,16),(2,14,19),(0,20,22),(7,28,24),(21,31,29),
       (31,26,17),(31,20,7),(31,31,29),(6,15,20),(2,11,13),(31,12,10),(11,7,7),(18,23,26)]
ACCENT = [RED,ICE,MINT,GOLD]
FRAMES = 12


class Canvas:
    def __init__(self,t):
        self.t=t
        self.r=Random(52)
        self.p=[bytearray([DARK])*240 for _ in range(104)]
        self.box(0,16,240,1,TEAL)

    def box(self,x,y,w,h,c):
        l,r=max(0,x),min(240,x+w)
        if r>l:
            for row in range(max(y,16),min(y+h,104)):
                self.p[row][l:r]=bytes([c])*(r-l)

    def oval(self,x,y,a,b,c):
        for j in range(-b,b+1):
            i=round(a*math.sqrt(1-(j/b)**2))
            self.box(x-i,y+j,2*i+1,1,c)

    def stroke(self,x,y,xx,yy,w,c):
        n=max(1,abs(xx-x),abs(yy-y))
        for i in range(n+1):
            self.box(x+round((xx-x)*i/n),y+round((yy-y)*i/n),w,w,c)

    def star(self,x,y,r,c):
        self.box(x-r,y,2*r+1,1,c)
        self.box(x,y-r,1,2*r+1,c)
        if r>2:
            self.box(x-1,y-1,3,3,c)

    def medal(self,x,y,k):
        color=ACCENT[k]
        self.oval(x,y,9,9,INK)
        self.oval(x,y,8,8,color)
        self.oval(x,y,7,7,DARK)
        self.oval(x-1,y-1,6,6,ROW)
        if k==0:
            self.box(x-1,y-5,2,11,color)
            self.box(x-5,y-3,2,5,color)
            self.box(x-4,y+1,4,2,color)
            self.box(x,y-1,5,2,color)
            self.box(x+3,y-4,2,5,color)
            self.box(x-4,y+5,8,1,color)
        elif k==1:
            self.oval(x,y,5,5,TEAL)
            self.oval(x+2,y+1,4,4,INK)
            self.oval(x+2,y+2,2,2,color)
            self.stroke(x-5,y+2,x-1,y-4,2,color)
            self.box(x,y-4,4,2,color)
        elif k==2:
            for i in range(3):
                self.stroke(x-5+i*2,y+i*2,x+4,y-5+i*3,2,color)
        else:
            self.star(x,y,6,color)
            self.oval(x,y,4,4,color)
            self.oval(x,y,2,2,WHITE)
        self.star(x-5,y-6,1,WHITE)

    def portrait(self,x,y,w,h,k):
        color=ACCENT[k]
        self.box(x-2,y-2,w+4,h+5,INK)
        self.box(x-1,y-1,w+2,h+2,color)
        self.box(x,y,w,h,BAY)
        for j in range(5):
            self.box(x,y+j*8,w,h-j*8,(DARK,ROW,CYAN,TEAL,MINT)[j])
        self.oval(x+w-18,y+18,11,11,SAND if k!=1 else ICE)
        for j in range(5):
            tx=x+1+self.r.randrange(w-24)
            self.box(tx,y+4+j*6,self.r.randint(7,20),1,ICE)
        for i in range(0,w,5):
            height=self.r.randint(4,17)
            self.box(x+i,y+h-16-height,min(5,w-i),height,CYAN)
            if i+3<w:
                self.box(x+i+1,y+h-14-height,2,1,ICE)
        self.box(x,y+h-18,w,18,ROW)
        self.box(x,y+h-17,w,1,TEAL)
        self.oval(x+w//2,y+h-7,w//2-4,6,INK)
        self.oval(x+w//2,y+h-9,w//2-5,5,color)
        self.oval(x+w//2,y+h-10,w//2-7,4,CYAN)
        for dx in [0,w-6]:
            self.box(x+dx,y,6,2,WHITE)
            self.box(x+dx,y+h-2,6,2,color)

    def cup(self,k):
        self.box(5,20,230,82,INK)
        self.box(6,20,228,80,ROW)
        self.box(8,21,140,17,BAY)
        self.box(10,38,138,1,ACCENT[k])
        self.box(10,54,138,14,DARK)
        self.box(10,84,138,14,DARK)
        self.medal(20,29,k)
        self.portrait(155,25,73,70,k)

    def brief(self,k):
        for y in range(17,104):
            x=239-(y-17)*2//3
            self.box(x,y,240-x,1,ROW)
            self.box(x-4,y,2,1,BAY)
        self.portrait(7,24,72,74,k)
        self.box(87,20,114,15,ROW)
        self.box(87,20,2,33,ACCENT[k])
        self.box(89,52,143,1,BLUE)
        self.box(89,75,143,1,BLUE)
        self.medal(218,33,k)

    def versus(self):
        for y in range(17,104):
            edge=140-(y-16)*2//3
            left=(DARK,ROW,CYAN,TEAL,CYAN,ROW,DARK,INK)[min(7,(y-17)//9)]
            right=(INK,SHADE,SHADE,RED,SHADE,SHADE,INK,INK)[min(7,(y-17)//9)]
            self.box(0,y,edge,1,left)
            self.box(edge,y,240-edge,1,right)
        for x in range(0,240,5):
            ht=self.r.randint(4,18)
            self.box(x,77-ht,5,ht,ROW if x<120 else SHADE)
            self.box(x+1,79-ht,2,1,TEAL if x<120 else GOLD)
        for i in range(18):
            x=self.r.randrange(-15,83)
            w=min(95-x,self.r.randint(6,52))
            y=self.r.randint(18,71)
            self.box(x,y,w,1,CYAN if i%2 else MINT)
            self.box(240-x-w,87-y+2,w,1,RED if i%2 else GOLD)
        for i in range(5):
            x=(self.t*8+17*i)%96
            y=22+i*11
            self.box(x-18,y,min(18,x),1,WHITE)
            self.box(240-x,y+4,min(18,x),1,SAND)
        self.box(0,79,240,23,INK)
        self.box(0,82,240,17,DARK)
        self.box(0,80,115,1,MINT)
        self.box(125,80,115,1,RED)
        for i in range(4):
            self.box(4+i*3,84,1,13,TEAL)
            self.box(235-i*3,84,1,13,RED)
        for j in range(84):
            y=17+j
            x=142-(j*2//3)+(9 if 31<j<53 else 0)
            self.box(x-8,y,14,1,INK)
            self.box(x-5,y,6,1,GOLD)
            self.box(x-5,y,3,1,WHITE)
        # Two hand-lettered italic capitals, with a three-tone face.
        glyphs=['1100011011111','1100011011000','1100011011000',
                '1100011001110','1100011000011','0110110000011','0011100011110']
        for edge,color,drop in [(3,INK,1),(1,SHADE,2),(0,None,0)]:
            for j,row in enumerate(glyphs):
                for i,bit in enumerate(row):
                    if bit=='1':
                        self.box(98+i*3+6-j-edge,39+j*3-edge+drop,3+edge*2,3+edge*2,
                                 color if color else (WHITE if j<2 else SAND if j<4 else GOLD))
        self.star(144,38,3,WHITE)
        self.star(94,61,2,SAND)

    def prize(self,night):
        for y,c in [(17,INK),(25,DARK),(36,ROW),(51,CYAN),(59,TEAL),(70,BAY),(81,DARK)]:
            self.box(0,y,240,104-y,c)
        # Spotlights converge behind the prize.
        for y in range(17,76):
            for d in (-1,1):
                x=120+d*(117-(y-17)*3//2)
                self.box(x-y//7,y,4+y//3,1,BLUE)
                self.box(x+4,y,2,1,TEAL)
        for i in range(0,240,5):
            y=self.r.randrange(62,77)
            self.box(i,y,4,81-y,INK)
            self.box(i+1,y-3,2,3,INK)
            self.box(i+1,y+1,2,1,TEAL)
        self.oval(120,77,60,9,INK)
        self.oval(120,75,57,8,ICE if night else SAND)
        self.oval(120,74,54,7,CYAN if night else GOLD)
        self.oval(120,73,50,6,ROW)
        self.box(0,87,240,17,INK)
        self.box(0,87,240,1,MINT if night else GOLD)
        self.box(0,103,240,1,CYAN)
        for i in range(20):
            x=(i*13%67)+3+(166 if i%2 else 0)
            y=21+(i*7+self.t*5)%60
            self.box(x+(self.t+i)%3,y,2,2,(MINT,WHITE,GOLD,RED)[i%4])
            self.box(x+1,y+2,2,1,(TEAL,ICE,SAND,SHADE)[i%4])
        for cx,cy,phase in [(69,42,0),(84,27,1),(162,36,3),(176,52,5)]:
            r=(self.t+phase)%12
            if r<7:
                self.star(cx,cy,min(r,6-r),WHITE)

    def retry(self):
        self.box(5,24,230,77,INK)
        self.box(6,24,228,75,ROW)
        self.box(7,25,58,73,BAY)
        self.box(66,26,1,71,MINT)
        self.box(73,46,153,1,BLUE)
        for i in range(7):
            self.box(14,31+i*9,44,1,CYAN)
        self.oval(36,86,19,3,INK)
        r=(14,13,9,5,2,7,10,13,14,14,14,14)[self.t]
        y=62-round(6*math.sin(self.t*math.pi/6))
        self.oval(37,y+1,r,15,INK)
        self.oval(36,y,r,15,GOLD)
        self.oval(35,y,r-1,13,SAND)
        if r>4:
            self.oval(35,y,r-3,11,GOLD)
            self.oval(35,y,r-4,10,SHADE)
            self.star(35,y,4 if r>=9 else 1,WHITE)
        self.box(35-r,y-3,2,7,WHITE)
        self.star(54,39,1+self.t%3,ICE)

    def tiles(self):
        for y in range(16,104,8):
            for x in range(0,240,8):
                yield bytes(row[i]+(row[i+1]<<4) for row in self.p[y:y+8] for i in range(x,x+8,2))

SCENES=[('cup',i) for i in range(4)]+[('brief',i) for i in range(4)]+[
    ('versus',None),('prize',0),('prize',1),('retry',None)]


def build():
    data,preview=bytearray(),bytearray()
    shots=[]
    for name,arg in SCENES:
        frames=[]
        for t in range(FRAMES if name not in ('cup','brief') else 1):
            art=Canvas(t)
            getattr(art,name)(*(() if arg is None else (arg,)))
            frames.append(list(art.tiles()))
            if t==0 and '--preview' in sys.argv:
                for row in art.p[16:]:
                    preview.extend(bytes(channel*8 for i in row for channel in PAL[i]))
        shots.append(frames)
        data.extend(b''.join(frames[0]))
    sizes=[]
    index=[]
    for frames in shots:
        for t in range(FRAMES):
            changes=[(k,tile) for k,tile in enumerate(frames[t%len(frames)]) if tile!=frames[(t-1)%len(frames)][k]]
            sizes.append(len(changes))
            index.append('    {%d, %d},\n'%(len(data)//4,len(changes)))
            for k,tile in changes:
                row,col=divmod(k,30)
                # Animated pixels may not replace any text or award graphics.
                assert not (frames is shots[8] and row>=8)
                assert not ((frames is shots[9] or frames is shots[10]) and 11<=col<=18)
                assert not (frames is shots[11] and col>=8)
                data.extend(struct.pack('<I',k+61))
                data.extend(tile)
    assert max(sizes)<=80,max(sizes)
    write(OUT/'posters.bin',data)
    write(OUT/'frames.h',''.join(index).encode())
    if preview:
        write(ROOT/'build/posters.ppm',f'P6\n240 {88*len(SCENES)}\n255\n'.encode()+preview)
    print('Posters:',len(shots),'backgrounds, peak',max(sizes),'animated tiles')


if __name__=='__main__':
    build()
