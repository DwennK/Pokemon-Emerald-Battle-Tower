"""Real mGBA journey. All actions are keypad input; bus reads check state and results."""
from contextlib import closing
from itertools import combinations
from functools import lru_cache
import sys
import time
from rental import *
from routes import STADIUM


EMPTY_MON = bytes(85) + bytes([255]) + bytes(14)  # MAIL_NONE


def address(name):
    return SYMS[name][0]


def half(raw, offset):
    return int.from_bytes(raw[offset:offset+2], 'little')


def session(game):
    b = game.block("gEbtSeries",64)
    return dict(locked=list(struct.iter_unpack('<HH',b[:24])), encounter=int.from_bytes(b[24:28],'little'),
                rival=half(b,28), mode=b[32], route=b[33], rule=b[34], division=b[35], won=b[36],
                credits=b[37], phase=b[38], order=list(b[40:43]), count=b[48], side=b[49], row=b[50],
                skill=b[51], venue=b[52], length=b[53], active=b[54], perfect=b[55], turns=half(b,60),
                outcome=b[62], faints=b[63])


class Journey(Game):
    def __init__(self, path, output):
        self.commands = []
        self.report = dict(rom=sha256(ROM.read_bytes()).hexdigest(),samples={},matches=[])
        self.trace = {}
        self.current = {}
        self.print_log = False
        super().__init__(path,output)

    def inputs(self, sequence):
        if sequence:
            self.commands.append(sequence)
            super().inputs(sequence)

    def capture(self, name, sequence=""):
        self.inputs(sequence)
        if name in self.report['samples']:
            return
        row = self.shot(name)
        row.update(desk(self),heap=heap(self))
        self.report['samples'][name] = row

    def flush(self, dest='report'):
        self.report['commands'] = ' '.join(self.commands)
        (self.output/(dest+'.json')).write_text(json.dumps(self.report,indent=2))

    def cursor(self, field, target):
        pos = self.read(field,True)
        keys = []
        if (pos ^ target)&1:
            keys.append('r' if target&1 else 'l')
        if (pos ^ target)&2:
            keys.append('d' if target&2 else 'u')
        self.inputs(' '.join(keys+['a']))

    def position(self, target):
        start = desk(self)['slot']
        self.inputs('d '*((target-start)%6))

    def item(self, slot, key):
        self.position(slot)
        self.inputs('a d a')
        gear = c.gear()
        pos = list(gear).index(key)
        group = gear[key][2]
        current = desk(self)['gear']
        idx = list(gear.values())[current][2]
        if idx != group:
            self.inputs(('y '*((group-idx)%7)) if (group-idx)%7<=3 else ('x '*((idx-group)%7)))
        delta = pos - desk(self)['gear']
        self.inputs(('d ' if delta>0 else 'u ')*abs(delta)+'a')
        state = desk(self)
        check(state['scene']==3 and draft(self,state['rule'])[slot][1]==g.items[key], (slot,key,state))

    def enter(self, team):
        self.inputs('a')
        state = desk(self)
        if state['scene'] == 0:
            roster(self,[k for k,item in team],state['rule'])
            for slot,(_,key) in enumerate(team):
                if key != 'NONE':
                    self.item(slot,key)
        self.inputs('s a 16')
        check(desk(self)['scene']==12,desk(self))

    def order(self, indices):
        self.inputs('a')
        check(desk(self)['scene']==13,desk(self))
        for pos in indices:
            delta = pos - session(self)['row']
            self.inputs(('d ' if delta>0 else 'u ')*abs(delta)+'a')
        self.inputs('s')
        check(desk(self)['scene']==14,(desk(self),session(self)))

    def begin(self):
        before = session(self)
        self.current = dict(rival=before['rival'], mode=before['mode'], skill=before['skill'],
            order=before['order'], locked=before['locked'], at=len(self.commands),
            frame=int(self.reply('p')[-1]), seed=self.read("gRngValue"), wonBefore=before['won'], creditsBefore=before['credits'], actions=[])
        self.report['matches'].append(self.current)
        self.inputs("a 140")
        check(session(self)['active'] and self.state()['party']==3, session(self))
        self.current.update(heap=heap(self),flags=self.read('gBattleTypeFlags'))
        check((self.current['flags'] & 0x109)==0x108, self.current['flags'])
        for which in ('gPlayerParty','gEnemyParty'):
            raw = self.block(which)
            check(len(raw)==600 and raw[300:] == EMPTY_MON * 3,'non-empty bench')
            party = [decoded(raw[n*100:n*100+100]) for n in range(3)]
            check(all(m['hp']==m['stats'][0] and not m['status'] for m in party), 'initial status')
            if which == 'gPlayerParty':
                self.current['player'] = party
                for m, index in zip(party,before['order']):
                    s, item = before['locked'][index]
                    key = g.dex[(s-1)%386]
                    check(m==expected(key,kits()[key],before['rule'],item),(key,m))
        self.trace.clear()

    def control(self):
        cb = self.read(address("gMain")+4) & ~1
        if cb == address('CB2_Desk'):
            return "end"
        if cb == address("CB2_UpdatePartyMenu"):
            tasks = self.block("gTasks")
            active = {int.from_bytes(tasks[i:i+4],'little') & ~1 for i in range(0,len(tasks),40) if tasks[i+4]}
            if address('Task_HandleChooseMonInput') in active:
                return 'party'
            if address('Task_HandleSelectionMenuInput') in active:
                return 'send'
            return 'partyOther'
        if cb == address("BattleMainCB2"):
            ptr = self.read("gBattlerControllerFuncs") & ~1
            if ptr == address("HandleInputChooseAction"):
                return 'action'
            if ptr == address("HandleInputChooseMove"):
                return 'move'
            if ptr == address('PlayerHandleYesNoInput'):
                return 'yesNo'
            if ptr == address('HandleInputChooseTarget'):
                return 'target'
        return 'text'

    def wait(self, target='action', limit=520):
        for i in range(limit):
            mode = self.control()
            if mode==target:
                return
            check(mode in ('text','partyOther'),(mode,target))
            self.inputs("b9 3")
        raise RuntimeError(("timeout",target))

    def visible(self):
        own = self.block("gBattleMons",88)
        # Read only the opponent's public species, types and rounded HP gauge.
        addr = address('gBattleMons')+88
        foe = self.read(addr)&65535
        types = tuple(self.block(addr+33,2))
        hp = self.read(addr+40)&65535
        maxhp = self.read(addr+44)&65535
        return dict(own=half(own,0), hp=half(own,40), maxhp=half(own,44), types=tuple(own[33:35]),
            item=half(own,46), moves=struct.unpack_from('<4H',own,12), pp=tuple(own[36:40]), foe=foe,
            opponent=types, bar=(48*hp+maxhp-1)//max(1,maxhp),
            stats=struct.unpack_from('<5H',own,2), level=own[42], ability=own[32],
            iv=struct.unpack_from('<I',own,20)[0], stages=tuple(own[24:32]),
            status=struct.unpack_from('<I',own,76)[0], weather=self.read('gBattleWeather')&255,
            foeLevel=self.read(addr+42,True), foeStages=tuple(self.block(addr+24,8)),
            condition=(lambda v:(v&248)|int(bool(v&7)))(self.read(addr+76)),
            lastShown=self.read(address('gLastPrintedMoves')+2)&65535)

    def reserve(self):
        # Menu entry has physically reordered gPlayerParty for display.
        # Applying the original battle indices here maps each member twice.
        party = self.block("gPlayerParty",300)
        for i in (1,2):
            if half(party,i*100 + 86):
                return i
        raise RuntimeError(("no conscious reserve",self.output))

    def play(self, policy=None, captures=False, limit=27000):
        policy = policy or basic
        last = ''
        loops = 0
        stalls = 0
        for step in range(limit):
            mode = self.control()
            loops = loops+1 if last==mode else 0
            last = mode
            if mode == "end":
                self.inputs("38")
                r = session(self)
                check(desk(self)['scene']==15 and self.state()['party']==0, (desk(self),r))
                check(self.block("gPlayerParty") == self.block("gEnemyParty") == EMPTY_MON * 6, 'team leak')
                check(self.current['locked']==r['locked'],'changed locked members')
                self.current.update(outcome=r['outcome'], turns=r['turns'], fainted=r['faints'],
                                    won=r['won'], credits=r['credits'], end=len(self.commands), resultHeap=heap(self),
                                    endSeed=self.read("gRngValue"), endFrame=int(self.reply('p')[-1]),
                                    opponentOrder=list(self.block(address('gEbtSeries')+44,3)))
                if captures:
                    self.capture('result-'+str(r['outcome']))
                return r['outcome']
            if loops > (520 if mode=='text' else 24):
                break
            if mode=='action':
                if captures:
                    self.capture('action')
                self.cursor("gActionSelectionCursor",0)
            elif mode=='move':
                if captures:
                    self.capture('moves')
                v = self.visible()
                choice = policy(v,self.current['actions'])
                if self.print_log:
                    print('turn',v,choice,flush=True)
                self.current['actions'].append([v['own'],v['hp'],v['foe'],v['bar'],v['moves'][choice]])
                self.cursor('gMoveSelectionCursor',choice)
                if len(self.current['actions'])>180:
                    break
            elif mode=='party':
                if captures:
                    self.capture("replacement")
                slot = self.read(address('gPartyMenu')+9,True)
                target = self.reserve()
                if slot!=target:
                    self.inputs("d" if slot < target else "u")
                else:
                    self.inputs("a")
            elif mode in ('target','send','partyOther'):
                self.inputs("a")
            elif mode=='yesNo':
                self.inputs("b")
            else:
                self.inputs("b9 3")
        self.capture("blocked")
        self.flush('blocked')
        raise RuntimeError(("driver timeout",last,loops,session(self),self.output))


@lru_cache(maxsize=1)
def kits():
    return c.kits()


@lru_cache(maxsize=1)
def chart():
    return [[int(value) for value in row.split(',')] for row in
            (g.OUT/'chart.h').read_text().split(' = {{')[1].split('}};')[0].split('},{')]


MOVE_KEY = {v:k for k,v in g.moves.items()}
SPECIES = {v:k for k,v in g.species.items()}


def basic(v, history):
    # The player has to respect their own Choice Band even when the opponent
    # switches. A rejected move would simply reopen the native menu.
    if v['item']==g.items['CHOICE_BAND'] and history and history[-1][0]==v['own']:
        number=history[-1][-1]
        if number in v['moves'] and v['pp'][v['moves'].index(number)]:
            return v['moves'].index(number)
    options = []
    for i, move in enumerate(v['moves']):
        if not move or not v['pp'][i]:
            continue
        key = MOVE_KEY[move]
        data = g.move_info[key]
        power = int(g.field(data,'power'))
        typ = g.types[g.field(data,'type')[5:]]
        acc = int(g.field(data,'accuracy')) or 100
        if key == 'RETURN':
            power = 102
        if key == 'HIDDEN_POWER':
            typ = 15 if 13 in v['types'] else 12
            power = 70
        if key in ['DOUBLE_KICK','BONEMERANG','TWINEEDLE']:
            power *= 2
        if key in ['EXPLOSION','SELF_DESTRUCT','SOLAR_BEAM']:
            power = 0
        if key == 'FAKE_OUT' and history and history[-1][0]==v['own']:
            continue
        score = 1 if not power else power*acc/100
        if typ in v['types']:
            score *= 1.5
        for t in set(v["opponent"]):
            score *= chart()[typ][t] / 4
        if key == 'QUICK_ATTACK' and v['bar']<7:
            score *= 4
        if len(history)>=2 and history[-2:]==[[v['own'],v['hp'],v['foe'],v['bar'],move]]*2:
            score = -1
        options.append((score,-i))
    return -max(options)[1] if options else 0


def members(text):
    return [(part.split(':')[0], (part.split(':')+['NONE'])[1]) for part in text.split()]


PILOT = members('PIKACHU:LIGHT_BALL STARYU:SITRUS_BERRY ABRA:TWISTED_SPOON TREECKO:MIRACLE_SEED GEODUDE:LEFTOVERS TAILLOW:SILK_SCARF')


def demo():
    output = Path(tempfile.mkdtemp(prefix='battle-',dir=ROOT/'.local'))
    print(output,flush=True)
    with tempfile.TemporaryDirectory(dir=output) as temp, closing(Journey(Path(temp),output)) as game:
        game.inputs(BOOT + ' s 24 a 64 y d d a b 190 ' + STADIUM)
        game.capture('cup')
        game.enter(PILOT)
        game.capture('brief')
        game.order([0,3,4])
        game.capture('vs')
        game.begin()
        game.print_log = True
        outcome = game.play(captures=True)
        game.flush()
        print('Outcome',outcome,'elapsed frames',game.reply('p')[-1])


if __name__ == "__main__":
    demo()
