"""Compile French glyphs for text rendered as native BG and OBJ tiles.

These are local character patterns in palette indices. No replacement of
the game's English sheets or decompressing images on the target.
"""
if __package__:
    from . import gen3 as g
else:
    import gen3 as g

# Four bits per scanline, six scanlines. Extra top pixel for the accent.
LETTER = dict(zip(
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ. ?",
    ("699F99 E9E99E 788887 E9999E F8E88F F8E888 788B97 99F999 E4444E "
     "711196 9ACCA9 88888F 9FF999 9DDBB9 699996 E99E88 6999B7 E99EA9 "
     "78611E F66666 999996 999996 999FF9 996699 AAA444 F1248F 000060 000000 691204").split()))
LETTER['V']='999966'
LETTER['É']=LETTER['E']
TYPES=('NORMAL','COMBAT','VOL','POISON','SOL','ROCHE','INSECT','SPECT.','ACIER',
       '???','FEU','EAU','PLANTE','ÉLEC.','PSY','GLACE','DRAGON','TÉN.')
# Native type palettes, in internal type order.
TONES=((9,8,10),(2,3,11),(1,2,3),(12,11,7),(7,4,6),(4,5,6),(8,7,9),
       (2,3,7),(9,12,14),(11,10,12),(1,2,3),(5,4,14),(1,2,3),
       (7,1,5),(9,8,10),(6,5,13),(6,4,5),(8,10,11))
STATES=('PSN','PAR','SOM','GEL','BRU')
HEADINGS=((0x80,8,'PROFIL'),(0x89,7,'OBJET'),(0x90,9,'TALENT'),
          (0x99,7,'RUBAN'),(0xA9,7,'STATS'),(0xB9,7,'EXP.'),
          (0xC0,8,'CAPACITÉS'),(0xCA,6,'EFFET'),(0xD0,10,'DESCRIPTION'),
          (0xE0,9,'MÉMO'))


def panel(w,h,color=0):
    assert w%8==h%8==0
    return [[color]*w for _ in range(h)]


def caption(area,title,y,ink,shadow=None,x=None,step=5):
    w=len(area[0])
    if x is None:
        x=(w-(len(title)-1)*step-4)//2
    assert x>=0 and x+(len(title)-1)*step+4+int(shadow is not None)<=w,title
    for i,c in enumerate(title):
        if c=='É':
            area[y-1][x+i*step+2]=ink
        for j,row in enumerate(LETTER[c]):
            for bit in range(4):
                if int(row,16)&(8>>bit):
                    xx=x+i*step+bit
                    if shadow is not None:
                        area[y+j+1][xx+1]=shadow
                    area[y+j][xx]=ink


def pack(area):
    return [sum(area[y+j][x+i] << (4*i) for i in range(8))
            for y in range(0,len(area),8) for x in range(0,len(area[0]),8) for j in range(8)]


def render_type(title,tone):
    a=panel(32,16)
    hi,base,lo=tone
    a[1][1:31]=[hi]*30
    a[14][1:31]=[lo]*30
    for y in range(2,14):
        a[y]=[base]*32
    a[2][0]=a[2][-1]=hi
    a[13][0]=a[13][-1]=lo
    caption(a,title,5,15,14)
    return pack(a)


def status(title,fill,edge,battle):
    shift=0 if battle else 6
    a=panel(24 if battle else 32,8,2 if battle else 0)
    for y in range(8):
        indent=(2,1,0,0,0,0,1,2)[y]
        a[y][shift+indent:shift+20-indent]=[fill]*(20-indent*2)
        if indent:
            a[y][shift+indent-1]=a[y][shift+20-indent]=edge
    caption(a,title,1,2,x=shift+3)
    return pack(a)


def pv():
    # Gold two-tone text, drawn within the existing 16-pixel bar cap.
    result=[]
    for k in (0,1,2):
        a=panel(16,8,0 if not k else 5)
        top=1 if k==2 else 0
        if k==2:
            a[0]=[4]*16
        bg=6 if not k else 13
        border=3 if not k else 2
        x=2 if not k else 3
        for y in range(7):
            if not k and not y:continue
            inset=1 if y in (0,6) or (not k and y==1) else 0
            a[top+y][inset+1:15-inset]=[bg]*(14-2*inset)
            a[top+y][inset]=border
            a[top+y][15-inset]=3
        for j,mask in enumerate(('11110010001','11001010001','11110010001','11000001010','11000000100')):
            for i,b in enumerate(mask):
                if b=='1':
                    a[top+1+j][x+i]=((14,14,15,15,15) if k else (7,7,7,8,8))[j]
        result.extend(pack(a))
    return result


def array(name,values):
    assert len(values)%8==0
    body=['static const u32 '+name+'[] = {']
    for k in range(0,len(values),8):
        body.append('    '+','.join('0x%08x'%v for v in values[k:k+8])+',')
    return '\n'.join(body+['};'])


def build():
    out=[]
    titles=[]
    locations=[]
    for idx,count,text in HEADINGS:
        a=panel(count*8,8,7)
        caption(a,text,1,2,6,2,6)
        locations.append('    {%d, %d, %d},'%(idx,count,len(titles)//8))
        titles.extend(pack(a))
    out.append(array('sFrTitles',titles))
    out.append('static const u8 sFrPosition[][3] = {\n'+'\n'.join(locations)+'\n};')
    types=[]
    for text,pal in zip(TYPES,TONES):
        types.extend(render_type(text,pal))
    assert len(types)==18*64
    out.append(array('sFrTypes',types))
    party=[]
    for label,(ink,border) in zip(STATES+('PSN','K.O',''),((4,5),(6,7),(8,9),(10,11),(12,13),(4,4),(14,15),(0,0))):
        party.extend(status(label,ink,border,False))
    out.append(array('sFrPartyStates',party))
    battle=[]
    for battler in range(4):
        for label in STATES:
            battle.extend(status(label,12+battler,3,True))
    out.append(array('sFrBattleStates',battle))
    out.append(array('sFrPV',pv()))
    g.write('badges.h','\n'.join(out))


if __name__=='__main__':
    build()
