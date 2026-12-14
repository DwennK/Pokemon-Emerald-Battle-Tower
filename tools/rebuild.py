"""Rebuild the working tree in a disposable directory, offline.

Only agbcc is added to the build inputs. Optional mGBA checks use the local
runner after compilation, with disposable saves and no reference tree.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import os
import shutil
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
AGBCC = Path('game/tools/agbcc')
ROM = Path('dist/emerald_battle_tower.gba')


def cartridge(path):
    data = path.read_bytes()
    if len(data) != 16 * 1024 * 1024 or data[0xb2] != 0x96:
        raise ValueError(f'Invalid GBA cartridge size or header in {path}')
    if (sum(data[0xa0:0xbe]) + 0x19) & 255:
        raise ValueError(f'Invalid GBA checksum in {path}')
    if data[0xa0:0xac].rstrip(b'\0') != b'EMERALD BT' or b'FLASH1M_V' not in data:
        raise ValueError(f'Unexpected title or missing 1 Mbit Flash driver in {path}')
    coast = path.parents[1] / 'game/data/ebt/coast'
    banks = ['confetti.bin'] + [f'{route}.{kind}.bin' for route in ('sun', 'moon')
                                for kind in ('tiles', 'pal', 'index')]
    for name in banks:
        if data.count((coast / name).read_bytes()) != 1:
            raise ValueError(f'Expected one copy of {name} in {path}')
    check_link(path.parents[1] / 'game/build' / path.with_suffix('.elf').name)
    return data


def check_link(elf):
    listing = subprocess.check_output(['arm-none-eabi-nm', '--defined-only', elf], text=True)
    symbols = {line.split()[-1] for line in listing.splitlines() if line.strip()}
    required = {'gEbtStorage', 'gHeap', 'EbtOpenMenu', 'EbtSupport', 'EbtLanguage',
                'SetControllerToPlayer', 'SetControllerToOpponent'}
    excluded = {'CB2_StartContest', 'CB2_ContestPainting', 'CB2_ShowContestResults',
                'ScrCmd_pokemart', 'ScrCmd_playslotmachine', 'gRfuAPIBuffer',
                'gLoadedSaveData', 'sPlaceDecorationGraphicsDataBuffer',
                'MoveRecordedBattleToSaveData', 'sSavedPlayerParty', 'sSavedOpponentParty',
                'SetControllerToSafari', 'SetControllerToLinkOpponent'}
    if required - symbols or excluded & symbols:
        raise ValueError(f'Missing island symbols {sorted(required - symbols)}, '
                         f'unexpected adventure symbols {sorted(excluded & symbols)}')


def copy_sources(destination):
    paths = subprocess.check_output(
        ['git', 'ls-files', '-co', '--exclude-standard', '-z', '--', 'Makefile', 'game', 'tests', 'tools'], cwd=ROOT
    )
    count = 0
    for name in set(paths.split(b'\0')) - {b''}:
        rel = Path(os.fsdecode(name))
        source = ROOT / rel
        if not source.is_file():
            continue
        if source.is_symlink() or rel.is_absolute() or '..' in rel.parts:
            raise ValueError(f'Unexpected source path {rel}')
        # Source assets can include the original multiboot payloads.
        multiboot = rel.match('game/data/mb_*.gba')
        if (rel.suffix in ('.gba', '.sav', '.elf') and not multiboot) or rel.parts[0] == '.local':
            raise ValueError(f'Unexpected local artifact {rel}')
        target = destination / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        count += 1
    shutil.copytree(ROOT / AGBCC, destination / AGBCC)
    print(f'{count} source files plus local agbcc', flush=True)


def verify(mgba):
    expected = cartridge(ROOT / ROM)
    digest = sha256(expected).hexdigest()
    print(f'Expected SHA-256 {digest}', flush=True)
    scratch = ROOT / '.local'
    scratch.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='rebuild-', dir=scratch) as tmp:
        directory = Path(tmp)
        copy_sources(directory)
        if (directory / "pokeemerald").exists():
            raise ValueError("Reference tree in isolated build")
        for cmd in (['make', '-j6', 'game'], ['make', 'coast'], ['make', '-j6', 'game']):
            print('Running', *cmd, flush=True)
            subprocess.run(cmd, cwd=directory, check=True)
            if cmd[-1] == 'coast':
                for rel in ('data/ebt/coast', 'data/layouts/EbtIsland',
                            'data/layouts/EbtEast', 'data/maps/EbtIsland', 'data/maps/EbtEast'):
                    for generated in (directory / 'game' / rel).iterdir():
                        if generated.suffix in ('.bin', '.json'):
                            if generated.read_bytes() != (ROOT / generated.relative_to(directory)).read_bytes():
                                raise ValueError(f'Changed coastal resource {generated.name}')
                continue
            actual = cartridge(directory / ROM)
            if actual != expected:
                raise ValueError(f'Rebuilt cartridge differs, SHA-256 {sha256(actual).hexdigest()}')
            print(f'Identical cartridge, SHA-256 {digest}', flush=True)
        if mgba:
            env = os.environ.copy()
            env.pop('EBT_QUALIFIED_ROM', None)
            env['EBT_QUALIFIED_RUNNER'] = str(ROOT / '.local/runner')
            (directory / '.local').mkdir(exist_ok=True)
            for script in ('island.py', 'outcomes.py'):
                subprocess.run([sys.executable, 'tests/' + script], cwd=directory,
                               env=env, check=True)
    print('PASS clean tree, regenerated coast, embedded graphics, GBA header, Flash and cartridge')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--mgba', action='store_true', help='Test the isolated ROM with .local/runner')
    verify(parser.parse_args().mgba)
