"""Inspect the in-battle party and summary using only native button presses."""
from contextlib import closing
from hashlib import sha256
from pathlib import Path
import tempfile

from battle import BOOT, PILOT, ROOT, STADIUM, SYMS, Journey, check, heap, session
from outcomes import forfeit


# Rendered National Dex labels 025, 252 and 074 in the native font.
# The regional numbers would incorrectly show 156, 001 and 057.
NUMBER_TILES = ('c55fc9a0ec88c9e2', '17294d2a9abe2f1c', 'c671f2c736402c35')


def summary(game, label, commands, member, page, move=None):
    game.capture(label, commands)
    ptr = game.read('sMonSummaryScreen')
    check(0x02000000 <= ptr < 0x02040000, ('summary pointer', label))
    # Native summary state follows the four two-layer page buffers.
    state = game.block(ptr + 0x40bc, 13)
    check(state[2:7] == bytes((member, 2, page, 0, 2)), (label, list(state)))
    check(state[12] == 1, 'moves are editable')
    # Window 17 is the native four-by-two-tile number under the page title.
    window = game.block(SYMS['gWindows'][0] + 12*17, 12)
    check(window[3:5] == bytes((4, 2)), 'number field')
    number = game.block(int.from_bytes(window[8:], 'little'), 256)
    tiles = sha256(number).hexdigest()
    check(tiles.startswith(NUMBER_TILES[member]), ('National Dex number', member, tiles))
    game.report['samples'][label]['dexTiles'] = tiles
    if move is not None:
        check(state[10] == move, ('move selection', label, list(state)))


def inspect(game, english):
    game.inputs(BOOT + ' s 24 a 64 ' + ('d d a ' if english else '') + 'y d d a b 190 ' + STADIUM)
    check(game.state()['lang'] == english, 'language')
    game.enter(PILOT)
    game.order([0, 3, 4])
    game.begin()
    game.wait()
    game.inputs('15')
    check(not game.read('gLinkBattleSendBuffer') and not game.read('gLinkBattleRecvBuffer'),
          'link buffers allocated during a solo match')
    before = session(game)
    original = game.visible()
    game.cursor('gActionSelectionCursor', 2)
    game.wait('party')
    game.capture('party', '20')
    before_menu = heap(game)
    game.capture('reserve', 'd a 25')
    check(game.control() == 'send', 'reserve options')
    party = game.block('gPlayerParty')
    summary(game, 'profile', 'd a 120', 1, 0)
    summary(game, 'stats', 'r 65', 1, 1)
    summary(game, 'moves', 'r 62', 1, 2)
    summary(game, 'detail-1', 'a 55', 1, 2, 0)
    for move in range(1, 4):
        summary(game, f'detail-{move+1}', 'd 36', 1, 2, move)
    summary(game, 'return', 'd 36', 1, 2, 4)
    summary(game, 'last-page', 'b 46 r 47', 1, 2)
    summary(game, 'next-member', 'd 94', 2, 2)
    summary(game, 'first-member', 'l 55 l 55 u 90 u 90', 0, 0)
    game.capture('back-to-options', 'b 180')
    check(game.control() == 'send', ('exit summary', game.control()))
    game.capture('back-to-party', 'b 25')
    check(game.control() == 'party', ('exit options', game.control()))
    check(game.block('gPlayerParty') == party, 'inspection modified a combatant')
    # The native Free function returns the block to the pool without clearing
    # the global pointer. Inspect available bytes after closing both menus.
    check(heap(game) == before_menu, ('party free bytes', before_menu, heap(game)))
    game.inputs('b')
    game.wait()
    game.capture('back-to-action', '20')
    check(session(game)['locked'] == before['locked'], 'six changed')
    check(original == game.visible(), 'inspecting the party changed the fight')
    check(forfeit(game) == 4, 'expected intentional forfeit')
    game.flush()


def run():
    output = Path(tempfile.mkdtemp(prefix='party-', dir=ROOT / '.local'))
    print(output, flush=True)
    for english, lang in enumerate(('fr', 'en')):
        folder = output / lang
        folder.mkdir()
        with tempfile.TemporaryDirectory(dir=folder) as temp:
            with closing(Journey(Path(temp), folder)) as game:
                inspect(game, english)
        print('PASS', lang, 'party, 3 members, 3 pages, 4 descriptions, move lock, return and forfeit')


if __name__ == '__main__':
    run()
