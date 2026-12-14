"""Build and verify both connected competition shores and their field events.

Run make coast after changing the pixel program under tools/coast.
The ordinary game target uses the checked-in banks, like any other game data.
"""
from collections import deque
from pathlib import Path
import json
import struct

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "pokeemerald/data"
W, H, SEAM = 105, 56, 58
DOCK = (47, 39)
DOORS = [(19,20,'RECEPTION'),(30,20,'STADIUM'),(45,20,'SELECTION'),(8,19,'SEVIPER'),
         (76,17,'TOWER'),(88,29,'ARENA'),(70,30,'RECORDS')]
SIGNS = [(21,21,'SignReception'),(28,21,'SignStadium'),(43,21,'SignSelection'),
         (11,21,'SignSeviper'),(54,21,'SignEast'),(74,19,'SignTower'),
         (84,31,'SignArena'),(67,31,'SignRecords'),(94,48,'Light'),(47,42,'Ferry')]
# Fixed anchors keep paths and approaches open even when the camera changes map.
# At most 15 NPCs may be visible together in addition to the player.
CAST = [
    (45,39,'SAILOR','FACE_RIGHT','Pier'),(51,38,'WOMAN_2','FACE_LEFT','Guide'),
    (40,38,'FISHERMAN','FACE_DOWN','Spout'),(54,39,'BOY_1','LOOK_AROUND','Spout'),
    (40,32,'GIRL_2','FACE_RIGHT','Statue'),(53,32,'MAN_3','FACE_LEFT','Statue'),
    (27,21,'BOY_2','FACE_RIGHT','Fan'),(26,21,'GIRL_1','FACE_RIGHT','Cheers'),
    (25,21,'WOMAN_3','FACE_RIGHT','Supporter'),(24,21,'RICH_BOY','FACE_RIGHT','Levels'),
    (32,21,'MAN_2','FACE_LEFT','Rules'),(35,23,'YOUNGSTER','LOOK_AROUND','Race'),
    (20,23,'WOMAN_1','FACE_LEFT','Welcome'),(46,21,'EXPERT_F','FACE_DOWN','Team'),
    (10,24,'SKITTY','LOOK_AROUND','Purr'),(6,21,'GENTLEMAN','FACE_RIGHT','Pike'),
    (22,38,'COOK','FACE_DOWN','Drinks'),(18,39,'BEAUTY','ROTATE_CLOCKWISE','Dance'),
    (25,39,'GIRL_3','WALK_IN_PLACE_LEFT','Dance'),(20,42,'YOUNGSTER','FACE_UP','Cheers'),
    (22,42,'MAN_1','FACE_UP','Lagoon'),(23,42,'PICNICKER','FACE_UP','Dance'),
    (16,37,'TUBER_F','FACE_LEFT','Spout'),(26,36,'TUBER_M','FACE_LEFT','Dance'),
    (29,27,'PIKACHU','LOOK_AROUND','Spark'),(44,10,'HIKER','FACE_RIGHT','Brook'),
    (65,21,'WOMAN_4','FACE_LEFT','EastGuide'),(74,23,'MAN_1','LOOK_AROUND','BookGuide'),
    (78,20,'EXPERT_M','FACE_LEFT','TowerGuide'),(80,23,'CAMPER','FACE_RIGHT','FreeGuide'),
    (72,32,'MAN_4','FACE_LEFT','Fan'),(89,36,'BLACK_BELT','FACE_UP','Spar'),
    (86,36,'GIRL_3','FACE_UP','Spar'),(90,36,'BOY_1','FACE_UP','Cheers'),
    (96,33,'EXPERT_F','FACE_LEFT','FreeGuide'),(92,15,'GENTLEMAN','FACE_DOWN','Vista'),
    (90,46,'SAILOR','FACE_RIGHT','Lagoon'),(62,14,'AZUMARILL','LOOK_AROUND','Splash')
]


def write(path, raw):
    if isinstance(raw,str):
        raw=raw.encode()
    if not path.exists() or path.read_bytes()!=raw:
        path.write_bytes(raw)


def neighbours(x,y):
    return [(x-1,y),(x+1,y),(x,y-1),(x,y+1)]


def generate():
    floor=list(struct.unpack('<5880H',(ROOT/'build/coast/collision.bin').read_bytes()))
    def path(x,y):
        return 0<=x<W and 0<=y<H and not floor[y*W+x]&0x400
    def pave(x,y):
        if not path(x,y):
            floor[y*W+x]=0x305e

    # Both sides of the fountain, both boardwalks and the lighthouse railing.
    for y in range(22,35):
        for x in (38,56):pave(x,y)
    for x in range(38,57):pave(x,34)
    for y in (40,41):pave(47,y)
    for x in range(8,77):pave(x,22)
    for y in range(18,22):pave(76,y)
    for y in range(23,33):pave(66,y)
    for y in range(30,33):pave(88,y)
    for x in range(66,71):pave(x,32)
    for y in range(23,30):pave(8,y)
    for x in range(8,39):pave(x,29)
    for x in range(89,95):pave(x,49)
    for y in range(46,50):pave(92,y)
    for i,j in [(24,36),(37,11),(38,11),(65,20),(74,20),(75,20)]:
        pave(i,j)
    for x,y,*_ in CAST:pave(x,y)
    for x,y,_ in SIGNS:floor[y*W+x]=0x403
    doorIds=[0x7fc,0x68a,0x663,0x3ea,0x729,0x691,0x3354]
    for (x,y,_),k in zip(DOORS,doorIds):
        assert floor[y*W+x]==k,(x,y,hex(floor[y*W+x]))
        pave(x,y+1)
    people={(x,y) for x,y,*_ in CAST}
    excluded=people|{(x,y) for x,y,_ in SIGNS+DOORS}
    assert len(excluded)==len(CAST)+len(SIGNS)+len(DOORS)
    visit={DOCK}
    q=deque([DOCK])
    while q:
        for p in neighbours(*q.popleft()):
            if p not in visit and p not in excluded and path(*p):
                visit.add(p)
                q.append(p)
    for x,y,name in DOORS:assert (x,y+1) in visit,('door',x,y,name)
    for x,y,*tag in CAST+SIGNS:assert visit.intersection(neighbours(x,y)),('isolated',x,y,tag)
    for i,j in [(47,34),(38,28),(56,27),(52,11),(94,49),(21,40),(92,16),(8,29),(76,19)]:
        assert (i,j) in visit,('route',i,j)
    # Seal isolated, non-playable bits of lawn beyond the shoreline.
    for y in range(H):
        for x in range(W):
            if path(x,y) and (x,y) not in visit and (x,y) not in excluded:floor[y*W+x]=0x401
    peak=max(sum(abs(i-x)<=9 and abs(j-y)<=8 for i,j in people) for x,y in visit)
    assert peak<=15,peak
    indices=DATA/'layouts/layouts.json'
    layouts=json.loads(indices.read_text())
    for key,start,width in [('EbtIsland',0,SEAM),('EbtEast',SEAM,W-SEAM)]:
        layout=next(l for l in layouts['layouts'] if l['name']==key+'_Layout')
        assert layout['width']==width
        layout['height']=H
        for_row=[floor[y*W+x] for y in range(H) for x in range(start,start+width)]
        write(DATA/'layouts'/key/'map.bin',struct.pack('<%dH'%len(for_row),*for_row))
        path_json=DATA/'maps'/key/'map.json'
        desc=json.loads(path_json.read_text())
        def local(x):
            return start<=x<start+width
        desc['warp_events']=[dict(x=x-start,y=y,elevation=0,dest_map='MAP_EBT_'+name,dest_warp_id='0')
                             for x,y,name in DOORS if local(x)]
        desc['bg_events']=[dict(type="sign",x=x-start,y=y,elevation=0,
                                player_facing_dir="BG_EVENT_PLAYER_FACING_ANY",script='Ebt_'+name)
                           for x,y,name in SIGNS if local(x)]
        desc['object_events']=[dict(graphics_id='OBJ_EVENT_GFX_'+gfx,x=x-start,y=y,elevation=0,
                                    movement_type='MOVEMENT_TYPE_'+move,movement_range_x=1,movement_range_y=1,
                                    trainer_type='TRAINER_TYPE_NONE',trainer_sight_or_berry_tree_id='0',
                                    script='Ebt_'+script,flag='0')
                               for x,y,gfx,move,script in CAST if local(x)]
        write(path_json,json.dumps(desc,indent=2)+'\n')
    write(indices,json.dumps(layouts,indent=2)+'\n')
    banks = ['confetti.bin'] + [f'{route}.{kind}.bin' for route in ('sun', 'moon')
                                for kind in ('tiles', 'pal', 'index')]
    target = DATA / 'ebt/coast'
    target.mkdir(parents=True, exist_ok=True)
    for name in banks:
        write(target / name, (ROOT / 'build/coast' / name).read_bytes())
    print('Coast:',len(visit),'reachable cells,',len(DOORS),'doors,',len(people),'visitors, peak',peak)


if __name__=='__main__':
    generate()
