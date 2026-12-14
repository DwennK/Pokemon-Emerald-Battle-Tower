"""Run fast, short taps on the profile menu without skipping transitions."""
from collections import defaultdict
from contextlib import closing
from hashlib import sha256
from itertools import product
from pathlib import Path
import argparse
import json
import tempfile

from island import Game, KEYS, ROM, ROOT, SYMS, check

# Indices in IslandUI. None of the following writes to emulated memory.
PAGE, LANG, CHOICE, GENDER, LETTER, LOWER, LENGTH = range(7)
PAGES = ('intro', 'title', 'language', 'profile', 'avatar', 'keyboard', 'confirm')
KEY_INPUT = SYMS['gMain'][0] + 0x28
# Seven letters, case change, row wrap, and repeated letters.
NAME = bytes.fromhex('c7d5ecebd9e0e0ff')  # Maxwell, then EOS


def script(language, gender):
    yield 's', PAGE, 2
    if language:
        yield 'd', CHOICE, 1
    yield 'a', PAGE, 3
    yield 'a', PAGE, 4
    if gender:
        yield 'r', GENDER, 1
    yield 'a', PAGE, 5
    length = 0
    for actions, target in [('drr', 12), ('tull', 0), ('ddrrr', 23), ('l', 22),
                            ('ddrr', 4), ('dlll', 11), ('', 11)]:
        for button in actions:
            yield button, None, None
        yield 'a', LENGTH, length+1
        length += 1
        yield '', LETTER, target
    yield 's', PAGE, 6


def tap(game, button, period):
    # Read gMain.heldKeysRaw at the end of each frame. The release is
    # observed only when the main loop returns from the previous redraw.
    pressed = released = 0
    for frame in range(1, period+1):
        game.inputs(button+'1' if frame <= 2 else '1')
        held = game.read(KEY_INPUT) & 0xffff
        if not pressed and held == KEYS[button]:
            pressed = frame
        if pressed and not held:
            released = frame
            break
    if released and released < period:
        game.inputs(str(period-released))
    return pressed, released


def portraits(game, gender):
    # An updated page number alone is insufficient. Both sprites and the
    # highlight have to be on the LCD by the time of the next input.
    game.reply('s')
    data = (game.path / f'{game.index}.ppm').read_bytes()
    game.index += 1
    header = b'P6\n240 160\n255\n'
    check(data.startswith(header) and len(data) == len(header) + 240*160*3, 'frame size')
    image = data[len(header):]

    def rgb(x, y):
        start = (240*y+x)*3
        return image[start:start+3]

    for n in range(2):
        x = 23 + 104*n
        color = tuple(c >> 3 for c in rgb(x, 39))
        if color != ((31, 19, 6) if n == gender else (1, 16, 21)):
            return False
        inks = {rgb(x+i, j) for i in range(16, 75) for j in range(48, 107)}
        if len(inks) < 10:
            return False
    return True


def play(game, start, period, language, gender, lag, visual):
    game.inputs(str(start))
    ui = game.block('sUI')
    check(ui[PAGE] == 1, 'expected title')
    for index, (key, field, target) in enumerate(script(language, gender)):
        if key:
            pressed, released = tap(game, key, period)
            ui = game.block('sUI')
            screen = PAGES[ui[PAGE]]
            if not pressed:
                return (index, key, screen, 'press missed')
            lag[screen].append(released-pressed if released else period)
            if field in (PAGE, GENDER) and ui[PAGE] == 4:
                if not portraits(game, ui[GENDER]):
                    visual.append((start, language, gender, index))
        if field is not None and ui[field] != target:
            return (index, key, PAGES[ui[PAGE]], field, ui[field], target)
    if ui[10:18] != NAME or ui[LANG] != language or ui[GENDER] != gender:
        return ('confirmation', list(ui[:10]))
    game.inputs('a 180')
    state = game.state()
    ptr = game.read('gSaveBlock2Ptr')
    if (state['lang'] != language or (state['map'], state['x'], state['y']) != (34, 47, 39)
            or game.block(ptr, 9) != NAME + bytes([gender])):
        return ('profile', state)
    return None


def run():
    parser = argparse.ArgumentParser()
    parser.add_argument('--interval', type=int, nargs='+', default=[13, 8, 6])
    parser.add_argument('--start', type=int, nargs='+', default=[168, 170, 176, 180, 190, 205])
    args = parser.parse_args()
    output = Path(tempfile.mkdtemp(prefix='entry-', dir=ROOT/'.local'))
    print(output, flush=True)
    rows = []
    for interval in args.interval:
        check(interval > 2, 'interval')
        lag = defaultdict(list)
        runs = list(product(args.start, range(2), range(2)))
        failed, visual = [], []
        for start, lang, hero in runs:
            with tempfile.TemporaryDirectory(dir=output) as tmp:
                with closing(Game(Path(tmp), output)) as game:
                    error = play(game, start, interval, lang, hero, lag, visual)
                    if error:
                        failed.append((start, lang, hero, error))
        peaks = {k:max(v) for k,v in lag.items()}
        print('interval', interval, 'passed', len(runs)-len(failed), 'of', len(runs),
              'late portraits', len(visual), 'longest key hold per page', peaks, flush=True)
        if failed:
            print('first missed inputs', failed[:3], flush=True)
        rows.append(dict(interval=interval, profiles=len(runs), errors=failed, latePortraits=visual, peaks=peaks))
    report = dict(rom=sha256(ROM.read_bytes()).hexdigest(), timings=rows)
    (output/'entry.json').write_text(json.dumps(report, indent=2))
    check(not any(row['errors'] for row in rows), 'unexpected navigation during fast input')
    check(not any(row['latePortraits'] for row in rows), 'portrait or highlight not yet visible')
    print('PASS', sum(r['profiles'] for r in rows), 'new games, both languages and avatars')


if __name__ == '__main__':
    run()
