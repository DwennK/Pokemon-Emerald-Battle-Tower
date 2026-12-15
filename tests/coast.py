"""End-to-end field checks. Controls only, including old-build relocation.

Optional fixture paths are read once. mGBA always gets disposable private copies.
"""
from collections import deque
from contextlib import closing
from itertools import groupby
import argparse
import zlib

from island import ROOT, ROM, SYMS, Game, check, struct, Path, tempfile, sha256, json

NEW = '170 s a a r a r r r r a l l l a d l l a s a 160'
LOAD = '205 s a 260'
SAVE = 's 22 d d d a a 480'
STEP = dict(l=(-1,0), r=(1,0), u=(0,-1), d=(0,1))
DATA = ROOT/'game/data'
WEST, EAST = 34, 1314
WIDTH, HEIGHT, SEAM = 105, 56, 58
DOCK = (47,39)
TAGS = [('pier',DOCK),('wailord',(47,41)),('milotic',(47,34)),('wharf',(38,29)),
        ('dance',(21,40)),('seviper',(8,20)),('garden',(5,15)),('steps',(8,29)),
        ('desks',(19,21)),('crowd',(27,22)),('stadium',(30,21)),('shop',(45,21)),
        ('ridge',(45,11)),('stream',(52,11)),('east',(58,22)),('tower',(76,18)),
        ('tower-west',(71,9)),('tower-east',(81,13)),('vista',(92,16)),
        ('dojo',(88,30)),('beach',(88,36)),('beacon',(94,49)),('gallery',(70,31)),
        ('falls',(75,31)),('bridge',(57,22)),('return',DOCK)]


def adjacent(pos, key):
    return tuple(a+b for a,b in zip(pos, STEP[key]))


def field():
    floor, talks, doors = set(), {}, {}
    for zone, x0, width in [('EbtIsland',0,SEAM),('EbtEast',SEAM,WIDTH-SEAM)]:
        raw = (DATA/'layouts'/zone/'map.bin').read_bytes()
        assert len(raw) == 2*width*HEIGHT
        for i, (cell,) in enumerate(struct.iter_unpack('<H',raw)):
            if not cell & 0x400:
                floor.add((x0+i%width,i//width))
        area = json.loads((DATA/'maps'/zone/'map.json').read_text())
        for entry in area['object_events']+area['bg_events']:
            talks[x0+entry['x'],entry['y']] = entry['script'][4:]
        for entry in area['warp_events']:
            doors[x0+entry['x'],entry['y']] = entry['dest_map'][8:].lower()
    return floor - talks.keys() - doors.keys(), talks, doors


FLOOR, TALKS, DOORS = field()


def plan(start, targets):
    todo = deque([(start,'')])
    seen = {start}
    while todo:
        p, path = todo.popleft()
        if p in targets:
            return path, p
        for key in STEP:
            q = adjacent(p,key)
            if q in FLOOR and q not in seen:
                seen.add(q)
                todo.append((q,path+key))
    raise ValueError((start,targets))


def location(game):
    row = game.state()
    check(row['map'] in (WEST,EAST) and row['cb']==SYMS['CB2_Overworld'][0] and not row['party'],row)
    return row['x']+(SEAM if row['map']==EAST else 0),row['y']


def walk(game,targets):
    pos = location(game)
    path,target = plan(pos,targets)
    for key,run in groupby(path):
        size = len(list(run))
        # Turning and walking have different start-up delays. A tap either
        # faces the target or takes the first step if already facing it.
        game.inputs(key+' 8')
        new = location(game)
        check(new in (pos,adjacent(pos,key)),(pos,key,new))
        left = size - (new!=pos)
        if left:
            game.inputs(f'{key}{left*8} 20')
        for _ in range(size):
            pos = adjacent(pos,key)
        actual = location(game)
        check(actual==pos,('walk',key,size,new,actual,pos,target))
    return target


def bank(name):
    root = DATA/'ebt/coast'
    return tuple((root/f'{name}.{part}.bin').read_bytes() for part in ('index','tiles','pal'))


def screen(game,assets):
    px, py = location(game)
    indices,tiles,colors = assets
    slots = struct.unpack('<240H',game.block('sIndex'))
    vram = game.block(0x6000080,240*128)
    # At rest the LCD covers 15 columns. Also inspect the two extra buffer rows.
    for y in range(py-7,py+8):
        for x in range(px-7,px+8):
            cell = y*WIDTH+x if 0<=x<WIDTH and 0<=y<HEIGHT else 0
            index = struct.unpack_from('<H',indices,cell*4)[0]
            slot = (y%15)*16+(x%16)
            check(slots[slot]==index,('slot',px,py,x,y,slots[slot],index))
            tile = 128*(index&32767)
            block = vram[slot*128:(slot+1)*128]
            count = 8 if index&32768 else 1
            check(any(block==tiles[i:i+128] for i in range(tile,tile+count*128,128)),('bank',x,y,index))
    palette = game.block('gPlttBufferUnfaded',len(colors))
    check(palette[2:]==colors[2:],('palette',px,py))
    return sha256(vram).hexdigest()


def landmark(game,name,assets):
    row = game.shot(name,'28')
    row.update(titles=game.read('sTitles',True),music=game.read('sCurrentMapMusic')&65535)
    row['before'] = screen(game,assets)
    tick = game.read('sTick')&65535
    # A glint can leave the viewport for several phases of the 8-frame loop.
    # Sample every 16 VBlanks instead of comparing two possibly unlit phases.
    pavilion = name.endswith(('tower','shop','gallery','falls'))
    if pavilion:
        phases = {row['before']}
        for _ in range(6):
            game.inputs('16')
            phases.add(screen(game,assets))
        check(len(phases)>1,('frozen',name))
    else:
        game.inputs('96')
    row['ticks'] = (game.read('sTick')-tick)&65535
    row['after'] = screen(game,assets)
    check(92<=row['ticks']<=96,(name,row['ticks']))
    if name.endswith(('wailord','milotic','beacon','garden','stream')):
        check(row['before']!=row['after'],('frozen',name))
        game.shot(name+'-next')
    return row


def conversations(game,prefix):
    remaining = TALKS.copy()
    while remaining:
        candidates = {adjacent(p,key) for p in remaining for key in STEP} & FLOOR
        here = walk(game,candidates)
        key = next(key for key in STEP if adjacent(here,key) in remaining)
        p = adjacent(here,key)
        tag = remaining.pop(p)
        game.inputs(key+' 12 a 360')
        check(game.read('sLockFieldControls',True) and not game.read('sFieldMessageBoxMode',True),
              (p,tag,'not waiting for acknowledge'))
        check(location(game)==here,(tag,'moved'))
        game.shot(f'{prefix}-{tag}-{p[0]}-{p[1]}')
        game.inputs('b 60')
        check(not game.read('sLockFieldControls',True),(p,tag,'not closed'))


def interiors(game,prefix):
    for (x,y),tag in DOORS.items():
        walk(game,{(x,y+1)})
        game.inputs('u40 150')
        room = game.state()['map']
        check(room not in (WEST,EAST) and room&255==WEST,(tag,room))
        game.shot(prefix+'-inside-'+tag)
        game.inputs('d55 145')
        check(location(game)==(x,y+1),(tag,game.state()))


def route(path,output,report,source,lang,talk,doors):
    night = source is not None
    tag = ('moon' if night else 'sun') + ('-en' if lang else '-fr')
    assets = bank(tag.split('-')[0])
    sav = path/'fixture.sav'
    if night:
        sav.write_bytes(source.read_bytes())
    with closing(Game(path,output)) as game:
        if night:
            game.inputs(LOAD)
            check(game.state()['map']==1058,'use a checkpoint inside the final pavilion')
            game.inputs('d64 150')
        else:
            game.inputs(NEW)
        if game.state()['lang']!=lang:
            game.inputs('s 24 a 64 d d a b 190')
        check(game.state()['lang']==lang,tag)
        for label,point in TAGS:
            walk(game,{point})
            key = tag+'-'+label
            report[key] = landmark(game,key,assets)
            check(bool(report[key]['titles'])==night,('title count',tag))
        check(report[tag+'-dance']['music']!=report[tag+'-pier']['music'],'music zone')
        check(report[tag+'-return']['music']==report[tag+'-pier']['music'],'music return')
        if doors:
            interiors(game,tag)
        if talk:
            conversations(game,tag)
    print('PASS',tag,len(TAGS),'stops,',len(TALKS) if talk else 0,'conversations,',
          len(DOORS) if doors else 0,'doors',flush=True)


def archive(raw,bank):
    base = next(i*4096 for i in range(bank*14,bank*14+14) if struct.unpack_from('<H',raw,i*4096+4084)[0]==13)
    data = raw[base+2000:base+3968]
    check(zlib.crc32(data[4:])==struct.unpack_from('<I',data)[0],'archive CRC')
    return base,data


def migrate(path,output,source,expected):
    sav = path/'fixture.sav'
    raw = source.read_bytes()
    base,old = archive(raw,1)
    check(old[18]==0,'expected first-generation previous shore')
    sav.write_bytes(raw)
    with closing(Game(path,output)) as game:
        game.inputs(LOAD)
        check(location(game)==expected,(source,game.state()))
        game.shot('relocated-'+source.stem)
        screen(game,bank('sun'))
    check(sav.read_bytes()[:131072]==raw[:131072],'continue wrote to Flash')
    with closing(Game(path,output)) as game:
        game.inputs(LOAD)
        target = walk(game,{(47,34) if expected==DOCK else (76,22)})
        game.inputs(SAVE)
        check(game.state()['counter']==2,'migration save')
    _,new = archive(sav.read_bytes(),0)
    check(new[18]==1 and old[12:18]==new[12:18] and old[19:]==new[19:],'lost archive data')
    with closing(Game(path,output)) as game:
        game.inputs(LOAD)
        check(location(game)==target,(source,'repeat relocation',game.state()))
        screen(game,bank('sun'))
    # A future coast identifier stays protected even with a valid CRC and checksum.
    bad = bytearray(raw)
    bad[base+2018] = 2
    struct.pack_into('<I',bad,base+2000,zlib.crc32(bad[base+2004:base+3968]))
    total = sum(struct.unpack_from('<992I',bad,base))&0xffffffff
    struct.pack_into('<H',bad,base+4086,(total+(total>>16))&65535)
    sav.write_bytes(bad)
    with closing(Game(path,output)) as game:
        game.inputs('190 s a d a s 25')
        check(game.state()['page']==7 and game.state()['status']==2,game.state())
    check(sav.read_bytes()[:131072]==bad[:131072],'future shore overwritten')
    print('PASS old shore, save, cold restart, protected future version',source.stem,flush=True)


def grotto_landing(path,output,source):
    # An outdoor save from the previous layout, already on coast version 1.
    raw = source.read_bytes()
    sav = path/'fixture.sav'
    sav.write_bytes(raw)
    with closing(Game(path,output)) as game:
        game.inputs(LOAD)
        check(location(game)==(76,19),game.state())
        walk(game,{(70,31)})
        screen(game,bank('sun'))
    check(sav.read_bytes()==raw,'grotto relocation wrote to Flash')
    print('PASS gallery grotto relocation, walk to entrance, unchanged Flash',flush=True)


def run():
    parser = argparse.ArgumentParser()
    parser.add_argument('--night',type=Path,help='copy an English or French Moon victory in the pavilion')
    parser.add_argument('--legacy',type=Path,help='old west.sav and east.sav, saved once')
    parser.add_argument('--grotto-save',type=Path,help='daytime save on a former path at (75,27)')
    parser.add_argument('--talk',action='store_true')
    parser.add_argument('--doors',action='store_true')
    parser.add_argument('--only',choices=['sun','moon','legacy'])
    args = parser.parse_args()
    output = Path(tempfile.mkdtemp(prefix='coast-',dir=ROOT/'.local'))
    print(output,flush=True)
    report = dict(rom=sha256(ROM.read_bytes()).hexdigest())
    if args.grotto_save and args.only in (None,'legacy'):
        with tempfile.TemporaryDirectory(dir=output) as d:
            grotto_landing(Path(d),output,args.grotto_save)
    if args.legacy and args.only in (None,'legacy'):
        for label,point in [('west',DOCK),('east',(76,19))]:
            with tempfile.TemporaryDirectory(dir=output) as d:
                migrate(Path(d),output,args.legacy/(label+'.sav'),point)
    for name,source in [('sun',None),('moon',args.night)]:
        if (args.only and args.only!=name) or (name=='moon' and not source):
            continue
        for lang in [0,1]:
            with tempfile.TemporaryDirectory(dir=output) as d:
                route(Path(d),output,report,source,lang,args.talk,args.doors)
            (output/'report.json').write_text(json.dumps(report,indent=2)+'\n')


if __name__=='__main__':
    run()
