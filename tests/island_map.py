"""Exercise the island shortcuts with real GBA inputs, on disposable Flash only."""
from argparse import ArgumentParser
from contextlib import closing
from pathlib import Path
import tempfile

from battle import Journey, PILOT, ROOT, SYMS, check, desk, heap, session
from coast import LOAD, NEW, bank, location, screen, walk
from outcomes import forfeit
from postgame import LABELS, MINT, SAND, field, lcd

MAP = 36
# Direction from the previous stop, destination index, actual existing service.
STOPS = [
    ('stadium', '', 0, 11), ('mine', 'r', 1, 0), ('tower', 'r', 2, 30),
    ('gallery', 'd', 4, 27), ('dojo', 'r', 3, 26), ('ferry', 'd', 5, 32),
    ('desk', 'l l', 6, 35), ('pavilion', 'l', 7, 31)
]


def expect(game, scene, commands=''):
    game.inputs(commands)
    check(game.state()['cb'] == SYMS['CB2_Desk'][0] and desk(game)['scene'] == scene,
          (commands, scene, desk(game), game.state()))


def check_map(game, destination, route):
    expect(game, MAP)
    check(game.block('gEbtDesk')[804:806] == bytes([destination, 0]), 'wrong cursor')
    raw = (ROOT/'game/data/ebt/stage/island_map.bin').read_bytes()
    base = 896 + route*(480+240*112)
    check(game.block(0x6008000, 240*112) == raw[base+480:base+480+240*112], 'landscape')
    check(game.block(0x600f000, 896) == raw[:896], 'tilemap')
    normal = game.block('gPlttBufferUnfaded', 512)
    lit = game.block('gPlttBufferFaded', 512)
    check(normal[32:] == raw[base:base+480], 'route palette')
    changed = [i for i in range(8) if normal[256+32*i:288+32*i] != lit[256+32*i:288+32*i]]
    check(changed == [destination], ('highlight', changed, destination))


def totals(game, language, name):
    archive = game.block(game.archive_address(),1968)
    route = archive[16]
    def won(i):
        offset = 162 + (route*20+i)*8
        return any(archive[offset:offset+2])
    frame = lcd(game)
    if name in ('tower', 'stadium'):
        numbers = range(10,18) if name == 'tower' else range(10)
        value = str(sum(map(won,numbers))) + '/' + str(len(numbers))
        field(frame, 202,114,31,SAND,value)
        if name == 'tower':
            key = 'MAP_LEAGUE_WON' if won(18) else 'MAP_LEAGUE_LOCK' if not all(map(won,numbers)) else 'MAP_LEAGUE_OPEN'
            field(frame,9,129,140,MINT,LABELS[key][language],align_right=False)
    elif name in ('gallery','mine'):
        value = (str(sum(map(won,range(20)))) + '/20' if name == 'gallery' else
                 str(sum(bool(archive[i]) for i in range(528,1968,36))) + '/40')
        field(frame,198,129,35,SAND,value)
    elif name == 'pavilion':
        key = 'MAP_FINAL_WON' if won(19) else 'MAP_AVAILABLE' if all(map(won,range(19))) else 'MAP_CLOSED'
        field(frame,130,129,103,SAND,LABELS[key][language])


def browse(game, tag, language, night):
    if game.state()['lang'] != language:
        game.inputs('s 24 a 64 d d a b 190')
    check(game.state()['lang'] == language,tag)
    start = location(game)
    archive = game.block(game.archive_address(),1968)
    drafts = game.block('gEbtDrafts')
    game.capture(tag+'-menu','s 24')
    game.inputs('y 85')
    free = heap(game)
    for name, direction, number, target in STOPS:
        game.capture(tag+'-'+name, direction)
        check_map(game,number,night)
        totals(game,language,name)
        expect(game,target,'a')
        if name == 'pavilion' and not night:
            expect(game, MAP, 'a')  # cannot pass the locked gate
        elif name == 'ferry' and not night:
            expect(game, MAP, 'r a')
        else:
            expect(game, MAP, 'b')
        check_map(game,number,night)
        check(heap(game) == free, ('heap leak',name))
    game.inputs('b 160')
    check(location(game) == start,'moved after map')
    screen(game,bank('moon' if night else 'sun'))
    check(game.block(game.archive_address(),1968) == archive and
          game.block('gEbtDrafts') == drafts, 'browsing wrote progression or teams')
    # Short presses and repeated in-place entry. The arrow must stay at the same door.
    game.inputs('y 80 r2 2 r2 2')
    for _ in range(8):
        expect(game,11,'a2 3')
        expect(game,MAP,'b2 3')
    check_map(game,0,night)
    check(heap(game)==free, 'repeated entry leak')
    game.inputs('y 160')
    check(location(game)==start, 'R exit')
    print('PASS', tag, '8 gates, heap free',free,flush=True)


def battles(path, output):
    with closing(Journey(path,output)) as game:
        game.inputs(NEW+' y 80 r r r a')
        expect(game,26)
        archive = game.block(game.archive_address(),1968)
        game.inputs('s')
        expect(game,0)
        # The dojo has a separate Start shortcut. Return to its lobby and
        # use the same registration helper as the official competition.
        game.inputs('b b d d d d')
        expect(game,26)
        game.enter(PILOT)
        game.order([0,3,4])
        game.begin()
        check(forfeit(game)==4, 'free result')
        expect(game,MAP,'a b 20')
        check_map(game,3,0)
        check(game.block(game.archive_address(),1968)==archive,'free match changed official book')
        expect(game,11,'u l l a')
        game.enter(PILOT)
        before = session(game)
        expect(game,21,'s l a 500')
        game.capture('suspended')
    with closing(Journey(path,output)) as game:
        expect(game,12,LOAD)
        after = session(game)
        for key in ('locked','rival','credits','won','mode','route','length','encounter'):
            check(after[key] == before[key],key)
        game.capture('resumed')
        expect(game,11,'b l a b')
        game.inputs('b 180')
        check(location(game)==(47,39),'suspended location')
        expect(game,MAP,'y 80')
        check_map(game,0,0)
    print('PASS dojo battle, neutral records, cup suspension and cold restart',flush=True)


def run(campaign):
    output = Path(tempfile.mkdtemp(prefix='island-map-',dir=ROOT/'.local'))
    print(output,flush=True)
    for language, code in enumerate(('fr','en')):
        with tempfile.TemporaryDirectory(dir=output) as tmp, closing(Journey(Path(tmp),output)) as game:
            game.inputs(NEW)
            if language:
                walk(game,{(76,18)})
            browse(game,'sun-'+code,language,0)
        if campaign:
            for index in (14,17,18,39):
                tag = f'{index}-{code}'
                with tempfile.TemporaryDirectory(dir=output) as tmp:
                    sav = Path(tmp)/'fixture.sav'
                    raw = (campaign/f'{index:02}/award.sav').read_bytes()
                    sav.write_bytes(raw)
                    with closing(Journey(Path(tmp),output)) as game:
                        game.inputs(LOAD)
                        inside = game.state()['map']
                        game.inputs('y 50')
                        check(game.state()['map']==inside and game.state()['cb']==SYMS['CB2_Overworld'][0],'indoor R')
                        if index == 39:
                            game.inputs('d64 150')
                            browse(game,'moon-'+code,language,1)
                            game.inputs('y 85 d a l a 15')
                            check_map(game,5,0)
                            game.inputs('b 160')
                            screen(game,bank('sun'))
                        else:
                            game.inputs('r23 16 d47 155')
                            location(game)
                            if game.state()['lang'] != language:
                                game.inputs('s 24 a 64 d d a b 190')
                            game.capture(tag+'-tower','y 80 r r')
                            totals(game,language,'tower')
                            game.capture(tag+'-pavilion','l l l l')
                            totals(game,language,'pavilion')
                    check(sav.read_bytes()[:30*4096]==raw[:30*4096],'changed campaign sectors')
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        battles(Path(tmp),output)


if __name__ == '__main__':
    parser = ArgumentParser()
    parser.add_argument('--campaign',type=Path)
    run(parser.parse_args().campaign)
