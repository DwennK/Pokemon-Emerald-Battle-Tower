"""Inspect every free-play arena in mGBA, including palette and motion.

A completed Moon profile optionally unlocks the night walk and the two
late-game backdrops. Only the throwaway copy is opened by the emulator.
"""
import argparse
from battle import BOOT, PILOT, Journey, check, closing, desk, g, roster, session
from coast import LOAD, ROOT, SYMS, Path, json, struct, tempfile, walk

ENVIRONMENTS = [8,4,0,2,6,7,5,1,3,8]


def key(game, scene, keys):
    game.inputs(keys)
    check(desk(game)['scene']==scene,(scene,desk(game)))


def inspect_backdrop(game, index, name):
    game.wait()
    game.capture(name,'18')
    base,count = struct.unpack_from('<IH',game.block('sScenes'),8*index)
    ptr = SYMS['sViews'][0]+base*4
    check(game.read('sArenaFrames')==ptr+32,(name,'wrong backdrop'))
    check(game.block(SYMS['gPlttBufferUnfaded'][0]+128,32)==game.block(ptr,32),(name,'palette'))
    check(game.block(0x6009000,count*32)==game.block(ptr+32+2048,count*32),(name,'character tiles'))
    seen=set()
    for _ in range(8):
        game.inputs('12')
        phase=game.read('sArenaPhase',True)
        check(game.block(0x600d000,256)==game.block(ptr+32+phase*256,256),(name,'tilemap',phase))
        seen.add(phase)
    check(len(seen)==8,(name,'missing animation frame',seen))
    game.cursor('gActionSelectionCursor',3)
    game.wait('yesNo')
    game.capture(name+'-quit','8')
    game.inputs('u a')
    check(game.play()==4 and not game.state()['party'],name)


def versus(game, name):
    game.capture(name+'-brief')
    game.order([0,3,4])
    game.capture(name+'-vs','12')
    # The full text and character tiles must return unchanged after one
    # twelve-frame film loop. Moving OBJ graphics use their own memory.
    game.inputs('6')
    start = game.block(0x6000020,19200)
    game.inputs('30')
    check(game.block(0x6000020,19200)!=start,'frozen VS')
    game.inputs('30')
    check(game.block(0x6000020,19200)==start,'VS overran captions')
    game.begin()


def settings(game,source,lang,night):
    if source:
        game.inputs(LOAD)
        check(game.state()['map']==1058,'expected postgame save inside pavilion')
        if not night:
            game.inputs('s 24 d d d d d a 85 r a 185')
        game.inputs('d64 150')
    else:
        game.inputs(BOOT)
    if game.state()['lang']!=lang:
        game.inputs('s 22 a b 45')
    check(game.state()['lang']==lang,'settings')


def free(game,tag,night):
    walk(game,{(88,30)})
    key(game,26,'u42 150 u34 17 a 90')
    archive = game.read('gPokemonStoragePtr')+0x83d0
    previous = game.block(archive,1968)
    key(game,26,'d r d r d')
    for i,expected in enumerate(ENVIRONMENTS):
        name=tag+'-arena-'+str(i)
        key(game,26,'u r d r' if i else '')
        game.capture(name+'-setup')
        key(game,3 if i else 0,'s')
        if not i:
            roster(game,[k for k,_ in PILOT])
        key(game,12,'s a 25')
        run=session(game)
        check(run['mode']==2 and run['venue']==i and run['route']==night,run)
        versus(game,name)
        check(game.read('gBattleEnvironment',True)==expected,name)
        inspect_backdrop(game,i+12*night,name)
        key(game,26,'a 30')
        # A field/battle transition can relocate the save blocks.
        current = game.read('gPokemonStoragePtr')+0x83d0
        after = game.block(current,1968)
        check(after==previous,('official progress modified',hex(archive),hex(current),
              [j for j,(before,value) in enumerate(zip(previous,after)) if before!=value][:16]))
        game.flush()
    print('PASS',tag,'ten free arenas, their native environments, full VS and crowd motion')


def champions(game,tag,night):
    for scene,(point,keys,idx) in [(30,((76,18),'u46 150 u22 14 l19 17 u17 19 a 90 '+'r '*8,10)),
                                    (31,((8,20),'u38 145 u44 21 a 120',11))]:
        walk(game,{point})
        key(game,scene,keys)
        game.capture(tag+'-door-'+str(idx))
        key(game,0 if idx==10 else 3,'a')
        if idx==10:
            roster(game,g.dex[:6],4)
        key(game,12,'s a 25')
        run=session(game)
        check(run['route']==night and run['division']==idx-2,run)
        name=tag+'-arena-'+str(idx)
        versus(game,name)
        inspect_backdrop(game,idx+12*night,name)
        key(game,18,'a 26')
        game.capture(name+'-loss')
        key(game,scene,'b 20')
        game.inputs('b 160')
        check(game.state()['cb']==SYMS['CB2_Overworld'][0],game.state())
        game.flush('champions')
        if idx==10:
            game.inputs('r23 16 d47 155')
    print('PASS',tag,'League and pavilion, both exits')


def run():
    parser=argparse.ArgumentParser()
    parser.add_argument('--champion',type=Path)
    parser.add_argument('--late-only',action='store_true')
    parser.add_argument('--night-only',action='store_true')
    args=parser.parse_args()
    if (args.late_only or args.night_only) and not args.champion:
        parser.error('a postgame copy is needed')
    output=Path(tempfile.mkdtemp(prefix='vistas-',dir=ROOT/'.local'))
    print(output,flush=True)
    results=[]
    for night in ([1] if args.night_only else [0,1] if args.champion else [0]):
        for lang in (0,1):
            tag=('moon' if night else 'sun')+('-en' if lang else '-fr')
            for test in (free,champions):
                if (test is champions and not args.champion) or (args.late_only and test is free):
                    continue
                block=output/(tag+'-'+test.__name__)
                block.mkdir()
                with tempfile.TemporaryDirectory(dir=output) as tmp:
                    source=args.champion if night or test is champions else None
                    if source:
                        (Path(tmp)/'fixture.sav').write_bytes(source.read_bytes())
                    with closing(Journey(Path(tmp),block)) as game:
                        settings(game,source,lang,night)
                        test(game,tag,night)
                        results.append(dict(tag=tag,test=test.__name__,rom=game.report['rom']))
                        (output/'checked.json').write_text(json.dumps(results,indent=2))


if __name__=='__main__':
    run()
