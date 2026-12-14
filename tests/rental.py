"""Black-box controls plus read-only checks of native party and UI state."""
from contextlib import closing
from itertools import permutations
import sys
from island import ROOT, ROM, SYMS, Game, check, sha256, struct, tempfile, Path, json
sys.path.insert(0, str(ROOT / "tools"))
import gen3 as g
import catalog as c

BOOT = '170 s a a r a r r r r a l l l a d l l a s a 160'
ORDERS = list(permutations(range(4)))


def decoded(mon):
    pid, ot = struct.unpack_from('<II', mon)
    logical = [None] * 4
    plain = struct.pack('<12I', *(x ^ pid ^ ot for x in struct.unpack_from('<12I', mon, 32)))
    check(sum(struct.unpack('<24H', plain)) & 65535 == struct.unpack_from('<H', mon, 28)[0], "checksum")
    for pos, index in enumerate(ORDERS[pid % 24]):
        logical[index] = plain[pos * 12:pos * 12 + 12]
    base, moves, ev, misc = logical
    bits, = struct.unpack_from('<I', misc, 4)
    return dict(species=int.from_bytes(base[:2], 'little'), item=int.from_bytes(base[2:4], 'little'),
                pid=pid, ot=ot, ability=bits >> 31, nature=pid % 25, iv=[bits >> 5*i & 31 for i in range(6)],
                ev=list(ev[:6]), moves=list(struct.unpack_from('<4H', moves)), pp=list(moves[8:]),
                ppUp=base[8], friendship=base[9], level=mon[84], hp=int.from_bytes(mon[86:88],'little'),
                stats=list(struct.unpack_from('<6H', mon, 88)), status=int.from_bytes(mon[80:84],'little'))


def expected(key, kit, rule, item=0):
    s = c.rental(key, c.CUPS["rules"][rule - 1], kit)
    stats = []
    level = s['level']
    for i, v in enumerate(g.stats(key)):
        z = (2*v + s['iv'][i] + s['ev'][i]//4)*level//100
        if not i:
            stats.append(1 if key == 'SHEDINJA' else z + level + 10)
        else:
            adjustment = int(s['nature']//5 + 1 == i) - int(s['nature']%5 + 1 == i)
            stats.append((z+5)*(10+adjustment)//10)
    pp = [int(g.field(g.move_info[m], 'pp')) for m in kit[-1]]
    s.update(hp=stats[0], stats=stats, pp=pp+[0]*(4-len(pp)), item=item, status=0,
             ot=0x45425401, ppUp=0, friendship=255)
    s['ev'] = list(s['ev'])
    del s['id'], s['rule']
    return s


def desk(game):
    b = game.block("gEbtDesk", 32)
    return dict(scene=b[0], rule=b[1], slot=b[2], cursor=b[3], move=b[4], page=b[5], gear=b[6],
                pos=int.from_bytes(b[16:18],'little'), count=int.from_bytes(b[18:20],'little'),
                number=int.from_bytes(b[20:22],'little'))


def draft(game, rule=1):
    return list(struct.iter_unpack('<HH', game.block(SYMS['gEbtDrafts'][0]+(rule-1)*24, 24)))


def heap(game):
    return int(game.reply('h %x %x' % SYMS['gHeap'])[1])


def choose_number(game, number):
    state = desk(game)
    numbers = list(struct.unpack('<%dH' % state['count'], game.block(SYMS['gEbtDesk'][0]+32, state['count']*2)))
    delta = numbers.index(number) - state['pos']
    page, step = ('y', 'd') if delta > 0 else ('x', 'u')
    game.inputs((page+' ')*(abs(delta)//6) + (step+' ')*(abs(delta)%6))
    check(desk(game)['number'] == number, (number, desk(game)))


def roster(game, members, rule=1):
    for k in members:
        choose_number(game, g.dex.index(k)+1)
        game.inputs('a a')
    check([n for n,_ in draft(game, rule)] == [(rule-1)*386 + g.dex.index(k)+1 for k in members], draft(game, rule))


def run():
    output = Path(tempfile.mkdtemp(prefix="rental-", dir=ROOT/".local"))
    print(output, flush=True)
    kit = c.kits()
    low = [k for k in g.dex if k in kit and c.approved(k, c.CUPS["rules"][0])]
    report = {"rom": sha256(ROM.read_bytes()).hexdigest(), "samples": {}, "checked": []}
    with tempfile.TemporaryDirectory(dir=output) as tmp, closing(Game(Path(tmp), output)) as game:
        def shot(name, inputs, scene=None, **fields):
            row = game.shot(name, inputs)
            row.update(desk(game), heap=heap(game))
            report["samples"][name] = row
            if scene is not None:
                fields["scene"] = scene
            check(all(row[k] == v for k,v in fields.items()), (name,fields,row))
        game.inputs(BOOT)
        base = heap(game)
        shot('list','t 84',0,count=len(low),number=1)
        shot('incomplete','s s',10)
        shot('filters','a b t d d l',1)
        shot('empty','s',0,count=0)
        shot('all','t d d l s',0,count=386)
        shot('last','u',0,number=386)
        shot('excluded','a',10)
        shot('255','a d '+'y '*42+'d d',0,number=255)
        shot('256','d',0,number=256)
        shot('secondary','t d '+'r '*4+'s',0)
        check(game.read(SYMS['gEbtDesk'][0]+32)&65535 == 1, 'Bulbasaur second type')
        shot('alphabet','t u u a d d r s',0,count=len(low))
        all_names = [a for _,a,_ in c.names()]
        alpha = [g.dex.index(k)+1 for k in low]
        alpha.sort(key=lambda i:c.alpha(all_names[i-1]))
        check(list(struct.unpack('<%dH'%len(low),game.block(SYMS['gEbtDesk'][0]+32,len(low)*2))) == alpha,'FR order')
        game.inputs('t d d d a s')
        choose_number(game,1)
        shot('identity','a',2,page=0)
        shot('stats','y',2,page=1)
        shot('moves','y d',2,page=2,move=1)
        game.inputs('b')
        for index, key in enumerate(low):
            game.inputs(('d ' if index else '')+'a y')
            actual = decoded(game.block('sSample'))
            target = expected(key,kit[key],1)
            check(actual == target,(key,{k:(actual[k],v) for k,v in target.items() if actual[k]!=v}))
            report['checked'].append(key)
            game.inputs('b')
        game.inputs('d')
        check(desk(game)['pos']==0,'wrap')
        selected = ['BULBASAUR','CHARMANDER','SQUIRTLE','PIKACHU','RATTATA','CUBONE']
        roster(game,selected)
        shot('six','',3,slot=5)
        shot('actions','a',4)
        shot('gear','d a d',5,gear=1)
        shot('equipped','a',3)
        check(draft(game)[5][1] == 200,'item')
        shot('swap-cancel','d a d a d a',8)
        prior = draft(game)
        game.inputs('b')
        check(prior == draft(game),'cancelled swap')
        shot('swap','a l a',3)
        check(draft(game)[0][1] == 200 and not draft(game)[5][1], 'swap')
        shot('wrong-item','a d a x x a',10)
        check(draft(game)[0][1]==200, 'atomic')
        shot('unequip','a y a',3)
        check(not draft(game)[0][1], 'unequip')
        game.inputs('a d d a d a')
        check(draft(game)[0][0] == 4 and draft(game)[1][0]==1,'reorder')
        game.inputs('a u a b b')
        check(draft(game)[1][0]==1,'cancelled deletion')
        shot('remove','a u a l a',3)
        check(not draft(game)[1][0], 'removed')
        shot('target','a',0)
        choose_number(game,1)
        game.inputs('a a a d d d a')
        choose_number(game,16)
        shot('ask-replace','a a',8)
        shot('replaced','l a',3)
        check(draft(game)[1][0]==16,'replacement')
        shot('ready','s',9)
        shot('return','a 150')
        check(heap(game)==base,'field heap not restored')
        shot('reopen','t 75',0,number=16)
        for i in range(4):
            game.inputs('b 120 t 80')
            check(heap(game)==report["samples"]["reopen"]["heap"], 'heap after reentry')
        shot('fast','d180 25',0)
        check(desk(game)['number'] != 16,'fast scroll')
        shot('field','b 120 u30 20')
        check(game.state()['y'] < 39, 'movement')
        check(heap(game)==base, 'final heap')
    for rule in (2,3,4):
        with tempfile.TemporaryDirectory(dir=output) as tmp, closing(Game(Path(tmp),output)) as game:
            group = [k for k in g.dex if c.approved(k,c.CUPS["rules"][rule-1])]
            shot('list-%d'%rule,BOOT+' t 84 s ' + 'y '*(rule-1)+'b',0,rule=rule,count=len(group))
            for i,key in enumerate(group):
                game.inputs(('d ' if i else '')+'a y')
                actual=decoded(game.block('sSample'))
                target=expected(key,kit[key],rule)
                check(actual==target,(rule,key,{k:(actual[k],v) for k,v in target.items() if actual[k]!=v}))
                report['checked'].append(str(rule)+'/'+key)
                if rule==4 and (len(kit[key][-1])<4 or key in ('DEOXYS','SHEDINJA','WOBBUFFET','NIDORAN_F')):
                    shot('short-'+key,'y u',2,page=2,move=len(kit[key][-1])-1)
                game.inputs('b')
            game.inputs('d')
            check(desk(game)['pos']==0,'wrap')
            print("PASS: rule",rule,len(group),"cards",flush=True)
    with tempfile.TemporaryDirectory(dir=output) as tmp, closing(Game(Path(tmp),output)) as game:
        shot('en-list',BOOT.replace("s a a","s d a a")+' t 80',0,lang=1)
        shot('en-card','a',2,lang=1)
        shot('en-stats','y',2,lang=1)
        shot('en-moves','y u',2,lang=1)
        shot('en-filter','b t',1,lang=1)
        shot('en-gear','b a a s a d a y y',5,lang=1)
    (output/'report.json').write_text(json.dumps(report,indent=2))
    print("PASS:",len(report['samples']),"screens,",len(report["checked"]),"full card/engine checks")


if __name__ == "__main__":
    run()
