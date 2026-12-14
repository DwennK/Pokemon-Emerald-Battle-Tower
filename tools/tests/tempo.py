"""Measure the native clock, including pauses that cannot be accelerated."""
from battle import *


def pace(game):
    return game.read(game.read('gPokemonStoragePtr')+0x83d0+17,True)


def frames(game):
    return int(game.reply('p')[-1])


def wait_for_menu(game, first=False):
    # Do not hold A/B or speed up text. Only tap on explicit page prompts.
    started = frames(game)
    for n in range(3500):
        mode=game.control()
        if mode in ('action','party','end'):
            return mode
        check(mode=='text',('unexpected menu',mode))
        if n and n%160==0:
            game.inputs('b2')
        else:
            game.inputs('1')
    raise RuntimeError(('no menu',first,started,game.output))


def listen(game, tag):
    # The GBA music player clock is at byte 12. Observe the same battle
    # theme for 192 frames at an idle command menu, separate from turn time.
    music = SYMS['gMPlayInfo_BGM'][0]
    song = game.read(music)
    before = game.read(music + 12)
    game.reply('a')
    phases, maps = set(), set()
    for step in range(16):
        game.inputs('12')
        phases.add(game.read('sArenaPhase',True))
        maps.add(game.block(0x600d000,256))
        if step==2:
            game.capture(tag+'-crowd')
    _,rate,samples,changes,peak,clipped = game.reply('a')
    clocks = game.read(music + 12) - before
    check(game.read(music)==song and song and clocks>0,('BGM interrupted',tag))
    check(int(changes)>1000 and int(peak)>0 and not int(clipped),('audio',tag,rate,samples,changes,peak,clipped))
    check(len(phases)==8 and len(maps)>=4,('inactive BG3',tag,phases,len(maps)))
    return dict(clock=clocks, frames=192, rate=int(rate), samples=int(samples), changes=int(changes),
                peak=int(peak), clipped=int(clipped), backgrounds=len(maps), track=song)


def test_game(game,ratio,animations,english):
    tag=f"{'en' if english else 'fr'}-{ratio}-{'on' if animations else 'off'}"
    game.inputs(BOOT+' s 24 '+('a ' if english else '')+'d '+('' if animations else 'a ')+'d d d d d ')
    check(pace(game)==1,'default speed')
    game.inputs('l')
    check(pace(game)==4,'wrap left')
    game.inputs('r '*ratio)
    check(pace(game)==ratio,'slot selection')
    game.capture(tag+'-panel')
    game.inputs('b 45 '+STADIUM)
    game.enter(PILOT)
    game.order([0,3,4])
    begin = frames(game)
    game.begin()
    game.capture(tag+'-entry')
    check(wait_for_menu(game,True)=='action','opening')
    ready = frames(game)
    game.capture(tag+'-action','16')
    game.inputs('r 30')
    check(game.read('gActionSelectionCursor',True)==1,'action cursor')
    game.inputs('l a')
    game.wait('move')
    game.capture(tag+'-move','14')
    # Always select exactly the same attack. Compare the first cycle rather
    # than treating an entire battle of variable length as a stopwatch.
    state = game.visible()
    move = basic(state,[])
    check(sum(state['pp'])>0 and state['pp'][move]>0,'invalid move')
    start = frames(game)
    game.cursor('gMoveSelectionCursor',move)
    state_after = wait_for_menu(game)
    turn = frames(game)
    game.capture(tag+'-return','15')
    check(state_after=='action','first cycle')
    game.cursor('gActionSelectionCursor',0)
    game.wait('move')
    changed=game.visible()
    check(changed['pp'][move]==state['pp'][move]-1,('PP',state,changed))
    game.inputs("b 25")
    game.wait()
    music = listen(game,tag)
    result = game.play(basic)
    check(result in (1,2,3) and pace(game)==ratio,'finish')
    row=dict(setup=tag,speed=ratio,animations=animations,english=english,intro=ready-begin,
             firstTurn=turn-start,elapsed=frames(game)-begin-music['frames'],music=music,turns=game.current['turns'],outcome=result,
             move=state['moves'][move],hp=(state['hp'],changed['hp']),foe=(state['foe'],changed['foe']),
             minSp=game.report['samples'][tag+'-return']['minSp'])
    print('TIMES',row,flush=True)
    return row


def persistence(output):
    with tempfile.TemporaryDirectory(dir=output) as path:
        with closing(Journey(Path(path),output)) as game:
            game.inputs(BOOT+' s 24 d a d d d d d l u u u a a 480')
            check(pace(game)==4 and game.state()['counter']==1,'speed save')
        with closing(Journey(Path(path),output)) as game:
            game.inputs('205 s a 260 s 24')
            game.capture('continued')
            check(pace(game)==4 and game.state()['counter']==1,'speed reload')


def run():
    output=Path(tempfile.mkdtemp(prefix='tempo-',dir=ROOT/'.local'))
    print(output,flush=True)
    rows=[]
    for english in (False,True):
        for anim in (True,False):
            for speed in range(1,5):
                with tempfile.TemporaryDirectory(dir=output) as path, closing(Journey(Path(path),output)) as game:
                    rows.append(test_game(game,speed,anim,english))
                    (output/'timing.json').write_text(json.dumps({'rom':game.report['rom'],'rows':rows},indent=2))
    check(len({r['music']['track'] for r in rows})==1,'theme changed')
    for key,margin in [('clock',1),('samples',8),('rate',0)]:
        values = [r['music'][key] for r in rows]
        check(max(values)-min(values)<=margin,('unstable music',key,values))
    persistence(output)
    print('PASS: native speed, independent animation setting, both languages and Flash',flush=True)


if __name__=='__main__':
    run()
