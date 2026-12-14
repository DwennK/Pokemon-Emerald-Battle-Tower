"""Exercise the actual GBA settings pages. Only use disposable mGBA saves."""
from contextlib import closing
from pathlib import Path
import struct
import tempfile
import zlib

from battle import BOOT, PILOT, STADIUM, Journey, session
from coast import walk
from island import ROOT, Game, check
from rental import c, desk, g

FLASH = 4096
OPTIONS = 30 * FLASH
COUNT = 30
CLASSIC = bytes([0, 2, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0,
                 10, 10, 10, 10, 0, 1, 0, 0, 0, 1, 1, 0])
MENU = 's 24 a 70 '
BACK = 'b 190 '
SAVE = 's 24 d d d a a 480 '


def options(game):
    return game.block('gEbtOptions')


def settings(path, output):
    sav = path / 'fixture.sav'
    with closing(Game(path, output)) as game:
        game.shot('classic', '180 t')
        check(options(game) == CLASSIC, options(game))
        game.shot('fast', 'r')
        check(options(game)[7:13] == bytes([1, 2, 1, 1, 1, 0]), 'fast')
        game.shot('turbo', 'r')
        check(options(game)[7:13] == bytes([3, 2, 0, 1, 2, 1]), 'turbo')
        game.shot('preview', 'r d 48')
        for lang in ('fr', 'en'):
            game.shot(lang+'-battle', 'y')
            game.shot(lang+'-battle-last', 'u')
            game.shot(lang+'-audio', 'y')
            game.shot(lang+'-audio-last', 'u')
            game.shot(lang+'-display', 'y')
            game.shot(lang+'-reset', 'u a')
            game.inputs('b y d d a')
        check(options(game) == CLASSIC, 'language round trip')
        game.inputs('y y 50')
        game.reply('a')
        game.inputs('110')
        check(int(game.reply('a')[4]) > 0, 'missing preview sound')
        game.inputs('r 90')
        check(game.block('gEbtGain') == bytes(3), 'mute')
        game.reply('a')
        game.inputs('90')
        check(int(game.reply('a')[4]) == 0, 'master not muted')
        game.inputs('l d l d l l d l l l')
        check(game.block('gEbtGain') == bytes([115,102,90]), 'independent gain')
        game.shot('cry', 't')
        game.shot('music', 'd d d r r t')
        game.shot('gold', 'y l')
        game.shot('frame', 'd r')
        chosen = options(game)
        game.inputs('b 130')
        check(game.state()['page'] == 1, 'return to title')
    first = sav.read_bytes()
    check(first[:OPTIONS] == b'\xff'*OPTIONS, 'title wrote player data')
    with closing(Game(path, output)) as game:
        game.inputs('180 t')
        check(options(game) == chosen, 'preferences missing without progress')
        game.inputs('x u a a')
        check(options(game) == CLASSIC, 'restore defaults')
        game.inputs('b 150')
    second = sav.read_bytes()
    check(second[:OPTIONS+FLASH] == first[:OPTIONS+FLASH], 'old bank overwritten')
    for cut in (0, 1, 4, 5, 8, 28, 40):
        raw = bytearray(second)
        raw[OPTIONS+FLASH+cut:32*FLASH] = b'\xff'*(FLASH-cut)
        sav.write_bytes(raw)
        with closing(Game(path, output)) as game:
            game.inputs('180')
            check(options(game) == chosen and game.state()['status'] == 0, ('torn', cut))
    raw = bytearray(second)
    bank = OPTIONS+FLASH
    raw[bank+9] = 99
    tail = bank+8+COUNT
    raw[tail:tail+4] = zlib.crc32(raw[bank:tail]).to_bytes(4,'little')
    sav.write_bytes(raw)
    with closing(Game(path, output)) as game:
        game.inputs('180')
        check(options(game) == chosen, 'out of range with valid CRC')
    raw[bank+4] = 2
    sav.write_bytes(raw)
    with closing(Game(path, output)) as game:
        game.inputs('180 t s 50')
        check(game.state()['page'] == 7, 'future settings must be protected')
    check(sav.read_bytes()[:32*FLASH] == raw[:32*FLASH], 'future file changed')


def dialogue(path, output):
    with closing(Game(path, output)) as game:
        game.inputs(BOOT)
        walk(game, {(46, 39)})
        game.inputs('l 18')
        times = []
        for speed, presses in [(2, ''), (3, 'r'), (0, 'r'), (1, 'r'), (2, 'r')]:
            if presses:
                game.inputs(MENU+'d '+presses+' '+BACK)
            check(options(game)[1] == speed, 'dialogue speed')
            game.inputs('a1')
            for n in range(50):
                if game.read('sFieldMessageBoxMode',True):
                    break
                game.inputs('1')
            else:
                raise RuntimeError(('no dialogue', game.state()))
            for n in range(600):
                if not game.read('sFieldMessageBoxMode',True):
                    break
                game.inputs('1')
            times.append(n)
            check(game.read('sLockFieldControls',True), 'page skipped')
            game.shot('dialogue-'+str(speed))
            game.inputs('12 b 60')
        print('Dialogue frames, fast / instant / slow / medium / fast', times, flush=True)
        check(times[1] < 8 and times[1] < times[0] < times[3] < times[2] < 600, times)
        game.inputs('a 4 a 4')
        check(not game.read('sFieldMessageBoxMode', True) and game.read('sLockFieldControls', True),
              'A must finish the page without closing it')
        game.inputs('b 45 a 4 b45 30')
        check(not game.read('sLockFieldControls', True), 'held B')
        game.inputs(SAVE)
        check(game.state()['counter'] == 1, 'manual save')
    sav = path / 'fixture.sav'
    original = sav.read_bytes()
    with closing(Game(path, output)) as game:
        game.inputs('195 s a 220 '+MENU+'d d a x r d r '+BACK)
        game.shot('frame-in-game','l 18 a 150')
        game.inputs('b 50')
        check(game.state()['counter'] == 1 and game.state()['lang'] == 1,'live preferences')
    updated = sav.read_bytes()
    check(updated[:OPTIONS] == original[:OPTIONS] and updated[OPTIONS:] != original[OPTIONS:],
          'preference-only save changed progress')
    with closing(Game(path, output)) as game:
        game.inputs('195 s a 220')
        check(game.state()['lang'] == 1 and options(game)[25:27] == bytes([1,1]), 'cold boot')
        game.shot('profile', 's 24 d a 70')
        game.shot('records', BACK+'s 24 d d a 70')


def rentals(path, output):
    kits = c.kits()
    cup = c.CUPS['rules'][0]
    available = [key for key in g.dex if key in kits and c.approved(key, cup)]

    def verify_order(game, key):
        state = desk(game)
        check(state['scene'] == 0 and state['count'] == len(available), state)
        numbers = struct.unpack_from('<%dH' % len(available), game.block('gEbtDesk'), 32)
        check([g.dex[n-1] for n in numbers] == sorted(available, key=key), 'rental sort')

    with closing(Game(path, output)) as game:
        game.inputs(BOOT+' '+MENU+'u u r r '+BACK+'t 84')
        verify_order(game, lambda key: g.types[g.type_pair(key)[0]])
        game.inputs('y')
        selected = desk(game)
        check(selected['pos'] == 6, selected)
        game.inputs('b 150 t 84')
        check(desk(game) == selected, 'remember rental')
        game.inputs('b 150 '+MENU+'u u r d a '+BACK+'t 84')
        verify_order(game, lambda key: c.rental(key, cup, kits[key])['level'])
        check(desk(game)['pos'] == 0, 'reset rental position')


def between(path, output):
    with closing(Journey(path, output)) as game:
        game.inputs(BOOT+' '+STADIUM)
        game.enter(PILOT)
        before = session(game)
        cpu = game.block('gEbtSeries', 48)
        game.shot('brief')
        game.shot('intermission','t r r')
        check(desk(game)['scene'] == 34, 'settings on brief')
        game.inputs('y u r u r u r b 125')
        check(desk(game)['scene'] == 12 and before == session(game)
              and cpu == game.block('gEbtSeries',48), 'changed committed teams')
        check(options(game)[15:18] == bytes([0,0,1]), 'comfort controls')
        game.order([0,3,4])
        game.begin()
        game.wait()
        game.cursor('gActionSelectionCursor', 3)
        check(game.play() == 4, 'direct forfeit')


def run():
    output = Path(tempfile.mkdtemp(prefix='options-',dir=ROOT/'.local'))
    print(output,flush=True)
    for case in (settings, dialogue, rentals, between):
        with tempfile.TemporaryDirectory(dir=output) as tmp:
            case(Path(tmp), output)
        print('PASS',case.__name__,flush=True)


if __name__ == '__main__':
    run()
