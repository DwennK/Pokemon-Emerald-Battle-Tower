"""Recover a real two-route championship and inspect all gallery records."""
from argparse import ArgumentParser
from contextlib import closing
from functools import lru_cache
from pathlib import Path
from struct import unpack_from
import tempfile

from battle import ROOT, ROM, SYMS, Game, Journey, check, desk
from coast import LOAD, SAVE, DOORS, walk
from gen3 import rows
from language import codes, widths
from qualify import ROUNDS, bank, digest, manifest


# Compare the LCD output to the saved data, independently of the live menu
# state and its formatting functions. The native small font is four 8x8
# tiles per glyph, 2 bits per pixel, with foreground encoded as 1.
WHITE, SAND, MINT = (31, 31, 29), (31, 26, 17), (7, 28, 24)
GRAY, ICE = (18, 23, 26), (21, 31, 29)
RECORD_LABELS = ('TRIES', 'TITLES', 'BEST_WIN', 'BEST_PERFECT', 'BEST_TURNS')
STAT_LABELS = ('STAT_WON', 'STAT_LOST', 'STAT_DRAW', 'STAT_QUIT', 'STAT_SWEEP',
               'STAT_TURNS', 'STAT_RETRIES', 'STAT_RUNS')

LABELS = {name: (fr, en) for name, fr, en in (row.split('|') for row in rows('strings.txt'))}


@lru_cache(None)
def glyphs():
    address, size = SYMS['gFontSmallLatinGlyphs']
    with ROM.open('rb') as source:
        source.seek(address - 0x08000000)
        return source.read(size)


@lru_cache(None)
def text_mask(text):
    mask = set()
    offset = 0
    for ch in text:
        key = codes()[ch]
        for row in range(13):
            address = key*64 + (row//8)*32 + (row%8)*2
            bits, = unpack_from('<H', glyphs(), address)
            for x in range(8):
                if (bits >> (14-2*x)) & 3 == 1:
                    mask.add((offset+x, row))
        offset += widths('Small')[key]
    return mask, offset


def field(frame, x, y, width, color, value, *, align_right=True):
    ink, advance = text_mask(str(value))
    check(ink and advance <= width, ('field width', x, y, value))
    dx = width - advance if align_right else 0
    expected = {(dx+px, py) for px, py in ink}
    actual = set()
    for py in range(13):
        pos = ((py+y)*240+x)*3
        for px in range(width):
            if tuple(c >> 3 for c in frame[pos:pos+3]) == color:
                actual.add((px, py))
            pos += 3
    check(expected == actual, ('displayed text', x, y, value, len(actual ^ expected)))


def scoreboard(frame, archive, language, route, number=None):
    def label(key):
        return LABELS[key][language]

    field(frame, 180, 1, 55, MINT, label(('ROUTE_DAY', 'ROUTE_NIGHT')[route]))
    if number is None:
        field(frame, 184, 24, 40, WHITE, '20/20')
        totals = unpack_from('<8I', archive, 96 + 32*route)
        for n, value in enumerate(totals):
            x, y = 8 + 118*(n%2), 51 + 23*(n//2)
            field(frame, x, y, 67, ICE, label(STAT_LABELS[n]), align_right=False)
            field(frame, x+70, y, 35, WHITE, value)
    else:
        field(frame, 183, 25, 40, MINT, f'{number+1}/20')
        entry = 160 + 8*(route*20+number)
        attempts, titles, turns, wins, perfect = unpack_from('<HHHBB', archive, entry)
        values = (attempts, titles, f'{wins}/{ROUNDS[number]}', perfect, turns)
        for n, value in enumerate(values):
            y = 49 + 18*n
            color = (WHITE, SAND, WHITE, WHITE, MINT)[n]
            field(frame, 96, y, 88, GRAY, label(RECORD_LABELS[n]), align_right=False)
            field(frame, 191, y, 40, color, value)


def lcd(game):
    raw = (game.path / f'{game.index-1}.ppm').read_bytes()
    header = b'P6\n240 160\n255\n'
    check(raw.startswith(header) and len(raw) == len(header)+240*160*3, 'LCD size')
    return raw[len(header):]


def history(game):
    return game.block(game.archive_address() + 96, 384)


def page(game, number, route, scene=27):
    gate = game.block('gEbtGate')
    check(desk(game)['scene'] == scene and gate[7:9] == bytes([number, route]),
          ('gallery', number, route, scene, list(gate)))


def gallery(game, language, archive):
    # Turn at the gallery door, then face the clerk inside.
    game.inputs('d64 150')
    if game.state()['lang'] != language:
        game.inputs('s 24 a 64 d d a b 190')
    x, y = next(p for p, label in DOORS.items() if label == 'records')
    walk(game, {(x, y+1)})
    game.inputs('u40 150 u6 18 l14 16 a 80')
    check(game.state()['map'] == 2082 and game.state()['lang'] == language, 'gallery door')
    for route in (1, 0):
        for n in range(20):
            page(game, n, route)
            game.capture(f'book-{route}-{n:02d}', '10')
            scoreboard(lcd(game), archive, language, route, n)
            game.inputs('y')
        page(game, 0, route)
        game.capture(f'totals-{route}', 'a 15')
        page(game, 0, route, 28)
        scoreboard(lcd(game), archive, language, route)
        game.inputs('r b')
        page(game, 0, 1-route)
    game.inputs('b 150')


def check_previous_saves(root, output):
    """Boot each previous award with today's ROM, without saving over it."""
    original = digest((root / 'build' / ROM.name).read_bytes())
    print('Save compatibility', original, '->', digest(ROM.read_bytes()), flush=True)
    for index in range(40):
        folder = root / f'{index:02d}'
        report = manifest(folder)
        source = (folder / 'award.sav').read_bytes()
        check(report['rom'] == original and report['native'] and
              report['after'] == digest(source), ('source checkpoint', index))
        expected = bank(source, index + 1)
        with tempfile.TemporaryDirectory(dir=output) as tmp:
            path = Path(tmp)
            save = path / 'fixture.sav'
            save.write_bytes(source)
            with closing(Game(path, output)) as game:
                game.inputs(LOAD)
                state = game.state()
                check(state['counter'] == index + 1 and state['cb'] == SYMS['CB2_Overworld'][0],
                      ('continue', index, state))
                check(game.block(game.archive_address(), len(expected)) == expected,
                      ('loaded archive', index))
            check(save.read_bytes()[:131072] == source[:131072], ('unexpected write', index))
    print('PASS 40 previous saves, all archive bytes preserved', flush=True)


def run():
    parser = ArgumentParser()
    parser.add_argument('campaign', type=Path)
    parser.add_argument('--previous', action='store_true',
                        help='Check save compatibility against the campaign’s archived ROM')
    args = parser.parse_args()
    root = args.campaign.resolve()
    check(ROOT / '.local' in root.parents, 'private directory')
    output = Path(tempfile.mkdtemp(prefix='postgame-', dir=ROOT / '.local'))
    print(output, flush=True)
    last = root / '39'
    source = (last / 'award.sav').read_bytes()
    if args.previous:
        check_previous_saves(root, output)
    else:
        report = manifest(last)
        check(report['rom'] == digest(ROM.read_bytes()) and report['native'] and
              report['after'] == digest(source), 'checkpoint')
    ext = bank(source, 40)
    check(ext[16] == 1 and all(ext[162+8*i] == 1 for i in range(40)), 'titles')
    for language, name in enumerate(('fr', 'en')):
        folder = output / name
        folder.mkdir()
        with tempfile.TemporaryDirectory(dir=folder) as tmp:
            path = Path(tmp)
            save = path / 'fixture.sav'
            save.write_bytes(source)
            with closing(Journey(path, folder)) as game:
                game.capture('completed-title', '205')
                game.inputs('s a 260')
                check(game.state()['map'] == 1058 and history(game) == ext[96:480], 'epilogue')
                gallery(game, language, ext)
                check(history(game) == ext[96:480], 'gallery changed history')
                game.inputs(SAVE)
                check(game.state()['counter'] == 41, 'new save')
                game.flush()
            updated = bank(save.read_bytes(), 41)
            check(updated[16] == 1 and updated[96:480] == ext[96:480], 'wrong gallery archive')
            with closing(Journey(path, folder)) as game:
                game.inputs(LOAD)
                check(game.state()['lang'] == language and game.state()['map'] == 2082, 'reboot')
                game.capture('after-reboot', 's 24 d d d d d a 85')
                check(desk(game)['scene'] == 32, 'route option')
                game.inputs('r a 185 ' + SAVE)
                check(game.state()['counter'] == 42, 'route save')
            updated = bank(save.read_bytes(), 42)
            check(updated[16] == 0 and updated[96:480] == ext[96:480], 'route switch')
        print('PASS', name, '40 titles, 258 visible fields, gallery save, reboot and route retained')
    check((last / 'award.sav').read_bytes() == source, 'original changed')


if __name__ == '__main__':
    run()
